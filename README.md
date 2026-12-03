# Dispenser de medicamentos com ESP32

Protótipo educacional de organização e lembrete de medicamentos. O sistema usa um teclado 4x4 para cadastrar um horário, um RTC DS1307 para manter a hora, um LCD 16x2 para exibir mensagens e um microservo SG90 para avançar o disco rotativo.

> Este projeto é um protótipo. A demonstração usa itens cenográficos e não comprova a dosagem correta de medicamentos, a ingestão ou a segurança de um tratamento. Não use o protótipo como único meio de controle de medicamentos.

## Protótipo físico

O conjunto tem uma estrutura e um disco compartimentado impressos em 3D. A versão apresentada reúne ESP32, RTC, LCD, teclado, buzzer ativo e servo. A foto mostra o disco carregado para demonstração. O vídeo registra o funcionamento do protótipo.

![Vista superior do disco compartimentado do dispenser](images/dispenser-atual.jpg)

[Assistir à demonstração em vídeo](videos/demonstracao-dispenser.mp4)

## Funcionamento

O usuário digita um horário no formato `HHMM` e confirma com `#`. O alarme se repete diariamente enquanto o ESP32 permanece ligado. No disparo, o código mostra a mensagem no LCD, aciona o buzzer por aproximadamente 30 segundos e avança o servo um grau por vez até a próxima posição de 30 graus.

As posições do servo seguem a sequência `180°, 150°, 120°, 90°, 60°, 30° e 0°`. O índice da posição é armazenado na memória não volátil `Preferences`, para que o ESP32 recupere a posição configurada depois de reiniciar. A tecla `D`, sem dígitos em edição, retorna uma posição por toque. O servo mantém a posição atingida após o alerta.

O RTC pode receber a hora por NTP quando uma rede Wi-Fi é configurada no código. Sem conexão, o programa tenta usar a hora válida que já está guardada no DS1307.

## Demonstração

1. Confira a hora apresentada no LCD.
2. Digite o próximo horário em `HHMM` e pressione `#`.
3. No horário programado, observe a mensagem no LCD, o alerta sonoro e o avanço do disco.
4. Para retornar o servo uma posição, pressione `D` sem estar digitando um horário.

A tecla `*` apaga os dígitos digitados. O código exige quatro números e rejeita horas acima de 23 ou minutos acima de 59. Se a posição salva chegar ao limite final, use `D` para retornar o mecanismo antes do próximo avanço.

## Componentes

| Componente | Função |
|---|---|
| ESP32 DevKit | Executa o programa e controla os módulos |
| RTC DS1307 | Mantém data e hora com bateria de backup |
| LCD 16x2 com I²C | Mostra hora, mensagens e estado do sistema |
| Teclado matricial 4x4 | Cadastra o horário e rearma o disco |
| Microservo SG90 | Avança o disco em passos de 30° |
| Buzzer ativo | Emite o alerta sonoro |
| Estrutura e disco impressos em 3D | Organizam os compartimentos e o mecanismo |

## Ligações do firmware

| Sinal | GPIO do ESP32 |
|---|---:|
| SDA do RTC e LCD | 21 |
| SCL do RTC e LCD | 22 |
| Linhas do teclado | 23, 19, 18, 5 |
| Colunas do teclado | 17, 16, 4, 2 |
| Sinal do servo | 25 |
| Buzzer ativo | 26 |

O LCD está configurado no endereço I²C `0x27`. Confirme o endereço do seu módulo. Alimente o servo com uma fonte dimensionada para a corrente de partida e una o GND dessa fonte ao GND do ESP32. Não alimente o servo pelo pino de 3,3 V.

## Código

- Versão atual com Wi-Fi/NTP opcional, RTC, servo, memória de posição e buzzer: [`DispenserArduino.ino`](DispenserArduino/DispenserArduino.ino)
- Versão anterior com RTC e alerta por LED: [`dispenser.ino`](dispenser/dispenser.ino)
- Simulação Wokwi da versão com servo: [abrir simulação](https://wokwi.com/projects/463943057892354049)

## Bibliotecas e instalação

A versão atual usa:

- RTClib
- LiquidCrystal_I2C
- Keypad
- ESP32Servo
- Preferences, incluída no core ESP32

Abra somente o arquivo `.ino` da versão desejada na Arduino IDE, instale as bibliotecas correspondentes, selecione uma placa ESP32 compatível e a porta correta. Para sincronizar por Wi-Fi, configure `WIFI_SSID` e `WIFI_SENHA` localmente. Não publique credenciais no repositório.

O Monitor Serial usa `115200` baud e informa o estado do RTC, da sincronização e do servo.

## O que este projeto demonstra

- Programação embarcada em C++ para ESP32.
- Integração de RTC, LCD I²C, teclado matricial, servo e buzzer.
- Sincronização de horário por NTP com alternativa de relógio local.
- Armazenamento da posição do mecanismo em memória não volátil.
- Modelagem e montagem de um protótipo com peças impressas em 3D.

## Limitações do protótipo

O firmware avança o servo em posições de 30° e salva o índice da posição. A quantidade de compartimentos e o encaixe mecânico precisam corresponder ao passo angular do disco. A foto e o vídeo documentam a montagem e sua demonstração, mas não são ensaios de precisão de dose, confiabilidade de longo prazo ou uso clínico.
