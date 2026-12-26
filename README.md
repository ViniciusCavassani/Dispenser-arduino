<h1 align="center">Dispenser automático de medicamentos</h1>

<p align="center">🟢 <strong>Projeto concluído e apresentado como TCC</strong></p>

Quando o alarme toca, quem usa um organizador de medicamentos ainda precisa encontrar a divisória certa e retirar os comprimidos. No nosso TCC de Eletrônica na ETEC Pirituba, desenvolvemos um dispenser automático para facilitar essa parte da rotina de pessoas idosas.

O aparelho reúne um lembrete sonoro e um organizador giratório. Os comprimidos ficam separados com antecedência em compartimentos individuais. No horário programado, o dispenser emite o aviso e libera o conteúdo de um compartimento em um recipiente na frente do aparelho. Assim, a pessoa encontra ali o que foi separado para aquele horário, sem precisar abrir o organizador ou escolher entre várias divisórias.

<p align="center"><code>ESP32</code> &nbsp; <code>C++</code> &nbsp; <code>DS1307</code> &nbsp; <code>I²C</code> &nbsp; <code>SG90</code> &nbsp; <code>Impressão 3D</code></p>

<p align="center"><a href="README.en.md">English</a> &nbsp;·&nbsp; <a href="videos/demonstracao-dispenser.mp4">Vídeo</a> &nbsp;·&nbsp; <a href="DispenserArduino/DispenserArduino.ino">Firmware</a> &nbsp;·&nbsp; <a href="docs/montagem.md">Montagem</a> &nbsp;·&nbsp; <a href="docs/testes.md">Testes</a></p>

## Como funciona na prática

Vamos acompanhar um ciclo do dispenser com o alarme diário programado para as **14h30**.

1. **Organização do disco.** Na parte superior do aparelho fica um disco impresso em 3D. Cada divisória reúne os itens de uma liberação. A base sustenta o conteúdo das divisórias e tem uma abertura logo acima do recipiente.
2. **Programação do horário.** Antes das 14h30, a pessoa digita `1430` no teclado e confirma com `#`. O visor LCD mostra o horário salvo. A programação é feita no próprio aparelho, sem depender de um celular.
3. **Aviso e liberação.** Às 14h30, o ESP32 aciona o aviso sonoro por cerca de 30 segundos e comanda o motor. O disco gira uma posição até que a próxima divisória fique sobre a abertura. O conteúdo cai por gravidade no recipiente.
4. **Próximo dia.** O horário permanece salvo. No dia seguinte, às 14h30, o aparelho repete o aviso e avança para a próxima divisória. Depois de seis avanços, o disco chega ao fim do curso. O alarme continua tocando no horário programado e o retorno do disco à posição inicial é manual.

## Demonstração

O vídeo mostra a programação pelo teclado e, em seguida, a saída do dispenser. **Por volta dos 19 segundos**, dá para ver o conteúdo da divisória cair no recipiente.

[Assistir no LinkedIn](https://www.linkedin.com/feed/update/urn:li:activity:7533497085820751872/) · [Abrir o vídeo no GitHub](videos/demonstracao-dispenser.mp4)

<details>
<summary>Ver fotos do protótipo, modelo 3D e demonstração</summary>

[![Disco compartimentado do protótipo visto de cima](images/dispenser-atual.jpg)](videos/demonstracao-dispenser.mp4)

[Modelo no Blender](images/modelo-3d-blender.jpg) · [Circuito em protoboard](images/prototipo-eletronico.jpg) · [Disco impresso](images/disco-organizador-3d.jpg)

</details>

## Como o circuito controla o disco

O relógio DS1307 mantém a hora local e o ESP32 a compara com o horário cadastrado. Com o relógio ajustado, o dispenser funciona sem internet. A conexão Wi-Fi permite sincronizar a hora quando há uma rede configurada.

Para levar a divisória seguinte até a abertura, o disco precisa girar **30°**. Por isso, o programa em C++ comanda o servomotor SG90 em seis passos de 30°, de 180° até 0°. A figura mostra o primeiro avanço do exemplo das 14h30.

![Exemplo às 14h30. O ESP32 comanda o SG90 no GPIO 25 de 180° a 150°.](assets/servo.svg)

Antes de mover o disco, o ESP32 salva o dia do disparo e a posição de destino. Esse registro evita que o mesmo alarme faça o disco avançar duas vezes se o aparelho reiniciar naquele minuto. Se faltar energia durante o movimento, o visor pede uma conferência manual do disco quando o aparelho voltar a ligar.

## Resultados e aprendizados

Apresentamos o dispenser em funcionamento na ETEC Pirituba. O protótipo passou nos [14 casos do roteiro de bancada](docs/testes.md#matriz-de-casos), que incluem a programação pelo teclado, o avanço do disco e o comportamento após um reinício.

Uma das partes mais importantes do projeto foi ajustar o movimento do motor à geometria da peça impressa. Aprendi a relacionar o ângulo definido no código com a posição de cada divisória e a conferir no protótipo se a abertura ficava livre para a passagem dos itens.

> **Uso educacional.** Demonstre o mecanismo vazio ou com itens cenográficos. O protótipo não confirma a liberação, a dose nem a ingestão de medicamentos. Não o use para conduzir um tratamento.

## Documentação técnica

[Componentes e pinagem](docs/montagem.md) · [Operação e diagnóstico](docs/operacao.md) · [Testes e simulação](docs/testes.md)
