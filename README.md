<h1 align="center">Dispenser de medicamentos com ESP32</h1>

<p align="center">Um horário digitado no teclado aciona o aviso sonoro e o avanço de um disco impresso em 3D.</p>

<p align="center"><a href="README.en.md">English</a> &nbsp;·&nbsp; <a href="videos/demonstracao-dispenser.mp4">Ver vídeo</a> &nbsp;·&nbsp; <a href="DispenserArduino/DispenserArduino.ino">Firmware</a> &nbsp;·&nbsp; <a href="docs/montagem.md">Montagem</a> &nbsp;·&nbsp; <a href="docs/testes.md">Testes</a> &nbsp;·&nbsp; <a href="ROADMAP.md">Roadmap</a></p>

<p align="center"><code>ESP32</code> &nbsp; <code>DS1307</code> &nbsp; <code>SG90</code> &nbsp; <code>I²C</code> &nbsp; <code>NVS</code></p>

> **Uso educacional.** Demonstre o mecanismo vazio ou com itens cenográficos. O protótipo não confirma a liberação, a dose nem a ingestão de medicamentos. Não o use para conduzir um tratamento.

## Do horário ao movimento

No meu TCC, a sequência começa no teclado. Se o disco estiver em 180°, digite `1430#` às 14h29. Um minuto depois, o ESP32 lê a hora no DS1307, reserva o avanço na memória e comanda o servo de 180° para 150°. O disco tem seis avanços de 30° até o fim do curso.

![Exemplo às 14h30. O ESP32 comanda o SG90 no GPIO 25 de 180° a 150°.](assets/servo.svg)

**E se faltar energia durante o movimento?** O sistema recupera o horário e bloqueia o avanço automático se encontrar uma operação pendente. O alvo salvo não garante a posição física do disco.

## Testar sem o protótipo

Na raiz do repositório, com Linux e g++ instalado, execute o [teste do sketch](tests/dispenser.cpp).

```sh
sh tests/verificar.sh
```

A simulação cobre reinício, cancelamento, movimento interrompido, fim de curso e falhas de memória, RTC e servo. O autor aprovou os **14 casos** da [matriz de bancada](docs/testes.md#matriz-de-casos), de T01 a T14.

## Qual versão abrir?

| Versão | O que ela faz |
| --- | --- |
| [DispenserArduino.ino](DispenserArduino/DispenserArduino.ino) | Versão descrita neste guia. Controla o servo e o buzzer, aceita sincronização NTP opcional e guarda um alarme diário na memória do ESP32. |
| [dispenser.ino](dispenser/dispenser.ino) | Versão anterior com LED. Limpa o horário após o alerta. |

Abra apenas um sketch por vez. Confira [os componentes, a pinagem, as bibliotecas e a preparação](docs/montagem.md) antes de ligar o protótipo.

## Demonstração

Meu grupo desenvolveu este protótipo no curso técnico de Eletrônica da ETEC. Apresentei o dispenser em funcionamento no TCC.

[Assistir no LinkedIn](https://www.linkedin.com/feed/update/urn:li:activity:7533497085820751872/) · [Abrir o vídeo no GitHub](videos/demonstracao-dispenser.mp4)

1. Com o disco vazio, confira o alinhamento e a hora no LCD. Abra o Monitor Serial em `115200` baud.
2. Se o visor indicar `14:29`, digite `1430#`. Use `*` para limpar os dígitos em edição. Sem dígitos na tela, `C` cancela o alarme salvo, inclusive após reiniciar.
3. Às 14h30, observe separadamente o LCD, o aviso sonoro de cerca de 30 segundos e o movimento do disco. O teclado fica inativo durante o alerta e durante o movimento.
4. Depois do alerta, confirme que o disco está vazio. Sem dígitos em edição, pressione `D` para voltar uma posição. Aguarde o movimento terminar antes de repetir.

**Se aparecer `CONFIRA O DISCO`**, o movimento anterior pode ter sido interrompido. O avanço automático fica bloqueado. Inspecione o mecanismo e só pressione `D` com o disco vazio, livre para retornar a 180°. Nesse caso, a tecla pede o retorno completo. Confira o alinhamento antes de continuar a demonstração.

<details>
<summary>Ver fotos do protótipo, modelo 3D e demonstração</summary>

[![Disco compartimentado do protótipo visto de cima](images/dispenser-atual.jpg)](videos/demonstracao-dispenser.mp4)

[Modelo no Blender](images/modelo-3d-blender.jpg) · [Circuito em protoboard](images/prototipo-eletronico.jpg) · [Disco impresso](images/disco-organizador-3d.jpg)

</details>

## Como os módulos se comunicam

```mermaid
flowchart TD
    K["Teclado 4×4"] -->|HHMM| E["ESP32"]
    N["NTP opcional"] -->|Wi-Fi| E
    E <-->|I²C| R["RTC DS1307"]
    E <-->|Agenda, dia e alvo| P["Preferences"]
    E -->|I²C| L["LCD 16×2"]
    E -->|GPIO 26| B["Buzzer"]
    E -->|GPIO 25| S["Servo SG90"]
    S --> D["Disco impresso em 3D"]
```

### O que acontece ao reiniciar?

| Estado | Onde fica | Após reiniciar |
| --- | --- | --- |
| Data e hora | RTC DS1307 | O programa tenta sincronizar por NTP se a rede estiver configurada. Na falta de sincronização, verifica o relógio local. |
| Horário e último dia reservado | `Preferences` | Recupera o alarme. O mesmo agendamento não dispara de novo no dia já reservado. |
| Agenda, dia e alvo do servo | `Preferences` | O firmware lê o índice e volta a comandar o ângulo correspondente. |
| Posição física do disco | Mecanismo | Confira o alinhamento visualmente. O sistema não mede a posição real. |

O firmware reserva o dia e o alvo antes de acionar o servo. Só libera a próxima operação após concluir a sequência de comandos. O disparo exige uma leitura válida durante o minuto agendado. Não há compensação de minutos perdidos.

Ao atualizar uma placa com a versão anterior, o firmware lê o índice válido guardado em `posicao30`. Cadastre o horário uma vez após a atualização porque a versão anterior só gravava o índice. A nova versão salva o conjunto em `estadoV1` na memória não volátil (NVS).

## Comportamento esperado

| Situação | Resposta |
| --- | --- |
| Hora futura | Aguarda o minuto escolhido. |
| Novo horário igual ao minuto atual ou anterior a ele | Programa o primeiro alerta para o dia seguinte. |
| Mesmo horário já cadastrado | Exibe `Horario ja salvo` e mantém o cadastro anterior. |
| Menos de quatro dígitos ou horário fora da faixa | Solicita quatro dígitos ou rejeita o valor. |
| Fim do curso em 0° | Emite o aviso, mostra `FIM DO CURSO` e não envia outro avanço. |
| RTC ausente na partida | Exibe `ERRO NO RTC` e interrompe a inicialização. |

<details>
<summary>Diagnóstico pelo LCD e Monitor Serial</summary>

Abra o Monitor Serial em `115200` baud para acompanhar a inicialização.

| Mensagem ou sintoma | O que conferir |
|---|---|
| `ERRO NO RTC` | Confira a alimentação do módulo e as ligações SDA e SCL. |
| `SEM HORA VALIDA` | Confira se o DS1307 está em funcionamento e tem uma data válida. Se necessário, configure a rede Wi-Fi localmente para sincronizar o RTC por NTP na inicialização. |
| LCD sem texto | Confira o endereço I²C, as ligações e o ajuste de contraste do módulo. |
| Servo gira, mas o compartimento fica fora da abertura | Confira o encaixe do braço do servo e o alinhamento do disco antes de repetir a demonstração. |
| `FIM DO CURSO` | Rearme o disco vazio com `D` antes de esperar outro avanço. |
| `CONFIRA O DISCO` ou `ERRO NO SERVO` | Confira o conjunto com o disco vazio e corrija a falha antes de pedir o retorno completo com `D`. |
| `ERRO NA MEMORIA` ou `ERRO AO SALVAR` | O movimento fica bloqueado. Confira os registros da placa e preserve os dados antes de intervir na memória. |

</details>

## Evidências e colaboração

O [firmware compilou para ESP32 Dev Module](docs/montagem.md#compilação-de-referência). Os [testes com periféricos simulados](docs/testes.md#simulação-no-computador) passaram. A foto e o vídeo registram a demonstração do TCC. Para documentar uma nova execução, use a [ficha de bancada](docs/testes.md#como-registrar-um-resultado).

- [Como contribuir](CONTRIBUTING.md) · [Relatos sensíveis](SECURITY.md)
- [Próximas etapas](ROADMAP.md) · [Histórico das variantes](CHANGELOG.md)

A [licença MIT](FIRMWARE-LICENSE.md) cobre apenas o código original dos dois sketches listados. Documentos, mídia e projetos mecânicos ficam fora desse escopo.

---

<p align="center"><a href="https://github.com/ViniciusCavassani">Vinicius Cavassani</a> &nbsp;·&nbsp; <a href="https://github.com/ViniciusCavassani/carrinho-esp32-controle-remoto">Carrinho com ESP32</a> &nbsp;·&nbsp; <a href="https://github.com/ViniciusCavassani/Dispenser-arduino/issues/new/choose">Abrir issue</a></p>
