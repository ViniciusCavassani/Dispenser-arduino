# Próximas etapas

[Início](README.md) · [Roteiro de verificação](docs/testes.md)

A prioridade é entender como o protótipo se comporta em bancada. Estes itens são propostas e dependem de validação.

## 1. Reproduzir a montagem

- [ ] Registrar uma compilação com modelo da placa e versões da IDE, do core e das bibliotecas.
- [ ] Conferir o inventário e completar o esquema de alimentação a partir da montagem real.
- [ ] Executar a [matriz de testes](docs/testes.md), começando por [reinício e fim de curso](https://github.com/ViniciusCavassani/Dispenser-arduino/issues/3).

**Critério de conclusão.** Outra pessoa consegue identificar a revisão testada e comparar o observado com o previsto em cada caso.

## 2. Estudar a recuperação de estado

- [ ] Descrever o comportamento desejado se a energia faltar antes, durante ou depois do movimento.
- [ ] Definir como guardar o agendamento e o último evento sem repetir um comando na reinicialização.
- [ ] Avaliar como detectar perda da referência de tempo ou divergência entre alvo e posição física.

**Critério de conclusão.** Cada cenário tem um estado esperado, uma condição de interrupção e um teste correspondente antes de mudar o firmware.

## 3. Facilitar a reprodução do mecanismo

- [ ] Registrar dimensões, tolerâncias observadas e a referência de alinhamento do disco.
- [ ] Conferir autoria e permissões antes de publicar arquivos de fabricação.
- [ ] Vincular cada demonstração à revisão do firmware e à montagem usada.

**Critério de conclusão.** As informações mecânicas distinguem o que foi medido do que ainda precisa de confirmação.
