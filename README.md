# KANI · ESP32-S3 N16R8

Robô quadrúpede de oito servos. Interface local em http://192.168.4.1 pela rede KANI-ROBOT.

## v43 · Poses personalizadas, Explorador e gestos

Mantém a pinagem e as partições da v42. Recarregue o painel após a atualização. Teste em piso plano, com o robô apoiado e sob supervisão.

As sequências de poses simples acionadas por toque ou gesto mantêm a última posição. A duração da expressão e do som é independente. Cópias anteriores usam velocidade de 100%. Para mudar a velocidade, salve novamente o movimento no editor e selecione-o outra vez em Interações. O toque na cabeça continua interrompendo o movimento.

O Explorador tenta recuperar leituras isoladas e para se a distância permanecer inconclusiva. Segurar uma lateral aumenta a inclinação. O Laboratório mostra descartes e variações nos eixos do APDS. O suporte ao ID 0x9E continua experimental.

## v42 · Interações, postura e sensores

OTA para a montagem v40 ou v41 com bateria no GPIO1, SDA13 e SCL2. Após reiniciar recarregue o painel. Teste em piso plano, com espaço livre, supervisão e o KANI apoiado.

| Entrada | Um toque | Dois | Três | Segurar |
|---|---|---|---|---|
| Cabeça | Carinho | Feliz | Dançar 4 s | Menu 3 s |
| Esquerda | Olhar | Patinha | Brincalhão | Inclinar 2 s |
| Direita | Olhar | Patinha | Irritado 5 s | Inclinar 2 s |

Com o KANI parado, faça os toques com intervalos menores que 400 ms. As duas laterais juntas mostram corações. Segure ambas por 3 s para dormir ou acordar. Esquerda, direita e esquerda balança o corpo. Durante um movimento, a cabeça para no primeiro toque. No menu, as laterais navegam e a cabeça confirma. Atalhos de movimento exigem sinais ativos, postura e bateria adequadas.

Em Configuração → Interações, selecione uma das 17 entradas, uma expressão, um movimento e um som. As cópias ficam no LittleFS. As poses personalizadas executam uma vez, até 12 s, sem cenas ou deslocamento automático de fábrica. Salve Automática, Nenhum e Silêncio para desativar a entrada. O retorno ao apoio pode levar tempo adicional.

Tchau e patinha usam o apoio configurado. A dança retorna ao apoio após 4 segundos. A reação visual frontal exige duas medições válidas de até 15 mm. Os limites da exploração continuam independentes. No Laboratório, o APDS tem limiar inicial 15, ajustável de 3 a 100, com pico de proximidade e contagem de amostras direcionais. ID 0x9E experimental.

## v41 · Gestos e Laboratório de Sensores

**Antes de instalar via OTA, confirme a pinagem da v40.** O divisor da bateria vai ao GPIO1 (ADC1), SDA ao GPIO13 e SCL ao GPIO2. Se ainda usa o circuito da v39 ou anterior, desligue tudo e ajuste a montagem antes de gravar por USB com os periféricos desconectados. Nunca aplique a tensão do pacote diretamente ao GPIO. A tabela de partições permanece a mesma.

A v41 incorpora as mudanças da v40 USB, inclusive a leitura de bateria para OTA e o menu local com TTP223 nos GPIOs 41, 42 e 47. O APDS em 0x39 é opcional. O firmware verifica duas leituras do ID e confere os registradores estáticos. O suporte a 0x9E é experimental.

Com o robô parado, abra Laboratório de Sensores. Cubra e descubra o sensor para conferir luz e RGB. Aproxime a mão e depois deslize para ver proximidade, canais direcionais e último gesto. O emissor infravermelho requer alimentação conforme o módulo. Ajuste a troca e inversão dos eixos em Configuração → Sensores, altura do corpo e aprendizado → Toques e gestos. Os gestos alteram o olhar ou navegam no menu. A confirmação de movimento continua por toque.

## v39 · Explorador e energia 2S

Com o robô apoiado e parado, use **parar sinal** e consulte o canal estável em **Configuração → Atualização OTA · GitHub**. Após a instalação e validação, recarregue a página. A tabela de partições permanece igual à v38.

### Movimentos → Explorador

Inicie manualmente em piso plano, com espaço para girar, longe de escadas e bordas. Mantenha a página visível e supervisione. Use **parar movimentos** para encerrar. Cada sessão dura até 60 s. O modo exige MPU calibrado e distância frontal válida. O feixe frontal não verifica o piso nem cobre as laterais.

O KANI avança com comando de 60% e observa ao chegar a 30 cm. Compara três leituras de cada lado após girar cerca de 32° em relação ao rumo inicial. Se os dois lados parecerem fechados, tenta um giro maior e verifica a saída. Não dá ré. Distância quase constante por 5,5 s sugere possível bloqueio, mas não mede deslocamento. Perda de leitura, inclinação excessiva ou falta de comunicação encerram a exploração. O joystick manual continua independente da distância.

### Configuração → Sensores, altura do corpo e aprendizado → Bateria 2S

Com a leitura do divisor ativada, ajuste **Bateria baixa** e use **Salvar limite**. O padrão é 6,80 V para o conjunto, ajustável de 6,40 a 7,60 V. A barra acompanha a tensão no rodapé. Com os olhos dormindo, a tela atualiza menos vezes.

Três médias consecutivas no limite ou abaixo dele acionam olhos cansados, aviso sonoro se habilitado e bloqueio de movimentos. Se o MPU e a postura permitirem, com os oito sinais ativos, o KANI tenta agachar por até 2,5 s antes de interrompê-los. O firmware não desliga a alimentação dos servos. Três médias pelo menos 0,30 V acima do limite liberam novos comandos, sem reiniciar o movimento anterior. Leituras ausentes ou fora de 5,00 a 8,65 V não acionam o agachamento. O alerta não acompanha as células individualmente.

## v38 · Versão no display e diagnóstico OTA

Em **Configuração → Display e olhos**, use **Exibir versão no topo**. A versão aparece por padrão. A escolha fica na NVS, separada da distância e da tensão.

Na v37, use **parar sinal** com o robô apoiado, consulte o canal estável em **Configuração → Atualização OTA · GitHub**, instale e recarregue a página depois da reinicialização. Os diagnósticos novos passam a valer nas gravações feitas pela v38. O log diferencia cancelamento, alimentação, erro de escrita e validação. O binário passa por blocos de 4 KiB em RAM interna antes de ser gravado.

## Histórico da atualização da v36 para a v37

Com a rede externa salva e alimentação estável, apoie o KANI, use **parar sinal** e abra **Configuração → Atualização OTA · GitHub**. Selecione o canal estável. Verifique a atualização e confirme a v37. Na v36, acompanhe o download pela página. Após reiniciar, aguarde a validação no display, reconecte e recarregue a página. A leitura do divisor 2S deve estar ativa, entre 7,4 e 8,55 V. Se o teste falhar, consulte o log.

### Novidades da v37

- O ST7789 mostra o andamento das próximas atualizações. A primeira confirmação da v37 já aparece ao iniciar pela OTA e toca a melodia feliz se os sons estiverem ativos.
- Após iniciar, segure BOOT por dois segundos para ver a senha do KANI-ROBOT por dez segundos ou envie ? pelo Monitor Serial. Mantenha a senha em sigilo.
- A aproximação abaixo de 15 cm em duas leituras desperta os olhos, sem mover as patas. O repouso volta após um minuto sem atividade. Afaste a mão além de 20 cm por pelo menos 1,5 s para rearmar.
- **Instalar automaticamente** é opcional e exclusivo do canal estável. O KANI inicia com os sinais desligados nesse modo. Consulta quando livre a partir de 20 s após ligar e depois a cada seis horas. Uma consulta manual exige confirmação da instalação. Se a alimentação ou a internet falhar, verifique o log antes de tentar novamente. Após uma tentativa automática de gravação, a mesma versão só pode ser repetida manualmente.

## Primeira instalação da v42 por USB

1. Exporte movimentos, sons e cenas. Faça uma cópia da partição em Configuração → Armazenamento. Anote os limites e sentidos dos servos. O arquivo bruto serve para recuperação técnica.
2. Verifique a tabela de partições na mesma tela. Este projeto preserva o layout anterior com NVS em 0x9000 (20 KiB) e spiffs em 0x290000 (1408 KiB). Se os números forem diferentes, pare e planeje a migração antes de gravar. Não inicialize o LittleFS para tentar recuperar dados.
3. Baixe o ZIP do código, extraia e abra firmware/KANI_Calibrador_S3_v42/KANI_Calibrador_S3_v42.ino no Arduino IDE. Mantenha partitions.csv na mesma pasta. É um único sketch com tabela de partições própria.
4. Use esp32 da Espressif 3.3.0, ESP32S3 Dev Module, Flash Size 16MB, PSRAM OPI PSRAM, Partition Scheme 8M with spiffs (3MB APP/1.5MB SPIFFS) e Erase All Flash Before Sketch Upload Disabled. O arquivo local partitions.csv substitui a tabela do menu. Instale Adafruit NeoPixel 1.16.0, Adafruit_VL53L0X 1.2.5 e Adafruit BusIO 1.17.4.
5. Apoie o robô com a alimentação dos servos desligada. Grave por USB. Abra o Monitor Serial em 115200 e pressione RST. Guarde a senha exibida em “KANI-ROBOT senha local”. É gerada no ESP e gravada em NVS. Se necessário, esqueça a rede antiga.
6. Reconecte ao KANI-ROBOT, abra a interface e confira app0 e app1 com 2560 KiB cada. Verifique as configurações antes de alimentar os servos.

## Atualizações

Em Configuração → Atualização OTA · GitHub, apoie o robô e use **parar sinal**. Cadastre uma rede de 2,4 GHz com internet, salve e use **Verificar atualização**. O AP pode mudar de canal ao ingressar na rede. Se perder a conexão, reconecte e reabra a seção. Use somente aparelhos confiáveis na rede do robô. A interface local é HTTP e a senha externa fica em NVS sem criptografia. Nunca envie senhas ou tokens ao repositório.

O canal estável é o padrão. Beta exige publicação própria. A consulta periódica opcional ocorre após 6 horas com o aparelho ligado e os sinais parados. A instalação exige confirmação, versão maior, leitura de bateria 2S entre 7,4 e 8,55 V e robô parado. Mantenha alimentação estável. A leitura do pack não detecta quedas rápidas no regulador. Use um ponto de acesso externo diferente da rede 192.168.4.x.

A v37 consulta a API pública do GitHub por HTTPS com validação de certificado, confere modelo, tamanho e SHA-256, grava o outro slot e reinicia. O novo firmware testa início do AP, NVS e PSRAM antes de confirmar a imagem. Não há assinatura independente do GitHub. Proteja a conta com autenticação em dois fatores e restrinja quem pode escrever no repositório. A recuperação por USB continua disponível.

## Publicação

Duplique a pasta de firmware mais recente, renomeie a pasta e o .ino com o mesmo sufixo, atualize KANI_VERSION e os rótulos de versão. Preserve a tabela. A branch main publica no canal estável via GitHub Actions. A execução manual também oferece beta. O script build.sh gera o manifesto e o binário de aplicativo. Na branch ota, stable.txt ou beta.txt aponta para o arquivo identificado por SHA-256. Nunca publique imagens merged, NVS, LittleFS ou logs pessoais como atualização.

## Desenhar

Na ausência de medição exata, usa a marcha medida mais próxima em amplitude, altura e velocidade. Sem perfil, usa 4 cm por ciclo. Amarelo indica estimativa. Confira primeiro em um trajeto curto e livre. O sensor frontal não impede colisões nesse modo.
