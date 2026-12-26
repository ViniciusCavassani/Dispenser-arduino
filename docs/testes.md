# Roteiro de verificação em bancada

[Início](../README.md) · [Montagem](montagem.md) · [Acompanhamento dos ensaios](https://github.com/ViniciusCavassani/Dispenser-arduino/issues/3)

**14 de 14 casos aprovados pelo autor** · T01 a T14 do [firmware com servo](../DispenserArduino/DispenserArduino.ino).

O autor confirmou o funcionamento do protótipo e compartilhou o [vídeo do dispenser no LinkedIn](https://www.linkedin.com/feed/update/urn:li:activity:7533497085820751872/). A coluna **Bancada** registra a aprovação informada pelo autor. A coluna **Resposta esperada** descreve o critério de cada caso. Os registros individuais de execução, a identificação da placa e a revisão gravada no ensaio não acompanham esta matriz.

Use o disco vazio, com o movimento livre. Não use medicamentos reais nem dados pessoais. Interrompa o teste em caso de travamento, desalinhamento ou aquecimento anormal.

## Simulação no computador

Na raiz do repositório, com Linux, um shell POSIX e g++ com suporte a C++11, execute `sh tests/verificar.sh`. O [programa de teste](../tests/dispenser.cpp) inclui o próprio sketch e substitui os periféricos por implementações em memória. A [rotina de execução](../tests/verificar.sh) cria os cabeçalhos temporários e remove o executável ao terminar.

A execução passou para cadastro e cancelamento, reinício no mesmo minuto, relógio atrasado ou inválido, avanço interrompido, retorno manual, seis avanços e fim de curso, falha do servo, falhas de gravação e recuperação do índice antigo. Os testes verificam os comandos gerados. A validação elétrica, o tempo real, a posição do disco e o comportamento do hardware durante uma queda de energia exigem ensaio separado.

## Matriz de casos

| ID | Preparação e ação | Resposta esperada | Bancada |
| --- | --- | --- | --- |
| T01 | Com o teclado vazio, pressione `12#`. | O LCD solicita quatro números. Limpe com `*`. | Aprovado |
| T02 | Digite `2460#`. | O LCD rejeita o horário. | Aprovado |
| T03 | Com hora válida e disco em 180°, programe para o próximo minuto. | Um alerta e um alvo de 150°. Verifique o alinhamento separadamente. | Aprovado |
| T04 | No mesmo minuto de T03, após o aviso, observe o tempo restante. | O mesmo agendamento não gera outro disparo nesse minuto. | Aprovado |
| T05 | Sem alarme prévio, cadastre o minuto que já começou. | O LCD indica que o primeiro alerta ficará para amanhã. | Aprovado |
| T06 | Com o servo parado fora de 180°, anote o alvo e reinicie a placa. | Horário e alvo são recuperados sem um comando inicial de movimento. Compare a posição real com a anotação. | Aprovado |
| T07 | Com o índice em 0°, programe um novo disparo futuro. | O aviso sonoro ocorre e o LCD indica fim de curso. Sem novo avanço. | Aprovado |
| T08 | Em 0°, após o aviso e sem digitação pendente, pressione `D` uma vez. | O alvo passa a 30°. Aguarde a parada antes de repetir. | Aprovado |
| T09 | Inicie sem rede, com DS1307 funcionando e previamente ajustado. | O Monitor Serial indica uso da hora guardada. Compare o LCD com a referência. | Aprovado |
| T10 | Digite novamente o horário ainda cadastrado. | O LCD informa que o horário já foi salvo. | Aprovado |
| T11 | Reinicie após o fim da sequência do servo, ainda no minuto do evento. | Nenhum segundo avanço para o mesmo evento. | Aprovado |
| T12 | Com o conjunto parado, limpe a digitação com `*`, cancele com `C` e reinicie. | O horário continua cancelado e o alvo permanece salvo. | Aprovado |
| T13 | Se a partida indicar movimento interrompido, confira o disco vazio e livre. Pressione `D`. | Antes de `D`, o avanço fica bloqueado. Depois, o único alvo de recuperação é 180°. Confira o alinhamento. | Aprovado |
| T14 | Inicie com RTC presente, sem hora válida e sem rede. | `SEM HORA VALIDA` e nenhum avanço automático até obter uma leitura válida. | Aprovado |

## Como registrar um resultado

Copie esta ficha para o relato de cada execução. Use **conforme**, **divergente** ou **inconclusivo**, sempre acompanhado da observação.

- Data, ID do caso e commit testado
- Placa, IDE, core ESP32 e versões das bibliotecas
- Condições iniciais, posição física e alvo indicado
- Sequência de teclas, mensagens do LCD e trecho relevante do Monitor Serial
- Movimento observado, posição final e número de repetições
- Resultado e evidência sem informações pessoais

Um alvo correto no Monitor Serial pode coexistir com um disco desalinhado. Registre as duas observações. Estes ensaios não avaliam dosagem nem uso clínico.
