# Próximas etapas

[Início](README.md) · [Roteiro de verificação](docs/testes.md)

Com os 14 casos aprovados pelo autor, o próximo passo é documentar a montagem e os registros de cada ensaio para facilitar a reprodução.

## 1. Reproduzir a montagem

- [x] Registrar a [compilação de referência](docs/montagem.md#compilação-de-referência) com placa, CLI, core e bibliotecas.
- [ ] Conferir o inventário e completar o esquema de alimentação a partir da montagem real.
- [x] Registrar a aprovação do autor nos 14 casos da [matriz de testes](docs/testes.md#matriz-de-casos).
- [ ] Documentar a placa, a revisão gravada e as observações de [reinício e fim de curso](https://github.com/ViniciusCavassani/Dispenser-arduino/issues/3).

**Critério de conclusão.** Outra pessoa consegue identificar a revisão testada e comparar o observado com o previsto em cada caso.

## 2. Validar a recuperação de estado

- [x] Simular a interrupção antes da conclusão do movimento e o reinício após o avanço.
- [x] Guardar o agendamento, o dia, o alvo e a operação pendente em um registro persistente.
- [ ] Registrar a referência de tempo usada no T09 e avaliar como medir a posição física do disco.

**Critério de conclusão.** Os ensaios físicos registram quais previsões da simulação foram confirmadas e onde houve divergência.

## 3. Facilitar a reprodução do mecanismo

- [ ] Registrar dimensões, tolerâncias observadas e a referência de alinhamento do disco.
- [ ] Conferir autoria e permissões antes de publicar arquivos de fabricação.
- [ ] Vincular cada demonstração à revisão do firmware e à montagem usada.

**Critério de conclusão.** As informações mecânicas distinguem o que foi medido do que ainda precisa de confirmação.
