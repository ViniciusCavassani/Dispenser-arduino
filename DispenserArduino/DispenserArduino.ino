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

// Um único registro NVS mantém agenda, dia e alvo coerentes em cada transição.
// Campos de largura fixa, sem ponteiros. A NVS também verifica a integridade.
struct Estado {
  uint32_t versao;
  int32_t minutoDoDia;  // -1 desativa o alarme
  int32_t dia;          // último dia reservado, em dias desde a época Unix
  uint32_t alvo;
  uint32_t pendente;    // 1 entre a reserva do movimento e o fim da sequência
};
const char* CHAVE_ESTADO = "estadoV1";
bool falhaMemoria = false;
bool conferirDisco = false;
bool emMovimento = false;
bool falhaServo = false;
unsigned long ultimaLeituraRTC = 0;
DateTime horaLida;

unsigned long ultimoUpdateLCD = 0;
unsigned long mensagemAte = 0;

void restaurarEstado();
bool gravarEstado(int minutos, int32_t dia, byte alvo, bool pendente);
bool lerRTC();
bool sincronizarRTCComInternet();
bool dataRTCValida(const DateTime& data);
bool posicionarServo(byte novaPosicao, int32_t dia);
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
  restaurarEstado();

  if (!rtc.begin()) {
    Serial.println("ERRO: RTC nao encontrado!");
    mostrarMensagem("ERRO NO RTC", "Verifique fios");

    while (true) {
      delay(100);
    }
  }

  const bool sincronizado = sincronizarRTCComInternet();
  horaValidaRTC = lerRTC();
  if (!sincronizado && horaValidaRTC) {
    Serial.println("Usando horario guardado no RTC.");
  }
  if (!horaValidaRTC) {
    mostrarMensagem("SEM HORA VALIDA", "Confira WiFi/RTC");
  } else if (falhaMemoria) {
    mostrarMensagem("ERRO NA MEMORIA", "Mov. bloqueado");
  } else if (conferirDisco) {
    mostrarMensagem("CONFIRA O DISCO", "D: zerar vazio");
  } else if (horaRemedio >= 0) {
    char linha[17];
    snprintf(linha, sizeof(linha), "Alarme %02d:%02d", horaRemedio, minutoRemedio);
    mostrarMensagem(linha, "C cancela");
    Serial.println(linha);
  } else {
    mostrarMensagem("Digite HHMM", "Confirme com #");
  }

  Serial.println("Digite HHMM e confirme com #. O servo avanca 30 graus no horario do alarme.");
  Serial.println("* limpa os digitos. C sem digitos cancela o alarme.");
  Serial.println("D com disco vazio: volta 30 graus ou retorna a 180 apos interrupcao.");
}

void loop() {
  if (millis() - ultimaLeituraRTC >= 250UL) {
    ultimaLeituraRTC = millis();
    horaValidaRTC = lerRTC();
  }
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

  if (!recebeuHora || horaInternet.tm_year + 1900 < 2024 || horaInternet.tm_year + 1900 > 2099) {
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

  if (!dataRTCValida(novaHora)) return false;
  rtc.adjust(novaHora);
  Serial.println("RTC sincronizado com NTP.");
  return true;
}

bool dataRTCValida(const DateTime& data) {
  return data.year() >= 2024 && data.year() <= 2099 &&
         data.month() >= 1 && data.month() <= 12 &&
         data.day() >= 1 && data.day() <= 31 &&
         data.hour() < 24 && data.minute() < 60 && data.second() < 60 &&
         data.isValid();
}

bool lerRTC() {
  Wire.beginTransmission(0x68);
  if (Wire.endTransmission() != 0 || !rtc.isrunning()) return false;
  const DateTime leitura = rtc.now();
  if (!dataRTCValida(leitura)) return false;
  horaLida = leitura;
  return true;
}

void restaurarEstado() {
  falhaMemoria = true;  // Só liberar após validar todos os campos.
  if (!memoriaServoAberta) return;
  Estado e = {1, -1, -1, 0, 0};
  if (memoriaServo.isKey(CHAVE_ESTADO)) {
    if (memoriaServo.getBytesLength(CHAVE_ESTADO) != sizeof(e) ||
        memoriaServo.getBytes(CHAVE_ESTADO, &e, sizeof(e)) != sizeof(e)) return;
  } else if (memoriaServo.isKey(CHAVE_POSICAO_SERVO)) {
    // A versão anterior só guardava o alvo. Não há como recuperar a agenda antiga.
    e.alvo = memoriaServo.getUChar(CHAVE_POSICAO_SERVO, 255);
  }
  if (e.versao != 1 || e.alvo >= TOTAL_POSICOES || e.pendente > 1 ||
      e.minutoDoDia < -1 || e.minutoDoDia >= 1440 ||
      e.dia < -1 || e.dia > 47481) return;  // 31/12/2099
  horaRemedio = e.minutoDoDia < 0 ? -1 : e.minutoDoDia / 60;
  minutoRemedio = e.minutoDoDia < 0 ? -1 : e.minutoDoDia % 60;
  ultimoDiaAlertado = e.dia;
  posicaoServo = e.alvo;
  anguloAtualServo = ANGULOS_SERVO[posicaoServo];
  conferirDisco = e.pendente != 0;
  falhaMemoria = false;
  // Não energizar o servo na partida. Um alvo salvo não confirma posição física.
  Serial.printf("Alvo salvo: %d graus. Conferir disco: %d\n", anguloAtualServo, conferirDisco);
}

bool gravarEstado(int minutos, int32_t dia, byte alvo, bool pendente) {
  Estado e = {1, minutos, dia, alvo, pendente ? 1U : 0U};
  if (falhaMemoria || !memoriaServoAberta ||
      memoriaServo.putBytes(CHAVE_ESTADO, &e, sizeof(e)) != sizeof(e)) {
    falhaMemoria = true;
    mostrarMensagem("ERRO AO SALVAR", "Mov. bloqueado");
    return false;
  }
  return true;
}

bool posicionarServo(byte novaPosicao, int32_t dia) {
  if (falhaMemoria || emMovimento || novaPosicao >= TOTAL_POSICOES) return false;
  const int minutos = horaRemedio < 0 ? -1 : horaRemedio * 60 + minutoRemedio;
  // Reservar antes do primeiro comando físico. Um reinício deixa o disco bloqueado.
  if (!gravarEstado(minutos, dia, novaPosicao, true)) return false;
  ultimoDiaAlertado = dia;
  const bool recuperando = conferirDisco;
  const bool anexar = !servo.attached();
  if (anexar) {
    servo.setPeriodHertz(50);
    servo.attach(SERVO_PIN, 500, 2400);
    if (!servo.attached()) {
      conferirDisco = falhaServo = true;
      mostrarMensagem("ERRO NO SERVO", "Confira o pino");
      return false;
    }
  }
  // Após interrupção não reproduzir o alvo que ficou pendente.
  if (recuperando) anguloAtualServo = ANGULOS_SERVO[novaPosicao];
  if (anexar || recuperando) servo.write(anguloAtualServo);
  conferirDisco = falhaServo = false;
  posicaoServo = novaPosicao;
  emMovimento = true;
  ultimoPassoServo = millis();
  Serial.printf("Alvo do servo: %d graus\n", ANGULOS_SERVO[posicaoServo]);
  return true;
}

void atualizarServo() {
  if (!emMovimento) return;
  if (!servo.attached()) {
    emMovimento = false;
    conferirDisco = falhaServo = true;
    mostrarMensagem("ERRO NO SERVO", "Confira o pino");
    return;
  }
  const int alvo = ANGULOS_SERVO[posicaoServo];
  const unsigned long agora = millis();
  if (anguloAtualServo == alvo) {
    if (agora - ultimoPassoServo < 500UL) return;
    // Só a sequência de comandos terminou. Não há sensor de posição no disco.
    emMovimento = false;
    const int minutos = horaRemedio < 0 ? -1 : horaRemedio * 60 + minutoRemedio;
    gravarEstado(minutos, ultimoDiaAlertado, posicaoServo, false);
    return;
  }
  if (agora - ultimoPassoServo < INTERVALO_PASSO_SERVO) return;
  ultimoPassoServo = agora;
  anguloAtualServo += anguloAtualServo < alvo ? 1 : -1;
  servo.write(anguloAtualServo);
}

void lerTeclado() {
  if (alertaAtivo || emMovimento || falhaMemoria) return;

  char tecla = keypad.getKey();

  if (!tecla) {
    return;
  }

  // O bloqueio de recuperação também deve permitir limpar a digitação anterior.
  if (tecla == '*' && conferirDisco) {
    qtdDigitos = 0;
    horario[0] = '\0';
    return;
  }
  if (tecla == 'C' && qtdDigitos == 0) {
    if (gravarEstado(-1, ultimoDiaAlertado, posicaoServo, conferirDisco)) {
      horaRemedio = minutoRemedio = -1;
      mostrarMensagem("Alarme cancelado", "Digite HHMM");
    }
    return;
  }
  if (conferirDisco) {
    // D é uma solicitação explícita de retorno com o disco vazio.
    if (tecla == 'D' && qtdDigitos == 0) {
      int32_t dia = ultimoDiaAlertado;
      // Um retorno manual no minuto do alarme não deve ser seguido de avanço.
      if (horaValidaRTC && horaLida.hour() == horaRemedio && horaLida.minute() == minutoRemedio) {
        const int32_t hoje = horaLida.unixtime() / 86400UL;
        if (hoje > dia) dia = hoje;
      }
      if (posicionarServo(0, dia)) mostrarMensagem("Alvo 180 graus", "Confira o disco");
    }
    return;
  }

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
      mostrarMensagem("Alvo 180 graus", "Digite HHMM");
      return;
    }

    const byte novaPosicao = posicaoServo - 1;

    if (posicionarServo(novaPosicao, ultimoDiaAlertado)) {
      char linha[17];
      snprintf(linha, sizeof(linha), "Alvo %d graus", ANGULOS_SERVO[novaPosicao]);
      mostrarMensagem(linha, "Confira o disco");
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

  horaValidaRTC = lerRTC();
  if (!horaValidaRTC) {
    mostrarMensagem("SEM HORA VALIDA", "Confira WiFi/RTC");
    return;
  }

  if (hora == horaRemedio && minuto == minutoRemedio) {
    mostrarMensagem("Horario ja salvo", "Digite outro");
    return;
  }

  const DateTime agora = horaLida;
  const bool alarmeAmanha = hora * 60 + minuto <= agora.hour() * 60 + agora.minute();

  // Um horário novo vale para a próxima ocorrência, nunca retroativamente.
  const int32_t dia = alarmeAmanha ? int32_t(agora.unixtime() / 86400UL) : -1;
  if (!gravarEstado(hora * 60 + minuto, dia, posicaoServo, false)) return;
  horaRemedio = hora;
  minutoRemedio = minuto;
  ultimoDiaAlertado = dia;

  char linha[17];
  snprintf(linha, sizeof(linha), "Horario: %02d:%02d", horaRemedio, minutoRemedio);

  mostrarMensagem(alarmeAmanha ? "Alarme amanha" : "Alarme diario", linha);
  Serial.printf("Alarme diario programado: %02d:%02d\n", horaRemedio, minutoRemedio);
}

void verificarHorario() {
  if (!horaValidaRTC || horaRemedio < 0 || minutoRemedio < 0 || alertaAtivo ||
      emMovimento || falhaMemoria || conferirDisco) return;

  const DateTime agora = horaLida;
  const int32_t diaAtual = agora.unixtime() / 86400UL;
  if (agora.hour() != horaRemedio || agora.minute() != minutoRemedio ||
      diaAtual <= ultimoDiaAlertado) return;

  const bool fim = posicaoServo == TOTAL_POSICOES - 1;
  if (fim) {
    if (!gravarEstado(horaRemedio * 60 + minutoRemedio, diaAtual, posicaoServo, false)) return;
  } else if (!posicionarServo(posicaoServo + 1, diaAtual)) {
    return;
  }
  ultimoDiaAlertado = diaAtual;
  alertaAtivo = true;
  inicioAlerta = millis();
  inicioNota = inicioAlerta;
  notaAtual = 0;

  if (fim) {
    Serial.println("Fim de curso. Sem avanco.");
    mostrarMensagem("FIM DO CURSO", "D: disco vazio");
    return;
  }

  Serial.printf("Alarme do prototipo: %02d:%02d\n", agora.hour(), agora.minute());

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ALARME DIARIO");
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
  if (!falhaMemoria && !conferirDisco && posicaoServo < TOTAL_POSICOES - 1) {
    mostrarMensagem("Alerta encerrado", "Alarme diario");
  }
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
  if (falhaMemoria || conferirDisco) {
    lcd.setCursor(0, 0);
    lcd.print(falhaMemoria ? "ERRO NA MEMORIA " :
              (falhaServo ? "ERRO NO SERVO   " : "CONFIRA O DISCO "));
    lcd.setCursor(0, 1);
    lcd.print(falhaMemoria ? "Mov. bloqueado  " : "D: zerar vazio  ");
    return;
  }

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

  if (posicaoServo == TOTAL_POSICOES - 1 && !emMovimento) {
    lcd.setCursor(0, 0);
    lcd.print("FIM DO CURSO    ");
    lcd.setCursor(0, 1);
    imprimirDoisDigitosLCD(horaLida.hour());
    lcd.print(":");
    imprimirDoisDigitosLCD(horaLida.minute());
    lcd.print(" D: vazio  ");
    return;
  }

  const DateTime agora = horaLida;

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
