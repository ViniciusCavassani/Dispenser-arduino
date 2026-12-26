# Histórico das variantes

[Início](README.md) · [Operação do dispenser](docs/operacao.md)

O projeto começou com um aviso por LED. Na versão com servo e buzzer, o ESP32 passou a coordenar o aviso sonoro e o avanço do disco impresso em 3D.

## Variante com servo e buzzer

[DispenserArduino.ino](DispenserArduino/DispenserArduino.ino)

- O alarme diário passou da RAM para a memória persistente. A tecla `C` sem digitação cancela o horário salvo.
- A partida recupera a agenda e o alvo sem comandar o servo. O dia reservado evita repetição do mesmo evento após reinício.
- Após movimento interrompido, o retorno a 180° exige conferência do disco vazio e comando manual com `D`.
- Uma falha de gravação bloqueia novos movimentos. A leitura do relógio é verificada durante a execução.
- Sincronização NTP opcional na inicialização e relógio DS1307.
- Avanço em passos de 30°, rearme manual com `D` e persistência do índice alvo.
- Aviso sonoro de cerca de 30 segundos e indicação de fim de curso.

[Ambiente de compilação](docs/montagem.md#compilação-de-referência) · [Simulação e aprovação dos 14 casos pelo autor](docs/testes.md)

## Variante anterior com LED

[dispenser.ino](dispenser/dispenser.ino)

- Entrada de horário pelo teclado, RTC, LCD e alerta visual por LED.
- Limpeza do horário depois do alerta.
