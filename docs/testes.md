# Roteiro de verificação em bancada

[Início](../README.md) · [Montagem](montagem.md) · [Acompanhamento dos ensaios](https://github.com/ViniciusCavassani/Dispenser-arduino/issues/3)

**Estado inicial.** Os resultados abaixo são previsões obtidas pela leitura do [firmware com servo](../DispenserArduino/DispenserArduino.ino). A demonstração em vídeo não documenta a execução completa desta matriz.

Use o disco vazio, com o movimento livre. Não use medicamentos reais nem dados pessoais. Interrompa o teste em caso de travamento, desalinhamento ou aquecimento anormal.

## Matriz de casos

| ID | Preparação e ação | Resposta esperada | Bancada |
| --- | --- | --- | --- |
| T01 | Com o teclado vazio, pressione `12#`. | O LCD solicita quatro números. Limpe com `*`. | Pendente |
| T02 | Digite `2460#`. | O LCD rejeita o horário. | Pendente |
| T03 | Com hora válida e disco em 180°, programe para o próximo minuto. | Um alerta e um alvo de 150°. Verifique o alinhamento separadamente. | Pendente |
| T04 | No mesmo minuto de T03, após o aviso, observe o tempo restante. | O mesmo agendamento não gera outro disparo nesse minuto. | Pendente |
| T05 | Sem alarme prévio, cadastre o minuto que já começou. | O LCD indica que o primeiro alerta ficará para amanhã. | Pendente |
| T06 | Com o servo parado fora de 180°, anote o alvo e reinicie a placa. | O alvo é recuperado. O horário precisa de novo cadastro. Compare a posição real com a anotação. | Pendente |
| T07 | Com o índice em 0°, programe um novo disparo futuro. | O aviso sonoro ocorre e o LCD indica fim de curso. Sem novo avanço. | Pendente |
| T08 | Em 0°, após o aviso e sem digitação pendente, pressione `D` uma vez. | O alvo passa a 30°. Aguarde a parada antes de repetir. | Pendente |
| T09 | Inicie sem rede, com DS1307 funcionando e previamente ajustado. | O Monitor Serial indica uso da hora guardada. Compare o LCD com a referência. | Pendente |
| T10 | Digite novamente o horário ainda cadastrado. | O LCD informa que o horário já foi salvo. | Pendente |

## Como registrar um resultado

Copie esta ficha para o relato de cada execução. Use **conforme**, **divergente** ou **inconclusivo**, sempre acompanhado da observação.

- Data, ID do caso e commit testado
- Placa, IDE, core ESP32 e versões das bibliotecas
- Condições iniciais, posição física e alvo indicado
- Sequência de teclas, mensagens do LCD e trecho relevante do Monitor Serial
- Movimento observado, posição final e número de repetições
- Resultado e evidência sem informações pessoais

Um alvo correto no Monitor Serial pode coexistir com um disco desalinhado. Registre as duas observações. Estes ensaios não avaliam dosagem nem uso clínico.
