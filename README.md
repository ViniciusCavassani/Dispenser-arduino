# Dispenser automático de medicamentos

[English](README.en.md) · [Vídeo](videos/demonstracao-dispenser.mp4) · [Firmware](DispenserArduino/DispenserArduino.ino) · [Montagem](docs/montagem.md) · [Testes](docs/testes.md)

No TCC de Eletrônica da ETEC Pirituba, minha equipe e eu criamos um protótipo para ajudar pessoas idosas a encontrar os comprimidos separados para o dia. Quando o alarme toca, um disco impresso em 3D gira e libera o conteúdo de uma divisória em um recipiente na frente do aparelho.

## Do alarme ao movimento

O teclado permite programar um alarme diário. O ESP32 compara o horário salvo com a hora do relógio DS1307. Quando os horários coincidem, o aviso sonoro toca por cerca de 30 segundos e o servomotor SG90 gira o disco **30°**, o ângulo entre duas divisórias.

![Às 14h30, o ESP32 comanda o primeiro avanço do servo, de 180° para 150°.](assets/servo.svg)

_No [vídeo da apresentação](https://www.linkedin.com/feed/update/urn:li:activity:7533497085820751872/), é possível ver o conteúdo cair no recipiente por volta dos 19 segundos._

> **Protótipo educacional.** Faça demonstrações com o disco vazio ou com itens cenográficos. O aparelho não confirma a liberação, a dose nem a ingestão. Não use o protótipo para conduzir um tratamento.

## Documentação técnica

Apresentamos o protótipo em funcionamento na ETEC. Os [14 casos de bancada](docs/testes.md#matriz-de-casos) foram aprovados, incluindo os testes de programação, avanço do disco e reinício.

<details>
<summary>Fotos do protótipo e modelo 3D</summary>

<a href="videos/demonstracao-dispenser.mp4"><img width="380" src="images/dispenser-atual.jpg" alt="Vista superior do disco impresso em 3D com o servomotor no centro"></a>

[Modelo no Blender](images/modelo-3d-blender.jpg) · [Disco impresso em 3D](images/disco-organizador-3d.jpg) · [Circuito em protoboard](images/prototipo-eletronico.jpg)

</details>

<details>
<summary>Programação e curso do disco</summary>

Com o relógio ajustado, o protótipo funciona sem internet. A sincronização por Wi-Fi é opcional.

1. Com o disco vazio e antes das 14h30, digite `1430` no teclado e confirme com `#`. O LCD exibe o horário salvo.
2. Às 14h30, o servo passa de 180° para 150°. A próxima divisória se alinha com a abertura da base.
3. O alarme se repete diariamente. Após seis avanços, o servo chega a 0°. O aviso continua tocando no horário programado, mas o disco precisa de [retorno manual](docs/operacao.md#programação-e-retorno-manual) para voltar a avançar.

</details>

<details>
<summary>Reinício e testes do firmware</summary>

Antes de acionar o motor, o ESP32 salva o dia do disparo e a posição de destino. Se a placa reiniciar no mesmo minuto, o alarme não gera um segundo avanço.

Se faltar energia durante o movimento, o LCD exibe `CONFIRA O DISCO` e o firmware bloqueia o avanço automático. O protótipo não tem sensor de posição. Consulte o [procedimento de recuperação](docs/operacao.md#recuperação-após-reinício).

A [simulação em C++](docs/testes.md#simulação-no-computador) verifica os comandos do firmware. A posição física do disco e o alinhamento com a abertura são verificados em bancada.

</details>

[Componentes e pinagem](docs/montagem.md#ligações-do-firmware) · [Operação e diagnóstico](docs/operacao.md) · [Simulação](tests/dispenser.cpp)
