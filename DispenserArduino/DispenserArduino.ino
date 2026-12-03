#include <Wire.h>
#include <RTClib.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <WiFi.h>
#include <time.h>
#include <ESP32Servo.h>
#include <Preferences.h>

RTC_DS1307 rtc;
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo servo;
Preferences memoriaServo;

// Preencha os dois campos para sincronizar o RTC pela internet.
// Com o SSID vazio, o programa usa a hora ja guardada no RTC.
const char* WIFI_SSID = "";
const char* WIFI_SENHA = "";

const long FUSO_HORARIO_SEGUNDOS = -3L * 3600L;
const int HORARIO_VERAO_SEGUNDOS = 0;
const char* SERVIDOR_NTP_1 = "br.pool.ntp.org";
const char* SERVIDOR_NTP_2 = "time.google.com";

const byte SERVO_PIN = 25;
const byte BUZZER_PIN = 26;
// true para buzzer passivo. false para buzzer ativo, que faz bipes no ritmo.
const bool BUZZER_PASSIVO = false;
const byte LINHAS = 4;
const byte COLUNAS = 4;

char teclas[LINHAS][COLUNAS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte pinosLinhas[LINHAS] = {23, 19, 18, 5};
byte pinosColunas[COLUNAS] = {17, 16, 4, 2};

Keypad keypad = Keypad(
  makeKeymap(teclas),
  pinosLinhas,
  pinosColunas,
  LINHAS,
  COLUNAS
);

const unsigned long DURACAO_ALERTA = 30000UL;
const unsigned long INTERVALO_LCD = 500UL;
const unsigned long INTERVALO_PASSO_SERVO = 20UL;
const unsigned long DURACAO_MENSAGEM = 1800UL;
const unsigned long PAUSA_ENTRE_NOTAS = 40UL;

struct Nota {
  uint16_t frequencia;
  uint16_t duracao;
};

// Trecho de Ode a Alegria seguido de um ritmo inspirado em Tokyo Drift.
const Nota MELODIA_ALARME[] = {
  {659, 320}, {659, 320}, {698, 320}, {784, 320}, // Mi Mi Fa Sol
  {784, 320}, {698, 320}, {659, 320}, {587, 320}, // Sol Fa Mi Re
  {523, 320}, {523, 320}, {587, 320}, {659, 320}, // Do Do Re Mi
  {659, 480}, {587, 160}, {587, 640},             // Mi Re Re
  {0, 800},

  // Bipes sincopados, com subdivisoes de 118 ms.
  {784, 118}, {0, 118}, {784, 236},
  {784, 118}, {784, 118}, {0, 118}, {784, 118},
  {784, 118}, {0, 118}, {784, 118}, {784, 118},
  {784, 236}, {0, 236},
  {784, 118}, {0, 118}, {784, 236},
  {784, 118}, {784, 118}, {0, 118}, {784, 118},
  {784, 118}, {0, 118}, {784, 118}, {784, 118},
  {784, 236}, {0, 236},
  {0, 800}
};
const byte TOTAL_NOTAS = sizeof(MELODIA_ALARME) / sizeof(MELODIA_ALARME[0]);

// Cada disparo do alarme avanca 30 graus. D volta uma posicao por toque.
const int ANGULOS_SERVO[] = {180, 150, 120, 90, 60, 30, 0};
const byte TOTAL_POSICOES = sizeof(ANGULOS_SERVO) / sizeof(ANGULOS_SERVO[0]);
// Chave nova para nao reutilizar indices da tabela anterior.
const char* CHAVE_POSICAO_SERVO = "posicao30";

char horario[5] = "";
byte qtdDigitos = 0;

// Um horario diario, assim como na versao original.
int horaRemedio = -1;
int minutoRemedio = -1;
int64_t ultimoDiaAlertado = -1;

bool horaValidaRTC = false;
bool alertaAtivo = false;
unsigned long inicioAlerta = 0;
unsigned long inicioNota = 0;
byte notaAtual = 0;

bool memoriaServoAberta = false;
byte posicaoServo = 0;
int anguloAtualServo = ANGULOS_SERVO[0];
unsigned long ultimoPassoServo = 0;

unsigned long ultimoUpdateLCD = 0;
unsigned long mensagemAte = 0;

bool sincronizarRTCComInternet();
bool dataRTCValida(const DateTime& data);
bool posicionarServo(byte novaPosicao);
void atualizarServo();
void lerTeclado();
void confirmarHorario();
void verificarHorario();
void controlarAlerta();
void tocarMelodia(unsigned long agora);
void atualizarLCD();
void mostrarMensagem(const char* linha1, const char* linha2);
void imprimirDoisDigitosLCD(int valor);

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  lcd.init();
  lcd.backlight();
  mostrarMensagem("Dispenser", "Inicializando");

  memoriaServoAberta = memoriaServo.begin("dispenser", false);
  if (memoriaServoAberta) {
    posicaoServo = memoriaServo.getUChar(CHAVE_POSICAO_SERVO, 0);
    if (posicaoServo < TOTAL_POSICOES) {
      servo.setPeriodHertz(50);
      servo.attach(SERVO_PIN, 500, 2400);
      anguloAtualServo = ANGULOS_SERVO[posicaoServo];
      servo.write(anguloAtualServo);
    } else {
      Serial.println("Posicao fora da tabela. Rearme com D com o disco vazio.");
    }
  } else {
    Serial.println("Falha ao abrir a memoria da posicao do servo.");
  }

  if (!rtc.begin()) {
    Serial.println("ERRO: RTC nao encontrado!");
    mostrarMensagem("ERRO NO RTC", "Verifique fios");

    while (true) {
      delay(100);
    }
  }

  horaValidaRTC = sincronizarRTCComInternet();

  if (!horaValidaRTC) {
    DateTime guardada = rtc.now();

    if (rtc.isrunning() && dataRTCValida(guardada)) {
      horaValidaRTC = true;
      Serial.println("Usando horario guardado no RTC.");
    } else {
      Serial.println("ERRO: nao existe hora valida.");
      mostrarMensagem("SEM HORA VALIDA", "Confira WiFi/RTC");
    }
  }

  if (horaValidaRTC) {
    DateTime agora = rtc.now();

    Serial.printf("Data: %02d/%02d/%04d\n", agora.day(), agora.month(), agora.year());
    Serial.printf("Hora: %02d:%02d:%02d\n", agora.hour(), agora.minute(), agora.second());

    mostrarMensagem("Digite HHMM", "Confirme com #");
  }

  Serial.println("Digite HHMM e confirme com #. O servo avanca 30 graus no horario do alarme.");
  Serial.println("* apaga a digitacao. D volta 30 graus por toque. Rearme com o disco vazio.");
}

void loop() {
  lerTeclado();
  atualizarServo();
  verificarHorario();
  controlarAlerta();
  atualizarLCD();
}

bool sincronizarRTCComInternet() {
  if (WIFI_SSID[0] == '\0') {
    return false;
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Conectando WiFi");

  Serial.print("Conectando ao Wi-Fi: ");
  Serial.println(WIFI_SSID);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_SENHA);

  unsigned long inicio = millis();

  while (WiFi.status() != WL_CONNECTED && millis() - inicio < 20000UL) {
    delay(250);
    Serial.print(".");
  }

  Serial.println();

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Falha na conexao Wi-Fi.");
    WiFi.disconnect();
    WiFi.mode(WIFI_OFF);
    return false;
  }

  Serial.println("Wi-Fi conectado.");

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Buscando hora");

  configTime(
    FUSO_HORARIO_SEGUNDOS,
    HORARIO_VERAO_SEGUNDOS,
    SERVIDOR_NTP_1,
    SERVIDOR_NTP_2
  );

  struct tm horaInternet;
  bool recebeuHora = getLocalTime(&horaInternet, 15000);

  WiFi.disconnect();
  WiFi.mode(WIFI_OFF);

  if (!recebeuHora || horaInternet.tm_year + 1900 < 2024) {
    Serial.println("Falha ao obter hora NTP.");
    return false;
  }

  DateTime novaHora(
    horaInternet.tm_year + 1900,
    horaInternet.tm_mon + 1,
    horaInternet.tm_mday,
    horaInternet.tm_hour,
    horaInternet.tm_min,
    horaInternet.tm_sec
  );

  rtc.adjust(novaHora);
  Serial.println("RTC sincronizado com NTP.");
  return true;
}

bool dataRTCValida(const DateTime& data) {
  return data.year() >= 2024 &&
         data.year() <= 2099 &&
         data.month() >= 1 &&
         data.month() <= 12 &&
         data.day() >= 1 &&
         data.day() <= 31;
}

bool posicionarServo(byte novaPosicao) {
  if (!memoriaServoAberta) {
    mostrarMensagem("ERRO NA MEMORIA", "Reinicie o ESP");
    return false;
  }

  if (posicaoServo < TOTAL_POSICOES && anguloAtualServo != ANGULOS_SERVO[posicaoServo]) {
    mostrarMensagem("Servo em movim.", "Aguarde");
    return false;
  }

  // Pode estar desanexado se a tabela mudou e a posicao salva deixou de existir.
  if (!servo.attached()) {
    servo.setPeriodHertz(50);
    servo.attach(SERVO_PIN, 500, 2400);

    if (!servo.attached()) {
      mostrarMensagem("ERRO NO SERVO", "Confira o pino");
      return false;
    }

    servo.write(anguloAtualServo);
  }

  if (memoriaServo.putUChar(CHAVE_POSICAO_SERVO, novaPosicao) != sizeof(novaPosicao)) {
    mostrarMensagem("ERRO AO SALVAR", "Tente de novo");
    return false;
  }

  posicaoServo = novaPosicao;
  ultimoPassoServo = millis();
  Serial.printf("Alvo do servo: %d graus\n", ANGULOS_SERVO[posicaoServo]);
  return true;
}

void atualizarServo() {
  if (!servo.attached() || posicaoServo >= TOTAL_POSICOES) {
    return;
  }

  const int alvo = ANGULOS_SERVO[posicaoServo];
  const unsigned long agora = millis();
  if (anguloAtualServo == alvo || agora - ultimoPassoServo < INTERVALO_PASSO_SERVO) {
    return;
  }

  ultimoPassoServo = agora;
  anguloAtualServo += anguloAtualServo < alvo ? 1 : -1;
  servo.write(anguloAtualServo);
}

void lerTeclado() {
  if (alertaAtivo) {
    return;
  }

  char tecla = keypad.getKey();

  if (!tecla) {
    return;
  }

  Serial.print("Tecla pressionada: ");
  Serial.println(tecla);

  if (tecla >= '0' && tecla <= '9') {
    if (qtdDigitos < 4) {
      horario[qtdDigitos++] = tecla;
      horario[qtdDigitos] = '\0';
      mensagemAte = 0;

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Horario HHMM:");
      lcd.setCursor(0, 1);
      lcd.print(horario);
    }
  } else if (tecla == '*') {
    qtdDigitos = 0;
    horario[0] = '\0';
    mostrarMensagem("Digite HHMM", "Confirme com #");
  } else if (tecla == '#') {
    confirmarHorario();
  } else if (tecla == 'D' && qtdDigitos == 0) {
    if (posicaoServo == 0) {
      mostrarMensagem("Servo em 180", "Digite HHMM");
      return;
    }

    byte novaPosicao = 0;
    if (posicaoServo < TOTAL_POSICOES) {
      novaPosicao = posicaoServo - 1;
    }

    if (posicionarServo(novaPosicao)) {
      char linha[17];
      snprintf(linha, sizeof(linha), "Servo em %d", ANGULOS_SERVO[novaPosicao]);
      mostrarMensagem(linha, novaPosicao == 0 ? "Servo rearmado" : "D volta 30 graus");
    }
  }
}

void confirmarHorario() {
  if (qtdDigitos != 4) {
    mostrarMensagem("Digite 4 numeros", "Ex.: 2030");
    return;
  }

  int hora = (horario[0] - '0') * 10 + (horario[1] - '0');
  int minuto = (horario[2] - '0') * 10 + (horario[3] - '0');

  qtdDigitos = 0;
  horario[0] = '\0';

  if (hora > 23 || minuto > 59) {
    mostrarMensagem("HORARIO INVALIDO", "Tente novamente");
    return;
  }

  if (!horaValidaRTC) {
    mostrarMensagem("SEM HORA VALIDA", "Confira WiFi/RTC");
    return;
  }

  if (hora == horaRemedio && minuto == minutoRemedio) {
    mostrarMensagem("Horario ja salvo", "Digite outro");
    return;
  }

  const DateTime agora = rtc.now();
  const bool alarmeAmanha = hora * 60 + minuto <= agora.hour() * 60 + agora.minute();

  horaRemedio = hora;
  minutoRemedio = minuto;
  // Se o minuto escolhido ja comecou, aguarda a proxima ocorrencia.
  ultimoDiaAlertado = alarmeAmanha ? agora.unixtime() / 86400LL : -1;

  char linha[17];
  snprintf(linha, sizeof(linha), "Horario: %02d:%02d", horaRemedio, minutoRemedio);

  mostrarMensagem(alarmeAmanha ? "Alarme amanha" : "Alarme diario", linha);
  Serial.printf("Alarme diario programado: %02d:%02d\n", horaRemedio, minutoRemedio);
}

void verificarHorario() {
  if (!horaValidaRTC || horaRemedio < 0 || minutoRemedio < 0 || alertaAtivo) {
    return;
  }

  DateTime agora = rtc.now();
  int64_t diaAtual = agora.unixtime() / 86400LL;

  if (agora.hour() != horaRemedio || agora.minute() != minutoRemedio ||
      diaAtual == ultimoDiaAlertado) {
    return;
  }

  // Se o rearme manual estiver em andamento, aguarda o servo neste minuto.
  if (posicaoServo < TOTAL_POSICOES && anguloAtualServo != ANGULOS_SERVO[posicaoServo]) {
    return;
  }

  ultimoDiaAlertado = diaAtual;
  alertaAtivo = true;
  inicioAlerta = millis();
  inicioNota = inicioAlerta;
  notaAtual = 0;

  if (posicaoServo >= TOTAL_POSICOES - 1) {
    Serial.println("Alarme disparou, mas o servo chegou ao fim do curso.");
    mostrarMensagem("FIM DO CURSO", "Rearme com D");
    return;
  }

  if (!posicionarServo(posicaoServo + 1)) {
    Serial.println("Alarme disparou, mas o servo nao avancou.");
    return;
  }

  Serial.printf("ALERTA: TOMAR REMEDIO! %02d:%02d\n", agora.hour(), agora.minute());

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("TOMAR REMEDIO");
  lcd.setCursor(0, 1);
  lcd.print("Hora: ");

  imprimirDoisDigitosLCD(agora.hour());
  lcd.print(":");
  imprimirDoisDigitosLCD(agora.minute());
}

void controlarAlerta() {
  if (!alertaAtivo) {
    return;
  }

  unsigned long agora = millis();
  if (agora - inicioAlerta < DURACAO_ALERTA) {
    tocarMelodia(agora);
    return;
  }

  digitalWrite(BUZZER_PIN, LOW);
  alertaAtivo = false;
  Serial.println("Alerta finalizado.");
  mostrarMensagem("Alerta encerrado", "Alarme diario");
}

void tocarMelodia(unsigned long agora) {
  if (agora - inicioNota >= MELODIA_ALARME[notaAtual].duracao) {
    notaAtual = (notaAtual + 1) % TOTAL_NOTAS;
    inicioNota = agora;
  }

  const Nota& nota = MELODIA_ALARME[notaAtual];
  if (nota.frequencia == 0 || agora - inicioNota >= nota.duracao - PAUSA_ENTRE_NOTAS) {
    digitalWrite(BUZZER_PIN, LOW);
    return;
  }

  if (!BUZZER_PASSIVO) {
    digitalWrite(BUZZER_PIN, HIGH);
    return;
  }

  // O buzzer usa o tempo do loop, sem reconfigurar o PWM do servo.
  const unsigned long meioPeriodo = 500000UL / nota.frequencia;
  const bool nivelAlto = (micros() / meioPeriodo) % 2 != 0;
  digitalWrite(BUZZER_PIN, nivelAlto ? HIGH : LOW);
}

void mostrarMensagem(const char* linha1, const char* linha2) {
  char mensagem1[17];
  char mensagem2[17];

  snprintf(mensagem1, sizeof(mensagem1), "%-16.16s", linha1);
  snprintf(mensagem2, sizeof(mensagem2), "%-16.16s", linha2);
  mensagemAte = millis() + DURACAO_MENSAGEM;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(mensagem1);
  lcd.setCursor(0, 1);
  lcd.print(mensagem2);
}

void atualizarLCD() {
  if (alertaAtivo) {
    return;
  }

  unsigned long agoraMs = millis();

  if (agoraMs - ultimoUpdateLCD < INTERVALO_LCD) {
    return;
  }

  ultimoUpdateLCD = agoraMs;

  if (mensagemAte != 0 && (int32_t)(mensagemAte - agoraMs) > 0) {
    return;
  }

  mensagemAte = 0;

  if (!horaValidaRTC) {
    lcd.setCursor(0, 0);
    lcd.print("SEM HORA VALIDA ");
    lcd.setCursor(0, 1);
    lcd.print("Confira WiFi/RTC");
    return;
  }

  if (qtdDigitos > 0) {
    lcd.setCursor(0, 0);
    lcd.print("Horario HHMM:   ");
    lcd.setCursor(0, 1);
    lcd.print("                ");
    lcd.setCursor(0, 1);
    lcd.print(horario);
    return;
  }

  DateTime agora = rtc.now();

  lcd.setCursor(0, 0);
  imprimirDoisDigitosLCD(agora.day());
  lcd.print("/");
  imprimirDoisDigitosLCD(agora.month());
  lcd.print("/");
  lcd.print(agora.year());
  lcd.print("      ");

  lcd.setCursor(0, 1);
  imprimirDoisDigitosLCD(agora.hour());
  lcd.print(":");
  imprimirDoisDigitosLCD(agora.minute());
  lcd.print(":");
  imprimirDoisDigitosLCD(agora.second());
  lcd.print("        ");
}

void imprimirDoisDigitosLCD(int valor) {
  if (valor < 10) {
    lcd.print("0");
  }

  lcd.print(valor);
}