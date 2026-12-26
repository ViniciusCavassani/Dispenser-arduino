// Dublês de hardware para testar o sketch no computador. Execute com sh tests/verificar.sh.
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

using byte = uint8_t;
enum { LOW, HIGH, OUTPUT, WIFI_STA, WIFI_OFF, WL_CONNECTED };
unsigned long tempo;
unsigned long millis() { return tempo; }
unsigned long micros() { return tempo * 1000; }
void delay(unsigned long ms) { tempo += ms; }
void pinMode(int, int) {}
void digitalWrite(int, int) {}
struct {
  void begin(int) {}
  template<class... T> void print(T...) {}
  template<class... T> void println(T...) {}
  template<class... T> void printf(T...) {}
} Serial;
struct {
  void mode(int) {}
  void begin(const char*, const char*) {}
  int status() const { return 0; }
  void disconnect() {}
} WiFi;
void configTime(long, int, const char*, const char*) {}
bool getLocalTime(struct tm*, int) { return false; }

struct {
  bool presente = true;
  void begin(int, int) {}
  void beginTransmission(int endereco) { assert(endereco == 0x68); }
  int endTransmission() const { return presente ? 0 : 2; }
} Wire;

// Datas simuladas em março de 2026. Os testes controlam o dia, hora e minuto.
struct DateTime {
  int ano, mes, dia, h, m, s;
  bool valida = true;
  DateTime(int a=2026, int b=3, int d=1, int x=14, int y=29, int z=0)
     : ano(a), mes(b), dia(d), h(x), m(y), s(z) {}
  int year() const { return ano; }
  int month() const { return mes; }
  int day() const { return dia; }
  int hour() const { return h; }
  int minute() const { return m; }
  int second() const { return s; }
  bool isValid() const { return valida; }
  uint32_t unixtime() const { return (20512UL + dia) * 86400UL + h * 3600 + m * 60 + s; }
};
struct RTC_DS1307 {
  DateTime data;
  bool ativo = true;
  bool begin() { return Wire.presente; }
  bool isrunning() const { return ativo; }
  DateTime now() const { return data; }
  void adjust(DateTime t) { data = t; }
};
struct LiquidCrystal_I2C {
  std::string linhas[2];
  int linha = 0;
  LiquidCrystal_I2C(int, int, int) {}
  void init() {}
  void backlight() {}
  void clear() { linhas[0].clear(); linhas[1].clear(); }
  void setCursor(int coluna, int l) { assert(coluna == 0); linha = l; linhas[l].clear(); }
  void print(const char* s) { linhas[linha] += s; }
  void print(int n) { linhas[linha] += std::to_string(n); }
};
#define makeKeymap(x) (&(x)[0][0])
struct Keypad {
  char tecla = 0;
  Keypad(char*, byte*, byte*, int, int) {}
  char getKey() { const char t = tecla; tecla = 0; return t; }
};
struct Servo {
  bool ligado = false, defeito = false;
  std::vector<int> comandos;
  void setPeriodHertz(int) {}
  void attach(int, int, int) { ligado = !defeito; }
  bool attached() const { return ligado; }
  void write(int a) { assert(ligado && a >= 0 && a <= 180); comandos.push_back(a); }
};
struct Preferences {
  bool abrir = true, gravar = true;
  int legado = -1;
  std::vector<byte> dados;
  bool begin(const char*, bool) { return abrir; }
  bool isKey(const char* chave) const {
    if (!strcmp(chave, "posicao30")) return legado >= 0;
    assert(!strcmp(chave, "estadoV1"));
    return !dados.empty();
  }
  byte getUChar(const char*, byte padrao) const { return legado < 0 ? padrao : legado; }
  size_t getBytesLength(const char*) const { return dados.size(); }
  size_t getBytes(const char*, void* alvo, size_t n) const {
    if (n != dados.size()) return 0;
    memcpy(alvo, dados.data(), n);
    return n;
  }
  size_t putBytes(const char*, const void* origem, size_t n) {
    if (!gravar) return 0;
    const byte* p = static_cast<const byte*>(origem);
    dados.assign(p, p+n);
    return n;
  }
};

#include "../DispenserArduino/DispenserArduino.ino"

// Limpar a RAM e conservar somente a memória persistente e o relógio externo.
void reiniciar() {
  tempo = ultimaLeituraRTC = ultimoUpdateLCD = mensagemAte = 0;
  servo = Servo();
  horaRemedio = minutoRemedio = ultimoDiaAlertado = -1;
  qtdDigitos = posicaoServo = 0;
  horario[0] = keypad.tecla = 0;
  anguloAtualServo = ANGULOS_SERVO[0];
  alertaAtivo = emMovimento = conferirDisco = falhaServo = falhaMemoria = false;
  horaValidaRTC = memoriaServoAberta = false;
  setup();
  assert(!servo.attached() && servo.comandos.empty());
}
void iniciar() {
  memoriaServo = Preferences();
  rtc = RTC_DS1307();
  Wire.presente = true;
  reiniciar();
}
void digitar(const char* teclas) {
  for (; *teclas; ++teclas) {
    keypad.tecla = *teclas;
    lerTeclado();
  }
}
void passar(unsigned long ms) {
  tempo += ms;
  loop();
}
void terminarMovimento() {
  for (int i=0; i<220 && emMovimento; ++i) passar(20);
  assert(!emMovimento);
}
void disparar() {
  digitar("1430#");
  rtc.data.m = 30;
  passar(250);
}
void testarAgenda() {
  iniciar();
  digitar("12#*2460#");
  assert(horaRemedio == -1 && memoriaServo.dados.empty());
  digitar("1430#");
  reiniciar();
  assert(horaRemedio == 14 && minutoRemedio == 30);
  rtc.data.m = 30;
  passar(250);
  assert(alertaAtivo && emMovimento && posicaoServo == 1);
  terminarMovimento();
  assert(servo.comandos.back() == 150);
  reiniciar();
  passar(250);
  assert(!alertaAtivo && posicaoServo == 1 && servo.comandos.empty());
  rtc.data.dia++;
  passar(250);
  assert(alertaAtivo && posicaoServo == 2);
  terminarMovimento();
  passar(30000);
  rtc.data.dia--;
  passar(250);
  assert(!alertaAtivo && posicaoServo == 2);
  digitar("C");
  reiniciar();
  assert(horaRemedio == -1 && posicaoServo == 2);
  iniciar();
  digitar("1429#");
  reiniciar();
  passar(250);
  assert(!alertaAtivo);
  rtc.data.dia++;
  passar(250);
  assert(alertaAtivo);
}
void testarInterrupcao() {
  iniciar();
  disparar();
  passar(20);
  assert(emMovimento);
  reiniciar();
  passar(3000);
  assert(conferirDisco && lcd.linhas[0].find("CONFIRA") == 0);
  rtc.data.dia++;
  passar(250);
  assert(!alertaAtivo && servo.comandos.empty());
  digitar("C");
  reiniciar();
  assert(conferirDisco && horaRemedio == -1);
  digitar("D");
  terminarMovimento();
  assert(servo.comandos.size() == 1 && servo.comandos.back() == 180);
  reiniciar();
  assert(!conferirDisco && posicaoServo == 0);
  iniciar();
  disparar();
  reiniciar();
  rtc.data.dia++;
  passar(250);
  digitar("D");
  terminarMovimento();
  assert(!alertaAtivo && posicaoServo == 0);
  reiniciar();
  passar(250);
  assert(!alertaAtivo && servo.comandos.empty());
}
void testarCurso() {
  iniciar();
  digitar("1430#");
  rtc.data.m = 30;
  for (int i=1; i<=6; ++i) {
    rtc.data.dia = i;
    passar(250);
    assert(alertaAtivo && posicaoServo == i);
    terminarMovimento();
    assert(servo.comandos.back() == 180 - i*30);
    passar(30000);
  }
  reiniciar();
  rtc.data.dia++;
  passar(250);
  assert(alertaAtivo && posicaoServo == 6 && servo.comandos.empty());
  assert(lcd.linhas[0].find("FIM DO CURSO") == 0);
  passar(30000);
  digitar("D");
  terminarMovimento();
  assert(posicaoServo == 5 && servo.comandos.back() == 30);
}
void testarFalhas() {
  iniciar();
  digitar("1430#");
  rtc.data.m = 30;
  Wire.presente = false;
  passar(250);
  assert(!horaValidaRTC && !alertaAtivo);
  Wire.presente = true;
  rtc.ativo = false;
  passar(250);
  assert(!horaValidaRTC && !alertaAtivo);
  rtc.ativo = true;
  rtc.data.valida = false;
  passar(250);
  assert(!horaValidaRTC && servo.comandos.empty());
  rtc.data.valida = true;
  memoriaServo.gravar = false;
  passar(250);
  assert(falhaMemoria && servo.comandos.empty());
  iniciar();
  disparar();
  memoriaServo.gravar = false;
  terminarMovimento();
  assert(falhaMemoria);
  memoriaServo.gravar = true;
  reiniciar();
  assert(conferirDisco);
  iniciar();
  servo.defeito = true;
  disparar();
  assert(falhaServo && conferirDisco && servo.comandos.empty());
  servo.defeito = false;
  digitar("D");
  terminarMovimento();
  assert(!alertaAtivo && posicaoServo == 0);
  reiniciar();
  passar(250);
  assert(!alertaAtivo && servo.comandos.empty());
  iniciar();
  memoriaServo.legado = 3;
  reiniciar();
  assert(!falhaMemoria && posicaoServo == 3 && horaRemedio == -1);
  memoriaServo.legado = 9;
  reiniciar();
  assert(falhaMemoria);
  memoriaServo.dados = {1,2};
  reiniciar();
  assert(falhaMemoria);
  memoriaServo.abrir = false;
  reiniciar();
  assert(falhaMemoria);
}
int main() {
  testarAgenda();
  testarInterrupcao();
  testarCurso();
  testarFalhas();
  puts("OK: agenda, interrupção, curso, relógio, servo e armazenamento simulados.");
}
