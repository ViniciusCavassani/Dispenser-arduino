# Dispenser de medicamentos com ESP32

[English](README.en.md) · [Demonstração em vídeo](videos/demonstracao-dispenser.mp4) · [Montagem](docs/montagem.md) · [Testes](docs/testes.md) · [Próximas etapas](ROADMAP.md)

Neste TCC, o ESP32 compara um horário digitado no teclado com a hora de um DS1307. No minuto programado, o protótipo emite um aviso sonoro e comanda o avanço de um disco impresso em 3D, se ainda houver curso disponível.

> **Uso educacional.** Demonstre o mecanismo vazio ou com itens cenográficos. O protótipo não confirma a liberação, a dose nem a ingestão de medicamentos. Não o use para conduzir um tratamento.

[![Disco compartimentado do protótipo visto de cima](images/dispenser-atual.jpg)](videos/demonstracao-dispenser.mp4)

[Modelo no Blender](images/modelo-3d-blender.jpg) · [Circuito em protoboard](images/prototipo-eletronico.jpg) · [Disco impresso](images/disco-organizador-3d.jpg)

## Qual versão abrir?

| Versão | O que ela faz |
| --- | --- |
| [DispenserArduino.ino](DispenserArduino/DispenserArduino.ino) | Versão descrita neste guia. Controla o servo e o buzzer, aceita sincronização NTP opcional e mantém um alarme diário enquanto o ESP32 permanece ligado. |
| [dispenser.ino](dispenser/dispenser.ino) | Versão anterior com LED. Limpa o horário após o alerta. |

Abra apenas um sketch por vez. Confira [os componentes, a pinagem, as bibliotecas e a preparação](docs/montagem.md) antes de ligar o protótipo.

## Demonstração

1. Com o disco vazio, confira o alinhamento e a hora no LCD. Abra o Monitor Serial em `115200` baud.
2. Se o visor indicar `14:29`, digite `1430#`. A tecla `*` limpa os dígitos em edição.
3. Às 14h30, observe separadamente o LCD, o aviso sonoro de cerca de 30 segundos e o movimento do disco. O teclado fica inativo durante o alerta.
4. Depois do alerta, confirme que o disco está vazio. Sem dígitos em edição, pressione `D` para voltar uma posição. Aguarde o movimento terminar antes de repetir.

## Como os módulos se comunicam

```mermaid
flowchart TD
    K["Teclado 4×4"] -->|HHMM| E["ESP32"]
    N["NTP opcional"] -->|Wi-Fi| E
    E <-->|I²C| R["RTC DS1307"]
    E <-->|Índice alvo| P["Preferences"]
    E -->|I²C| L["LCD 16×2"]
    E -->|GPIO 26| B["Buzzer"]
    E -->|GPIO 25| S["Servo SG90"]
    S --> D["Disco impresso em 3D"]
```

### O que acontece ao reiniciar?

| Estado | Onde fica | Após reiniciar |
| --- | --- | --- |
| Data e hora | RTC DS1307 | O programa tenta sincronizar por NTP se a rede estiver configurada. Na falta de sincronização, verifica o relógio local. |
| Horário do alarme e último dia alertado | Memória volátil | É preciso cadastrar o horário novamente. |
| Índice alvo do servo | `Preferences` | O firmware lê o índice e volta a comandar o ângulo correspondente. |
| Posição física do disco | Mecanismo | Confira o alinhamento visualmente. O sistema não mede a posição real. |

O servo percorre sete posições, de 180° a 0°, em passos de 30°. São **seis avanços** a partir do início do curso. O firmware grava o novo alvo antes de concluir o movimento. Se houver uma interrupção, o valor gravado sozinho não comprova que o disco chegou ao destino.

## Comportamento esperado

| Situação | Resposta |
| --- | --- |
| Hora futura | Aguarda o minuto escolhido. |
| Novo horário igual ao minuto atual ou anterior a ele | Programa o primeiro alerta para o dia seguinte. |
| Mesmo horário já cadastrado | Exibe `Horario ja salvo` e mantém o cadastro anterior. |
| Menos de quatro dígitos ou horário fora da faixa | Solicita quatro dígitos ou rejeita o valor. |
| Fim do curso em 0° | Emite o aviso, mostra `FIM DO CURSO` e mantém o servo em 0°. |
| RTC ausente na partida | Exibe `ERRO NO RTC` e interrompe a inicialização. |

## Diagnóstico

Abra o Monitor Serial em `115200` baud para acompanhar a inicialização.

| Mensagem ou sintoma | O que conferir |
|---|---|
| `ERRO NO RTC` | Confira a alimentação do módulo e as ligações SDA e SCL. |
| `SEM HORA VALIDA` | Confira se o DS1307 está em funcionamento e tem uma data válida. Se necessário, configure a rede Wi-Fi localmente para sincronizar o RTC por NTP na inicialização. |
| LCD sem texto | Confira o endereço I²C, as ligações e o ajuste de contraste do módulo. |
| Servo gira, mas o compartimento fica fora da abertura | Confira o encaixe do braço do servo e o alinhamento do disco antes de repetir a demonstração. |
| `FIM DO CURSO` | Rearme o disco vazio com `D` antes de esperar outro avanço. |

## Evidências e colaboração

A foto e o vídeo registram a demonstração do TCC. O [roteiro de testes](docs/testes.md) separa as previsões do código das observações de bancada que ainda precisam ser registradas.

- [Como contribuir](CONTRIBUTING.md) · [Relatos sensíveis](SECURITY.md)
- [Próximas etapas](ROADMAP.md) · [Histórico das variantes](CHANGELOG.md)

Verifique o escopo de qualquer licença na revisão que você pretende reutilizar. Os arquivos de mídia e os projetos mecânicos têm autoria e permissões próprias.
