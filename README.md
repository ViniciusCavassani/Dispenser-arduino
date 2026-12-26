<h1 align="center">Dispenser automático de medicamentos</h1>

<p align="center">🟢 <strong>Projeto concluído e apresentado como TCC</strong></p>

Desenvolvi com meu grupo da ETEC Pirituba um protótipo para ajudar idosos a seguir a rotina de medicação. No horário programado, o ESP32 aciona um aviso sonoro e gira o disco para posicionar o compartimento na abertura.

<p align="center"><code>ESP32</code> &nbsp; <code>C++</code> &nbsp; <code>DS1307</code> &nbsp; <code>I²C</code> &nbsp; <code>SG90</code> &nbsp; <code>Impressão 3D</code></p>

<p align="center"><a href="README.en.md">English</a> &nbsp;·&nbsp; <a href="videos/demonstracao-dispenser.mp4">Vídeo</a> &nbsp;·&nbsp; <a href="DispenserArduino/DispenserArduino.ino">Firmware</a> &nbsp;·&nbsp; <a href="docs/montagem.md">Montagem</a> &nbsp;·&nbsp; <a href="docs/testes.md">Testes</a></p>

## Funcionalidades

- **Programação pelo teclado.** O usuário cadastra um horário diário e acompanha a hora no LCD.
- **Alerta e movimento.** O buzzer toca por cerca de 30 segundos. O servo avança o disco em passos de 30° até o fim do curso.
- **Relógio e memória.** O DS1307 mantém a hora. O ESP32 salva o agendamento e pode sincronizar o relógio pela rede Wi-Fi.
- **Recuperação após reinício.** O firmware evita repetir o mesmo avanço e solicita conferência manual se o movimento foi interrompido.

## Demonstração

[Assistir no LinkedIn](https://www.linkedin.com/feed/update/urn:li:activity:7533497085820751872/) · [Abrir o vídeo no GitHub](videos/demonstracao-dispenser.mp4)

<details>
<summary>Ver fotos do protótipo, modelo 3D e demonstração</summary>

[![Disco compartimentado do protótipo visto de cima](images/dispenser-atual.jpg)](videos/demonstracao-dispenser.mp4)

[Modelo no Blender](images/modelo-3d-blender.jpg) · [Circuito em protoboard](images/prototipo-eletronico.jpg) · [Disco impresso](images/disco-organizador-3d.jpg)

</details>

![Exemplo às 14h30. O ESP32 comanda o SG90 no GPIO 25 de 180° a 150°.](assets/servo.svg)

No exemplo, o alarme das 14h30 aciona o primeiro dos seis avanços do disco, de 180° para 150°.

## Resultados e aprendizados

Apresentei o protótipo em funcionamento na ETEC e aprovei os [14 casos do roteiro de bancada](docs/testes.md#matriz-de-casos). Ao combinar programação em C++, montagem eletrônica e modelagem 3D, aprendi a relacionar cada passo do servo com o alinhamento dos compartimentos do disco.

> **Uso educacional.** Demonstre o mecanismo vazio ou com itens cenográficos. O protótipo não confirma a liberação, a dose nem a ingestão de medicamentos. Não o use para conduzir um tratamento.

## Documentação técnica

[Componentes e pinagem](docs/montagem.md) · [Operação e diagnóstico](docs/operacao.md) · [Testes e simulação](docs/testes.md)

A [licença MIT](FIRMWARE-LICENSE.md) abrange apenas o código original dos dois firmwares listados.
