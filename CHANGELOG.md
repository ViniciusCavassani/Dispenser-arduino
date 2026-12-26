# Histórico das variantes

[Início](README.md) · [Próximas etapas](ROADMAP.md)

Este histórico compara os sketches preservados no repositório. Os nomes descrevem variantes, sem atribuir datas ou números de lançamento.

## Variante com servo e buzzer

[DispenserArduino.ino](DispenserArduino/DispenserArduino.ino)

- Alarme diário em memória volátil com teclado e LCD.
- Sincronização NTP opcional na inicialização e relógio DS1307.
- Avanço em passos de 30°, rearme manual com `D` e persistência do índice alvo.
- Aviso sonoro de cerca de 30 segundos e indicação de fim de curso.

## Variante anterior com LED

[dispenser.ino](dispenser/dispenser.ino)

- Entrada de horário pelo teclado, RTC, LCD e alerta visual por LED.
- Limpeza do horário depois do alerta.

## Registro das próximas alterações

Ao publicar uma nova revisão, informe o commit, o que mudou no comportamento, os testes realizados e as limitações que permaneceram. Separe alterações de documentação das alterações de firmware.
