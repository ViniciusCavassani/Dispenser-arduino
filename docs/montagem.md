# Montagem do protótipo

[Visão geral](../README.md) · [Firmware com servo](../DispenserArduino/DispenserArduino.ino) · [Operação](operacao.md) · [Testes](testes.md)

## Inventário de referência

A tabela organiza os componentes da montagem por função. Para reproduzir o circuito, confira a pinagem e os requisitos elétricos da sua placa, da fonte e de cada módulo.

| Quantidade | Componente | Conferência antes da demonstração |
| ---: | --- | --- |
| 1 | ESP32 DevKit | Modelo selecionado na IDE e GPIOs disponíveis |
| 1 | RTC DS1307 | Relógio em funcionamento, data e alimentação de backup |
| 1 | LCD 16×2 com adaptador I²C | Endereço do módulo e ajuste de contraste |
| 1 | Teclado matricial 4×4 | Ordem dos quatro fios de linha e dos quatro de coluna |
| 1 | Servo SG90 | Curso livre e alinhamento mecânico com o disco vazio |
| 1 | Buzzer ativo | Configuração padrão do firmware |
| 1 conjunto | Estrutura e disco impresso | Espaçamento e alinhamento dos compartimentos com a abertura |
| Conforme a montagem | Fonte do servo, cabos e conexões | Conferir os requisitos de cada módulo antes de energizar |

[Foto da protoboard](../images/prototipo-eletronico.jpg) · [Peças no Blender](../images/modelo-3d-blender.jpg)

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

A tabela registra sinais lógicos. Antes da montagem, verifique a compatibilidade elétrica de cada módulo e dos resistores de pull-up do barramento. As fotos não substituem o esquema de alimentação.

## Ambiente da Arduino IDE

1. Selecione o suporte Arduino para ESP32, a placa usada na montagem e a porta correspondente.
2. Instale RTClib, LiquidCrystal_I2C, Keypad e ESP32Servo. Wire, WiFi e Preferences fazem parte do ambiente do ESP32. Registre a versão e o autor de cada biblioteca que a IDE realmente selecionou.
3. Abra [DispenserArduino.ino](../DispenserArduino/DispenserArduino.ino) na pasta de mesmo nome. Use **Verificar** antes de gravar. Preserve a saída da compilação caso precise investigar uma incompatibilidade.
4. Para uso sem rede, mantenha os campos Wi-Fi vazios e confirme que o RTC já tem hora válida. Se for usar NTP, configure os dados apenas na cópia local. O ajuste do firmware é UTC−3 fixo.
5. Depois de gravar, abra o Monitor Serial em 115200 baud. Compare a hora exibida com uma referência antes do [primeiro teste](testes.md).

### Se a inicialização falhar

- **Sem LCD** — verifique o endereço e o contraste. Identifique os dispositivos no barramento individualmente antes de avaliar o conjunto.
- **Sem RTC** — o firmware interrompe a partida se não encontrar o DS1307. A sincronização de rede também depende da presença do RTC.
- **Sem hora válida** — diferencie um módulo presente com hora incorreta de um módulo que não responde. Revise o estado do relógio e a configuração de rede.

## Compilação de referência

As versões abaixo identificam o ambiente de compilação do código publicado. O vídeo registra a apresentação do TCC.

| Ferramenta ou biblioteca | Versão ou configuração |
| --- | --- |
| Arduino CLI | 1.6.1 |
| ESP32 Dev Module | Arduino-ESP32 2.0.17, partição padrão |
| RTClib e Adafruit BusIO | 2.1.4 e 1.17.4 |
| LiquidCrystal I2C | 1.1.2 |
| Keypad | 3.1.1 |
| ESP32Servo | 1.2.1 |

Na raiz do repositório, com as dependências instaladas, execute `arduino-cli compile --fqbn esp32:esp32:esp32 DispenserArduino`. O programa ocupou 781.425 dos 1.310.720 bytes disponíveis. A biblioteca LiquidCrystal I2C declara suporte à arquitetura AVR e gerou um aviso no ESP32. Os casos que envolvem o visor constam na [matriz aprovada pelo autor](testes.md#matriz-de-casos).

Para reproduzir falhas de memória e interrupções de movimento sem desligar a placa, execute os [testes simulados](testes.md#simulação-no-computador).
