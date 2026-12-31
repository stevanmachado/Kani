/*
 OTA v43 requer pinagem v40. Bateria ADC1 GPIO1, SDA13, SCL2. Mesmo partitions.csv da v39.
 TTP223 3V3 momentaneo ativo alto: cabeca 41, esquerda 42, direita 47.
 APDS9960 opcional 0x39 SDA13 SCL2 sem INT. SPI do display inalterado.
 KANI - Calibrador de 8 servos / ESP32-S3 N16R8
 Arduino IDE: ESP32S3 Dev Module, Flash 16MB, PSRAM OPI (opcional).
 Arduino-ESP32 3.3.0, PSRAM OPI, partitions.csv ao lado do .ino. KANI v43.
 ST7789 SPI 240x280: SCL=14, SDA=18, RES=21, DC=39, CS=40, VCC/BLK=3V3, GND comum.
 Display opcional, ativo por padrao. Configuracao > Display e olhos.
 Bibliotecas: Adafruit VL53L0X e Adafruit NeoPixel (instalar dependencias).
 MPU6050/MPU6500 e VL53L0X: SDA GPIO13, SCL GPIO2, GND comum, alimentacao 3V3
 em modulos compativeis; pull-ups I2C a 3V3. Servos continuam em GPIO4..11.
 RGB interno WS2812 GPIO48. Buzzer GPIO12. Bateria 2S GPIO1 (somente divisor).
 Bateria: + do pack apos chave -> 10k 1% -> GPIO1 -> 3k3 1% -> GND.
 Capacitor ceramico 100nF GPIO1/GND. 8,4V no pack resulta em 2,084V no ADC.
 Habilitar "Divisor da bateria conectado" somente depois de montar a ligacao.
 Sem alerta de bateria e sem estimativa da tensao de cada celula.
 Sensores devem estar conectados ao ligar; reinicie apos conectar.
 MPU rigidamente no chassi, horizontal e Z para cima. Calibre nivelado.
 VL53L0X na frente: nao detecta bordas de mesa ou degraus abaixo.
 Busca adaptativa por movimentos das patas, sem aprender/reduzir a velocidade.
 Correcao de direcao relativa pelo MPU na marcha aprendida; nao e bussola.
 O MPU nao confirma avanco, arrasto ou contato. Distancia apenas informativa.
 Testar no chao, supervisionado; ajuste supervisionado de postura, sem medir contato ou forca.
 Wi-Fi: KANI-ROBOT / senha: ver Monitor Serial a 115200 / http://192.168.4.1

 SINAIS (edite PINS se a sua placa tiver outra ligacao):
 S1 GPIO4, S2 GPIO5, S3 GPIO6, S4 GPIO7,
 S5 GPIO8, S6 GPIO9, S7 GPIO10, S8 GPIO11.
 Identifique fisicamente cada servo antes de montar as articulacoes.
 Servos: +5V da fonte externa; GND da fonte, servos e ESP em comum.
 Nao alimentar os servos pelo pino 3V3 ou pelo USB do ESP.
 ESP pode ser alimentado pelo USB; nao una dois positivos de fontes.

 V30: diagnóstico, cópia bruta e recuperação manual da partição spiffs.
 V29: Editores no LittleFS, perfis VL53L0X, mapa vermelho e marcha lateral.
 Partição de dados spiffs para LittleFS. Formatação somente após confirmação explícita.
 V27: Desenhar e Aprender com joystick único. Mapa estimado por ciclos e MPU.
 V26:
 - Joystick proporcional ao limite salvo; botoes laterais usam os giros 3/4.
 - Eixos X/Y misturam curva e avanco/re; centro ou falta de comandos interrompe.
 - Fracoes de velocidade acumuladas em RAM, sem mudar o limite na NVS.

 HISTORICO V25:
 - Apenas Joystick, Movimentos e Configuracao. Todos os ajustes em secoes recolhidas.
 - Calibracao automatica, aprendizado e Log dentro de Configuracao.
 - Marcha diagonal unica, incluindo pares diagonais nos deslocamentos laterais.
 - Importa escalas v24 e preserva limites, zeros, sentidos e aprendizado diagonal compativel.

 HISTORICO V24:
 - Marcha diagonal e tres apoios selecionaveis na aba Movimentos.
 - Quadris da diagonal com excursao PWM comum; pares FE/TD e FD/TE.
 - Etapas de levantar, avancar/impulsionar, pousar e acomodar; partida apoiada.
 - Interpolacao sincronizada: todos os eixos chegam juntos em cada etapa.
 - Tchau com preparacao e pouso antes de centralizar; flexao revisada.
 - Balanco do corpo, tchau alternado, ciclo agachar/levantar e respirar.
 - Aprendizado vinculado ao tipo de marcha; velocidade da barra preservada.
 - Novas escalas salvas em um unico registro motion24; limites preservados.
 - Estatistica NVS distingue entradas livres e entradas realmente disponiveis.
 - Scores/candidatos de marcha v23 sao incompatíveis com o novo motor v24.
 - Posturas v23 e configuracoes manuais continuam validas.

 HISTORICO V23:
 - Elevacao individual progressiva; falhas voltam a busca e restauram quatro apoios.
 - Logs de configuracao, picos do MPU, motivo de descarte, NVS e comunicacao.
 - Cinco fases por pata; impulso dos tres apoios durante o avanco da pata suspensa.
 - Pausa/retomada com checkpoints; nao retoma sozinho apos reinicio/reconexao.
 - Candidatos nao substituem a marcha aplicada sem teste e confirmacao de avanco.
 - Mantem limites, sentidos, pinos, SSID, sensores e velocidade do usuario.
 - Perfis e testes usam chaves v23; limites, zeros e sentidos anteriores sao importados.
 - Nenhuma particao ou namespace e apagado automaticamente.

 PROCEDIMENTO:
 1. Ligue primeiro com bracos mecanicos soltos. Todos recebem 1500 us
    (centro NOMINAL, nao uma medida da posicao real) ou seu zero salvo.
 2. Monte os bracos na orientacao neutra. Apoie o robo durante testes.
 3. Selecione um servo. Ajuste em passos de 5 ou 10 microssegundos.
 4. Se necessario, marque a posicao atual como zero. Isso nao move o servo.
 5. Ative 'Explorar limites' APENAS para esse servo. Avance lentamente,
    recue antes de contato/esforco e marque minimo e maximo com folga.
 6. Desative a exploracao e SALVE. Repita nos oito servos.
    Configuracoes sao salvas automaticamente apos 800 ms sem alteracoes.

 Nao foram encontrados fontes de firmware no repositorio KANI consultado.
 Faixa nominal de 0 a 180 graus: 500..2500 us, centro em 1500 us.
 Angulos sao estimativas de comando; o curso fisico depende do servo.
 Zero relativo = centro configurado (inicialmente -90..+90 graus).
 Na primeira carga desta versao, limites antigos sao ampliados,
 preservando os zeros. Salve para manter a migracao.

 Parar sinais cancela movimento e desliga PWM, mas NAO corta a energia.
 O robo pode ceder. Corte a fonte fisicamente se houver travamento.
 Novo comando reativa automaticamente os sinais; Retomar vai ao zero; a posicao real apos desligar sinais e desconhecida.
 Na inicializacao tambem nao e possivel garantir movimento suave ate zero.
 Depois de iniciados, movimentos sao graduais e nao bloqueantes.
 Nenhum teste fisico foi realizado neste hardware.
*/
#include <Arduino.h>
#include <LittleFS.h>
#include <esp_littlefs.h>
#include <esp_partition.h>
#include <WiFi.h>
#define KANI_VERSION 43
#include <esp_heap_caps.h>
#include <atomic>
#include <memory>
#include <esp_http_client.h>
#include <esp_ota_ops.h>
#include <mbedtls/sha256.h>
#include <WebServer.h>
#include <Preferences.h>
#include <esp_arduino_version.h>
#include <esp_timer.h>
#include <Wire.h>
#include <SPI.h>
#include <algorithm>
#include <Adafruit_VL53L0X.h>
#include <Adafruit_NeoPixel.h>
#include <math.h>
#include <esp_system.h>
#include <esp_random.h>
#include <stdarg.h>
#include <nvs.h>
#include <esp_err.h>
#include <esp_idf_version.h>

#if !defined(CONFIG_IDF_TARGET_ESP32S3)
#error "Selecione uma placa ESP32-S3 (ESP32S3 Dev Module)."
#endif
// Log da aplicacao em RAM fixa: sem filesystem, sem escrita de log na flash.
// ROM, panic/backtrace e mensagens internas das bibliotecas nao sao interceptados.
// Tipo e prototipo explicitos antes da primeira funcao: evita que a IDE
// Arduino gere validCalibration antes de conhecer Calibration.
struct Calibration { int32_t low, zero, high; };
bool validCalibration(const Calibration &c);

const int LOG_CAPACITY=128,LOG_TEXT_SIZE=224;
struct LogEntry {uint32_t id,at;char text[LOG_TEXT_SIZE];};
LogEntry logRing[LOG_CAPACITY]={};
uint16_t logHead=0,logCount=0;
uint32_t logSeq=0;
char logBootId[9]={};
int lastResetReason=0;
const char* resetReasonLabel(int reason) {
 switch(reason) {
  case ESP_RST_POWERON:return "POWERON (energia/reset; origem exata nao distinguida)";
  case ESP_RST_EXT:return "RESET EXTERNO";
  case ESP_RST_SW:return "REINICIO POR SOFTWARE";
  case ESP_RST_PANIC:return "PANIC/EXCECAO (backtrace nao capturado no log web)";
  case ESP_RST_INT_WDT:return "WATCHDOG DE INTERRUPCAO";
  case ESP_RST_TASK_WDT:return "WATCHDOG DE TAREFA";
  case ESP_RST_WDT:return "WATCHDOG";
  case ESP_RST_DEEPSLEEP:return "SAIDA DE DEEP SLEEP";
  case ESP_RST_BROWNOUT:return "BROWNOUT (subtensao detectada)";
  case ESP_RST_SDIO:return "RESET SDIO";
  default:return "NAO IDENTIFICADO";
 }
}
void logLine(const char* message) {
 LogEntry &e=logRing[logHead];e.id=++logSeq;e.at=millis();
 snprintf(e.text,sizeof(e.text),"%s",message?message:"");
 size_t n=strlen(e.text);
 while(n&&(e.text[n-1]=='\n'||e.text[n-1]=='\r'))e.text[--n]=0;
 // Um corte no meio de UTF-8 nao deve invalidar a resposta JSON inteira.
 if(n) {
  size_t lead=n-1;while(lead&&((uint8_t(e.text[lead])&0xC0)==0x80))lead--;
  uint8_t ch=uint8_t(e.text[lead]);int expected=ch>=0xF0?4:ch>=0xE0?3:ch>=0xC0?2:1;
  if(n-lead<size_t(expected))e.text[lead]=0;
 }
 if(Serial)Serial.println(e.text);
 logHead=(logHead+1)%LOG_CAPACITY;if(logCount<LOG_CAPACITY)logCount++;
}
void logPrintf(const char* format,...) {
 char message[LOG_TEXT_SIZE];va_list args;va_start(args,format);
 vsnprintf(message,sizeof(message),format,args);va_end(args);logLine(message);
}
void appendJSONText(String &out,const char* text) {
 out+=char(34);
 for(const uint8_t* p=(const uint8_t*)text;*p;p++) {
  if(*p==34||*p==92){out+=char(92);out+=char(*p);}
  else if(*p<32){char hex[5];snprintf(hex,sizeof(hex),"%04x",unsigned(*p));out+=char(92);out+='u';out+=hex;}
  else out+=char(*p);
 }
 out+=char(34);
}
void appendJSONKey(String &out,const char* key){appendJSONText(out,key);out+=':';}
void beginDiagnosticLog() {
 snprintf(logBootId,sizeof(logBootId),"%08lx",(unsigned long)esp_random());
 lastResetReason=int(esp_reset_reason());
 logLine("KANI v43 - Poses locais, explorador e gestos");
 logPrintf("Inicio %s | motivo %d: %s",logBootId,lastResetReason,resetReasonLabel(lastResetReason));
 logPrintf("Heap livre %lu bytes | menor heap %lu bytes",(unsigned long)ESP.getFreeHeap(),(unsigned long)ESP.getMinFreeHeap());
}

const uint8_t PINS[8] = {4,5,6,7,8,9,10,11};
const int HARD_MIN = 500, HARD_MAX = 2500;
const char* SSID = "KANI-ROBOT";

struct Settings { uint32_t magic; Calibration servo[8]; };
Settings cfg;
struct FullSettings { uint32_t version; Settings calibration; int32_t speed, selected, inverted, focus; };
int selectedMask=0, invertedMask=0, focusServo=0;
uint32_t changedAt=0, saveAttempt=0;
const char* NAMES[8]={"Frente Esquerda Rotação","Frente Esquerda Cima/Baixo","Frente Direita Rotação","Frente Direita Cima/Baixo","Trazeira Esquerda Rotação","Trazeira Esquerda Cima/Baixo","Trazeira Direita Rotação","Trazeira Direita Cima/Baixo"};
const uint32_t OLD_MAGIC = 0x4B413101;
const uint32_t MAGIC = 0x4B413102;
int pos[8], target[8];
bool cycling[8] = {};
int speedStep = 5; // 1..100 us por atualizacao de 20 ms, para todos os servos.
bool enabled[8] = {}, dirty = false, storageOK = false;
int explore = -1;
int amplitude=25;
int bodySupport=60;
bool gaitTiltLatched=false;
uint32_t gaitLeanAt=0;
const int GAIT_STAND=21,MOTION_LAST=25;
struct MotionOptions {
 uint32_t magic;
 int32_t pattern,strideScale,liftScale,turnScale,gestureScale;
};
MotionOptions motionOptions={0x4B412401,1,60,45,60,60};
bool validMotionOptions(const MotionOptions &v);
bool diagonalPattern();bool locomotionMode();int gaitCyclePhases();
const char* patternName();uint32_t locomotionKey();uint8_t suspendedPaws();
int servoMotionStep(int i);void pulse(int i,int us);
bool validMotionOptions(const MotionOptions &v) {
 return v.magic==0x4B412401&&v.pattern>=0&&v.pattern<=1&&v.strideScale>=5&&v.strideScale<=100&&v.liftScale>=5&&v.liftScale<=100&&v.turnScale>=5&&v.turnScale<=100&&v.gestureScale>=5&&v.gestureScale<=100;
}
int squatDepth=50,walkTrim=-5; // Agachar: 10..80% do curso calibrado; passo padrao: -30..30%.
uint32_t lastTick = 0, lastContact = 0;
WebServer server(80);
Preferences prefs;

// v9: I2C compartilhado, RGB e busca supervisionada de estabilidade.
// Bibliotecas no Gerenciador: Adafruit VL53L0X e Adafruit NeoPixel.
// MPU6050/MPU6500: driver de registradores local. X do sensor aponta para a frente,
// Y para a esquerda, Z para cima. Use Orientacao se montado girado no plano.
const int SDA_PIN=13,SCL_PIN=2,RGB_PIN=48;
Adafruit_VL53L0X tof;
Adafruit_NeoPixel rgb(1,RGB_PIN,NEO_GRB+NEO_KHZ800);
struct ExtraSettings {
 uint32_t magic; int32_t height,pause,orientation,guard,led,brightness,calibrated;
 float rollZero,pitchZero,biasX,biasY;
};
ExtraSettings extra={0x4B413901,25,120,0,1,1,24,0,0,0,0,0};
bool imuFound=false,tofFound=false,imuFresh=false,rangeFresh=false,calibrating=false;
uint8_t imuAddr=0,imuIdentity=0;
float imuTemperature=0,accelMagnitude=0;
const char* imuModel(){return imuIdentity==0x70?"MPU6500":imuIdentity==0x68?"MPU6050":"MPU nao identificado";}
 int distanceMM=-1,rangeStatus=255;
float roll=0,pitch=0,rawRoll=0,rawPitch=0,angularRate=0;
uint32_t imuAt=0,sensorTick=0,tofTick=0,rangeAt=0,calAt=0,tiltAt=0;
int calCount=0; float calSum[5]={};
float biasZ=0,yawRate=0,yawAngle=0;
bool yawCalibrated=false;
const char* sensorMessage="Calibre o MPU com o robo nivelado e parado.";
const char* alertMessage="";
// v23: velocidade e pausa pertencem ao usuario; nunca sao parametros aprendidos.
const uint32_t GAIT_MAGIC=0x4B414801; // Motor v24: nao importa notas de outros motores de marcha.
const int TRIALS=31,SEARCH_TRIALS=29;
struct GaitShape {
 int amp,height,trim;
 int stride[4],lift[4]; // Escalas individuais, ordem FE, FD, TE, TD.
 int swing,order,liftShare; // Arco de avanco, sequencia, reparticao levantar/apoiar.
};
struct LegacyGait { uint32_t magic; int amp,speed,height,pause; float score; };
struct LegacyGait14 { uint32_t magic; int amp,speed,height,pause; float score; int liftHold,landHold; uint32_t sessions; };
struct LegacyGait15 { uint32_t magic; int amp,speed,height,pause; float score; int liftHold,landHold; uint32_t sessions; int trim; };
struct LearnedGait { uint32_t magic; GaitShape shape; float score; uint32_t sessions; };
// Declaracoes explicitas tambem para o pre-processador de sketches da Arduino IDE.
GaitShape defaultShape(int amp,int height,int trim);
bool validShape(const GaitShape &g);
void migrateGait(const LegacyGait15 &old);
GaitShape activeShape();
float commandedStride(const GaitShape &g);
LearnedGait learned={};
uint32_t learnedPostureKey=0;
uint32_t postureKey();
bool hasLearnedGait();
GaitShape baseShape={},trialShape={},bestShape={};
bool training=false,bestReady=false,useLearned=false;
int trial=0,trainStage=0,trainCycles=0,restoreGuard=1;
int baseSpeed=5,basePause=120,searchStep=10,dragReports=0;
uint32_t trialAt=0,scoreAt=0,trialLimit=60000;
float scoreSum=0,bestScore=0,trialPeakYaw=0,trialTurn=0;
float filteredYawRate=0,headingTrim=0,headingGoal=0;
bool noAdvance=false,excessTurn=false,headingEnabled=true;
int headingSign=1;
float scores[TRIALS]; int feedback[TRIALS]={};
const char* TRIAL_NAMES[TRIALS]={
 "Referencia inicial","Equilibrio mais esquerdo","Equilibrio mais direito",
 "Amplitude maior","Amplitude menor","Altura maior","Altura menor",
 "FE passo maior","FE passo menor","FD passo maior","FD passo menor",
 "TE passo maior","TE passo menor","TD passo maior","TD passo menor",
 "FE levanta mais","FE levanta menos","FD levanta mais","FD levanta menos",
 "TE levanta mais","TE levanta menos","TD levanta mais","TD levanta menos",
 "Mais arco de avanco","Menos arco de avanco","Outra sequencia A","Outra sequencia B",
 "Mais tempo levantando","Mais tempo apoiando","Confirmar referencia","Confirmar melhor marcha"};
const char* trialName(int n) {
 if(diagonalPattern()&&n==25)return "Mais curso na frente / menos atras";
 if(diagonalPattern()&&n==26)return "Mais curso atras / menos na frente";
 return TRIAL_NAMES[constrain(n,0,TRIALS-1)];
}
int scoreCount=0;
// Perfis separados dos limites manuais. Nenhuma busca altera Calibration.
const uint32_t POSTURE_MAGIC=0x4B415701, JOB_MAGIC=0x4B415702, TRAIN_MAGIC=0x4B415604;
struct PostureProfile {
 uint32_t magic,signature;
 int32_t stand[4],hip[4],braceV[4][4],braceR[4][4],testedLift,lift[4];
 float score;
};
struct AutoCheckpoint {
 uint32_t magic; PostureProfile best,safe;
 int32_t round,index,leg,completed,goal,repeat,repairMode,blocked;
 int32_t caps[4],valid[4],repairs[4];
 float bestScore,validationSum,legScores[4];
};
struct TrainCheckpoint {
 uint32_t magic,signature; GaitShape base,best;
 int32_t nextTrial,speed,pause,step,hasBest;
 float bestScore,scores[TRIALS]; int32_t feedback[TRIALS];
};
struct GaitCandidate {uint32_t magic,signature; GaitShape shape; float score;};
PostureProfile posture={},postureBackup={},autoBest={},autoTrial={},autoCandidate={};
AutoCheckpoint autoCheckpoint={}; TrainCheckpoint trainCheckpoint={}; GaitCandidate gaitCandidate={};
bool usePosture=false,autoRunning=false,autoPaused=false,autoSent=false,autoFailed=false;
bool trainingPaused=false,gaitCandidateActive=false,gaitCandidateTested=false,calibrateLevel=true;
bool autoRecovering=false,autoBlocked=false,autoRepairMode=false;
PostureProfile autoSafe={};
int autoRound=0,autoIndex=0,autoLeg=0,autoStep=-1,autoCompleted=0,autoSamples=0,candidateCycles=0;
int autoGoal=15,autoRepeat=0,autoRecoverStep=0,autoCaps[4]={},autoLegValid[4]={},autoRepairs[4]={};
float autoBestScore=1e6f,autoValidationSum=0,autoSum=0,autoLegScores[4]={-1,-1,-1,-1};
uint32_t autoStageAt=0,autoSettledAt=0,autoSampleAt=0,autoUnstableAt=0,candidateTestAt=0,autoRecoverAt=0;
uint32_t autoTrialId=0,autoCheckpointAt=0,autoCheckpointSaved=0;
bool autoCheckpointPending=false,autoCandidatePending=false,gaitCandidatePending=false;
const char* autoMessage="Calibre o nivel do MPU. Testes nao medem contato ou forca.";
const char* autoFailure="OK";
struct AutoMetrics {
 uint32_t at,lastSample,maxGap; int samples;
 float sumR,sumP,sumRR,sumPP,firstR,firstP,sumRate;
 int firstN;
 float peakR,peakP,peakRate,minG,maxG,baseR,baseP;
};
AutoMetrics autoMetrics={};
uint32_t imuSamplesTotal=0,imuReadFailures=0,imuMaxGap=0;
const char* autoLastFailure="Nenhuma";
bool validPosture(const PostureProfile &v);
void appendProfileJSON(String &s,const PostureProfile &v);
void autoPose(const PostureProfile &v,int leg,int liftPercent);
void applyPosture(const PostureProfile &v);
bool validCandidate(const GaitCandidate &c);
void pauseTraining(const char* reason);
void pauseAuto(const char* reason);
void invalidatePosture();
bool autoCommand(const String &op);
void updateAutoPosture(uint32_t now);
void dumpConfiguration(const char* reason);
void saveAutoCheckpoint(bool force=false);
bool beginAutoRecovery(const char* reason);
void updateAutoRecovery(uint32_t now);
void printPoseDiagnostics(const char* reason);
void noteNvsStats();
void queueWiFiDiagnostic(bool joined,int aid,int reason);
bool diagnosticCommand(const String &op);
size_t nvPutBytes(const char* key,const void* data,size_t size);
size_t nvPutInt(const char* key,int32_t value);
size_t nvPutUInt(const char* key,uint32_t value);
size_t nvPutFloat(const char* key,float value);
bool nvRemove(const char* key);


GaitShape defaultShape(int amp,int height,int trim) {
 GaitShape g={amp,height,trim,{100,100,100,100},{100,100,100,100},100,0,50};return g;
}
bool validShape(const GaitShape &g) {
 if(g.amp<5||g.amp>100||g.height<5||g.height>100||g.trim< -30||g.trim>30||g.swing<60||g.swing>140||g.order<0||g.order>2||g.liftShare<20||g.liftShare>80)return false;
 for(int l=0;l<4;l++)if(g.stride[l]<50||g.stride[l]>150||g.lift[l]<50||g.lift[l]>150)return false;
 return true;
}
void migrateGait(const LegacyGait15 &old) {
 if(old.amp<5||old.amp>100||old.height<5||old.height>100||old.trim< -30||old.trim>30||old.liftHold<0||old.liftHold>800||old.landHold<0||old.landHold>800||!isfinite(old.score)||old.score<0)return;
 learned={GAIT_MAGIC,defaultShape(old.amp,old.height,old.trim),old.score,old.sessions};
 int total=old.liftHold+old.landHold;
 if(total)learned.shape.liftShare=constrain(old.liftHold*100/total,20,80);
 // Velocidade e pausas antigas nao sao importadas para a marcha aprendida.
}
// Bateria 2S: + apos chave -> 10k (1%) -> GPIO1 -> 3k3 (1%) -> GND.
// Capacitor ceramico 100nF entre GPIO1 e GND. Nunca ligar o pack direto no GPIO.
// v43: tensão do conjunto, sem medição individual de células.
int flip41=0;
uint8_t id41=0,dir41[4]={},prox41=0,gesture41=0;
uint16_t color41[4]={};
uint32_t atColor41=0,atProx41=0,atDir41=0,atGesture41=0,events41=0;
char diag41[100]="Iniciando";
bool paused41=false;
uint32_t faceFor42=4000,dance42=0,localAudio42=0,nearHand42=0,stopEpoch42=0;
bool custom42=false;
int poseRate43=100;
uint32_t grace43=0;
bool waiting43=false,held43=false;
int rejected43=0,dx43=0,dy43=0,span43=0;
int demo42=0,threshold42=15,peak42=0,packets42=0;
uint8_t mode42=0,flags42=0;
void interaction42(int event,uint32_t now);
bool setupReg41(uint8_t reg,uint8_t value);
bool apds40=false;int touchBits40=0;uint32_t localUntil40=0;
int cut39=680,roam39=0;
bool low39=false,parking39=false;
const char *status39="Pronto";
uint32_t parked39=0;

const int BATTERY_PIN=1;
const float BATTERY_RATIO=133.0f/33.0f;
bool batteryEnabled=false,batteryValid=false;
float batteryVoltage=0,batteryFactor=1.0f;
uint32_t batteryAt=0,batterySampleAt=0,batterySum=0;
int batterySamples=0;
const char* trainingMessage="Nenhum teste nesta sessao.";
void haltMotion(); void stopAll(); void startMotion(int mode); bool enableServo(int i);
void markDirty(); void respond(int code,const String &s); bool integerArg(const char *name,int &v);
void cancelTraining(const char* reason);
bool saveGaitCandidate();

// Buzzer PIEZO passivo pequeno: GPIO12 -> resistor 220 ohms -> +; - -> GND.
// Modulo: entrada de sinal compativel com 3,3 V no GPIO12 e GND comum.
// Buzzer magnetico/alto consumo requer transistor; nao ligar carga de 5 V ao GPIO.
// Timer independente: nao usa tone()/LEDC, pois os 8 canais estao nos servos.
const int BUZZER_PIN=12;
struct SoundNote {uint16_t hz,ms;};
uint32_t happy28=0;
const SoundNote SOUNDS[13][12]={
 {{880,90},{0,40},{1320,110},{1760,130},{0,0}},
 {{660,90},{880,90},{1100,100},{880,100},{1320,180},{0,0}},
 {{440,80},{0,60},{440,80},{880,180},{0,0}},
 {{1200,60},{800,60},{1400,60},{900,60},{1600,100},{0,0}},
 {{880,180},{660,180},{440,240},{0,0}},
 {{523,120},{659,120},{784,120},{1047,180},{784,120},{659,120},{523,220},{0,0}},
 {{880,160},{0,55},{880,230},{0,0}},
 {{659,100},{784,100},{988,140},{1319,220},{0,0}}, // Boas-vindas Wi-Fi
 // Beethoven, Sinfonia 9, IV, tema da Alegria (Schott, 1826), trecho para buzzer.
 {{370,130},{0,20},{370,150},{392,150},{440,130},{0,20},{440,150},{392,150},{370,150},{330,250},{0,0}},
 {{0,0}}, // 9 reservado ao editor de sons
 // Que susto!
 {{740,55},{1175,60},{1760,110},{0,60},{1568,58},{0,30},{1760,92},{0,65},{988,125}},
 // Tudo girando
 {{784,100},{622,110},{698,100},{523,130},{587,110},{440,145},{494,125},{370,155},{0,45},{392,110},{294,240}},
 {{185,95},{147,80},{125,150},{0,45},{165,75},{131,85},{98,230}}
};
esp_timer_handle_t buzzerTimer=nullptr;
portMUX_TYPE buzzerMux=portMUX_INITIALIZER_UNLOCKED;
bool buzzerRunning=false,buzzerLevel=false,soundEnabled=true,buzzerOK=false;
int soundId=-1,noteIndex=0;
uint32_t noteAt=0;
void buzzerTick(void*) {
  portENTER_CRITICAL(&buzzerMux);
  if(buzzerRunning){buzzerLevel=!buzzerLevel;digitalWrite(BUZZER_PIN,buzzerLevel?HIGH:LOW);}
  portEXIT_CRITICAL(&buzzerMux);
}
void silenceTone() {
  portENTER_CRITICAL(&buzzerMux);
  buzzerRunning=false;buzzerLevel=false;digitalWrite(BUZZER_PIN,LOW);
  portEXIT_CRITICAL(&buzzerMux);
  if(buzzerTimer)esp_timer_stop(buzzerTimer);
}
void stopSound(){soundId=-1;silenceTone();}
void setBuzzer(int hz) {
  silenceTone();
  if(!buzzerOK||!soundEnabled||hz<=0)return;
  portENTER_CRITICAL(&buzzerMux);buzzerRunning=true;portEXIT_CRITICAL(&buzzerMux);
  if(esp_timer_start_periodic(buzzerTimer,500000UL/(unsigned)hz)!=ESP_OK){silenceTone();buzzerOK=false;}
}
void initBuzzer() {
  pinMode(BUZZER_PIN,OUTPUT);digitalWrite(BUZZER_PIN,LOW);
  esp_timer_create_args_t args={};args.callback=buzzerTick;args.name="kani_buzzer";
  args.skip_unhandled_events=true;
  buzzerOK=esp_timer_create(&args,&buzzerTimer)==ESP_OK;
}
void playSound(int id) {
  stopSound();if(!soundEnabled||!buzzerOK||id<0||id==9||id>=13)return;
  soundId=id;noteIndex=0;noteAt=millis();setBuzzer(SOUNDS[id][0].hz);
}
void success28(){happy28=millis();playSound(8);}
// Uma voz, programada pelo usuário. Um novo disparo substitui o som anterior.
struct Beep29 {uint16_t hz,ms,gap;};
Beep29 bank29[256];
int offset29[40],length29[40],cursor29=0,end29=0;
uint32_t at29=0;
bool gap29=false;
void cue29(int i){
 if(!length29[i]||!soundEnabled||!buzzerOK)return;
 stopSound();soundId=9;cursor29=offset29[i];end29=cursor29+length29[i];gap29=false;
 at29=millis();setBuzzer(bank29[cursor29].hz);
}
void tickAudio29(uint32_t now){
 auto &n=bank29[cursor29];
 if(now-at29<uint32_t(gap29?n.gap:n.ms))return;
 at29=now;
 if(!gap29&&n.gap){gap29=true;silenceTone();return;}
 gap29=false;
 if(++cursor29>=end29){stopSound();return;}
 setBuzzer(bank29[cursor29].hz);
}

void updateSound(uint32_t now) {
  if(soundId==9){tickAudio29(now);return;}
  if(soundId<0)return;
  if((uint32_t)(now-noteAt)<SOUNDS[soundId][noteIndex].ms)return;
  noteIndex++;
  if(noteIndex>=12||SOUNDS[soundId][noteIndex].ms==0){stopSound();return;}
  noteAt=now;setBuzzer(SOUNDS[soundId][noteIndex].hz);
}

// O callback Wi-Fi roda em outra tarefa: apenas enfileira o aviso sob lock.
portMUX_TYPE wifiChimeMux=portMUX_INITIALIZER_UNLOCKED;
uint8_t wifiChimesPending=0;
void wifiStationJoined(WiFiEvent_t event) {
  (void)event;queueWiFiDiagnostic(true,0,0);
  portENTER_CRITICAL(&wifiChimeMux);
  if(wifiChimesPending<8)wifiChimesPending++;
  portEXIT_CRITICAL(&wifiChimeMux);
}
void clearWiFiChimes() {
  portENTER_CRITICAL(&wifiChimeMux);wifiChimesPending=0;portEXIT_CRITICAL(&wifiChimeMux);
}
void updateWiFiChime() {
  if(!soundEnabled||!buzzerOK){clearWiFiChimes();return;}
  if(soundId>=0)return;
  bool play=false;
  portENTER_CRITICAL(&wifiChimeMux);
  if(wifiChimesPending){wifiChimesPending--;play=true;}
  portEXIT_CRITICAL(&wifiChimeMux);
  if(play)playSound(7);
}
// Diagnostico de NVS sem apagar namespaces ou calibracoes.
esp_err_t nvsLastError=ESP_OK;
char nvsLastKey[16]={};
uint32_t nvsWrites=0,nvsSkipped=0,nvsWriteMaxMs=0,nvsRetryAt=0;
uint32_t nvsFree=0,nvsAvailable=0,nvsUsed=0,nvsTotal=0,nvsSavedAt=0;
uint8_t nvsVerify[1024];
static_assert(sizeof(AutoCheckpoint)<=sizeof(nvsVerify),"Checkpoint excede buffer de verificacao");
static_assert(sizeof(TrainCheckpoint)<=sizeof(nvsVerify),"Treino excede buffer de verificacao");
void noteNvsStats() {
 nvs_stats_t stats={};esp_err_t err=nvs_get_stats(nullptr,&stats);
 if(err==ESP_OK){
  nvsFree=stats.free_entries;nvsUsed=stats.used_entries;nvsTotal=stats.total_entries;
#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5,5,0)
  nvsAvailable=stats.available_entries;
#else
  nvsAvailable=nvsFree>126?nvsFree-126:0;
#endif
 }
}
size_t nvStore(const char* key,const void* data,size_t size,int kind) {
 if(!storageOK||!key||!data||!size||size>sizeof(nvsVerify))return 0;
 uint32_t now=millis();
 if(nvsLastError!=ESP_OK&&!strcmp(key,nvsLastKey)&&nvsRetryAt&&(int32_t)(now-nvsRetryAt)<0)return 0;
 nvs_handle_t handle=0;esp_err_t err=nvs_open("kani-cal",NVS_READWRITE,&handle);
 bool same=false;
 if(err==ESP_OK) {
  if(kind==1){int32_t old=0;same=nvs_get_i32(handle,key,&old)==ESP_OK&&!memcmp(&old,data,4);}
  else if(kind==2){uint32_t old=0;same=nvs_get_u32(handle,key,&old)==ESP_OK&&!memcmp(&old,data,4);}
  else {size_t len=sizeof(nvsVerify);same=nvs_get_blob(handle,key,nvsVerify,&len)==ESP_OK&&len==size&&!memcmp(nvsVerify,data,size);}
  if(same){nvs_close(handle);nvsSkipped++;return size;}
  if(kind==1)err=nvs_set_i32(handle,key,*(const int32_t*)data);
  else if(kind==2)err=nvs_set_u32(handle,key,*(const uint32_t*)data);
  else err=nvs_set_blob(handle,key,data,size);
  if(err==ESP_OK)err=nvs_commit(handle);
  if(err==ESP_OK) {
   if(kind==1){int32_t v=0;err=nvs_get_i32(handle,key,&v);if(err==ESP_OK&&memcmp(&v,data,4))err=ESP_FAIL;}
   else if(kind==2){uint32_t v=0;err=nvs_get_u32(handle,key,&v);if(err==ESP_OK&&memcmp(&v,data,4))err=ESP_FAIL;}
   else {size_t len=sizeof(nvsVerify);err=nvs_get_blob(handle,key,nvsVerify,&len);if(err==ESP_OK&&(len!=size||memcmp(nvsVerify,data,size)))err=ESP_FAIL;}
  }
  nvs_close(handle);
 }
 noteNvsStats();uint32_t elapsed=millis()-now;nvsWriteMaxMs=max(nvsWriteMaxMs,elapsed);
 if(err!=ESP_OK) {
  nvsLastError=err;snprintf(nvsLastKey,sizeof(nvsLastKey),"%s",key);nvsRetryAt=millis()+30000;
  logPrintf("NVS FALHA chave=%s bytes=%u erro=%s (0x%X) disponiveis=%lu livres=%lu usadas=%lu total=%lu tempo=%lu ms; RAM preservada",key,unsigned(size),esp_err_to_name(err),unsigned(err),(unsigned long)nvsAvailable,(unsigned long)nvsFree,(unsigned long)nvsUsed,(unsigned long)nvsTotal,(unsigned long)elapsed);
  return 0;
 }
 nvsWrites++;nvsSavedAt=millis();
 if(!strcmp(key,nvsLastKey)){nvsLastError=ESP_OK;nvsRetryAt=0;nvsLastKey[0]=0;}
 logPrintf("NVS OK chave=%s bytes=%u livres=%lu tempo=%lu ms escrita=%lu",key,unsigned(size),(unsigned long)nvsFree,(unsigned long)elapsed,(unsigned long)nvsWrites);
 return size;
}
bool nvRemove(const char* key) {
 if(!storageOK)return false;
 nvs_handle_t handle=0;esp_err_t err=nvs_open("kani-cal",NVS_READWRITE,&handle);
 if(err==ESP_OK){err=nvs_erase_key(handle,key);if(err==ESP_ERR_NVS_NOT_FOUND){nvs_close(handle);return true;}if(err==ESP_OK)err=nvs_commit(handle);nvs_close(handle);}
 noteNvsStats();
 if(err!=ESP_OK){nvsLastError=err;snprintf(nvsLastKey,sizeof(nvsLastKey),"%s",key);logPrintf("NVS REMOCAO FALHOU chave=%s erro=%s (0x%X) livres=%lu",key,esp_err_to_name(err),unsigned(err),(unsigned long)nvsFree);return false;}
 nvsWrites++;logPrintf("NVS removido somente registro=%s livres=%lu",key,(unsigned long)nvsFree);return true;
}
size_t nvPutBytes(const char* key,const void* data,size_t size){return nvStore(key,data,size,0);}
size_t nvPutInt(const char* key,int32_t v){return nvStore(key,&v,4,1);}
size_t nvPutUInt(const char* key,uint32_t v){return nvStore(key,&v,4,2);}
size_t nvPutFloat(const char* key,float v){return nvStore(key,&v,4,0);}

void markDirty() {dirty=true;changedAt=millis();}
bool saveSettings() {
  if(!storageOK || training || autoRunning || autoRecovering) return false;
  FullSettings data={0x4B413219,cfg,speedStep,selectedMask,invertedMask,focusServo};
  if(nvPutBytes("fullconfig",&data,sizeof(data))!=sizeof(data)) return false;
  if(nvPutBytes("motion24",&motionOptions,sizeof(motionOptions))!=sizeof(motionOptions))return false;
  if(nvPutInt("amplitude",amplitude)!=sizeof(int32_t))return false;
  if(nvPutInt("sound",soundEnabled?1:0)!=sizeof(int32_t))return false;
  if(nvPutBytes("sensors9",&extra,sizeof(extra))!=sizeof(extra))return false;
  if(imuFound&&nvPutInt("imu-model",imuIdentity)!=sizeof(int32_t))return false;
  if(nvPutBytes("learned23",&learned,sizeof(learned))!=sizeof(learned))return false;
  if(nvPutUInt("learn-post23",learnedPostureKey)!=sizeof(uint32_t))return false;
  if(nvPutInt("heading-on",headingEnabled?1:0)!=sizeof(int32_t))return false;
  if(nvPutInt("heading-sign",headingSign)!=sizeof(int32_t))return false;
  if(nvPutInt("body-support",bodySupport)!=sizeof(int32_t))return false;
  if(nvPutInt("posture-on",usePosture?1:0)!=sizeof(int32_t))return false;
  if(nvPutInt("squat-depth",squatDepth)!=sizeof(int32_t))return false;
  if(nvPutInt("walk-trim",walkTrim)!=sizeof(int32_t))return false;
  if(nvPutFloat("imu-z-bias",biasZ)!=sizeof(float))return false;
  if(nvPutInt("imu-z-ok",yawCalibrated?1:0)!=sizeof(int32_t))return false;
  if(nvPutInt("bat-on",batteryEnabled?1:0)!=sizeof(int32_t))return false;
  if(nvPutFloat("bat-factor",batteryFactor)!=sizeof(float))return false;
  if(nvPutInt("use-ai",useLearned?1:0)!=sizeof(int32_t))return false;
  dirty=false;return true;
}
bool firstIsLow(int i) {return (invertedMask&(1<<i))==0;}
int endpoint(int i,bool first) {return (first==firstIsLow(i))?cfg.servo[i].low:cfg.servo[i].high;}
void stopCycles() {for(int i=0;i<8;i++) if(cycling[i]) {cycling[i]=false;target[i]=pos[i];}}

// Movimento normalizado: +100 = Frente/Cima; -100 = Tras/Baixo.
bool joystickActive=false;
int joystickDirection=0;
int joystickX=0,joystickY=0,joystickPower=100,joyFrameX=0,joyFrameY=0;
int joystickRemainder=0;
float joystickSide(int leg) {
 float forward=joyFrameY,turn=joyFrameX*(forward<0?-1:1);
 float left=forward+turn,right=forward-turn,peak=max(fabs(left),fabs(right));
 if(peak<1)return 0;
 return ((leg==0||leg==2)?left:right)/peak;
}
uint32_t joystickAt=0,joystickSeq=0;
int motionMode=0, motionPhase=0;
int locomotionPreparing=-1,segmentStart[8]={},segmentTravel=0,segmentProgress=0;
uint8_t autoSuspendedMask=0;
int gaitRotation[4]={0,0,0,0};
uint32_t phaseReached=0;
bool phaseWaiting=false;
const char* MOTIONS[]={"Parado","Andar frente","Andar tras","Girar esquerda","Girar direita","Dancar","Agachar","Levantar","Pulo frontal experimental","Zero","Andar esquerda","Andar direita","Tchau esquerdo","Tchau direito","Reverencia","Alongar","Carinho","Rebolado","Patinha esquerda","Patinha direita","Flexao","Preparar apoio","Balanco do corpo","Tchau alternado","Agachar/levantar em ciclo","Respirar"};
// v31: programa linear com blocos IF/ELSE e WHILE. Sem chamadas recursivas.
struct Block31 {int kind,sensor,op,limit,timeout,start,split,end;};
Block31 blocks31[40];
int actions31[40],blockCount31=0,pc31=0,branchEnd31=0;
enum {POSE31, WATCH31, ACTION31, REST31};
int stage31=REST31;
uint32_t since31=0,entered31=0;
struct Frame28 {int8_t axis[8];uint16_t ms,pause;};
Frame28 frames28[40];
int from28[8],ticks28=0,tick28=0,index28=0,size28=0,repeats28=0,rate28=100,round28=0,epoch28=1;
bool playing28=false,manual28=false;
uint32_t ping28=0,wait28=0;
int navTask=0; bool navAligned=false;
void navFinish(const char *why);
void navPhase(uint32_t now);
void haltMotion() {
  ++stopEpoch42;custom42=false;demo42=0;localAudio42=0;
  localUntil40=0;
  if(roam39){roam39=0;status39="Exploração interrompida";}
  parking39=false;
  playing28=manual28=false;epoch28=epoch28%999998+1;happy28=0;
  joystickActive=false;joystickDirection=0;joystickX=joystickY=joyFrameX=joyFrameY=joystickRemainder=0;joystickPower=100;
  stopSound();motionMode=0;phaseWaiting=false;locomotionPreparing=-1;segmentTravel=segmentProgress=0;headingTrim=headingGoal=0;gaitCandidateActive=false;autoRecovering=false;
  for(int i=0;i<8;i++){cycling[i]=false;target[i]=pos[i];}
}
int semanticPosition(int i,int percent) {
  percent=constrain(percent,-100,100);
  int edge=endpoint(i,percent>=0);
  return cfg.servo[i].zero+(edge-cfg.servo[i].zero)*abs(percent)/100;
}
void pose(int i,int percent) {target[i]=semanticPosition(i,percent);}

uint32_t hashBytes(uint32_t h,const void* value,size_t length) {
 const uint8_t* p=(const uint8_t*)value;while(length--)h=(h^*p++)*16777619UL;return h;
}
uint32_t postureContext() {
 uint32_t h=2166136261UL;
 h=hashBytes(h,&cfg,sizeof(cfg));h=hashBytes(h,&invertedMask,sizeof(invertedMask));
 h=hashBytes(h,&extra.height,sizeof(extra.height));
 h=hashBytes(h,&bodySupport,sizeof(bodySupport));h=hashBytes(h,&extra.orientation,sizeof(extra.orientation));
 h=hashBytes(h,&extra.rollZero,sizeof(float));h=hashBytes(h,&extra.pitchZero,sizeof(float));
 h=hashBytes(h,&imuIdentity,sizeof(imuIdentity));return h;
}
bool validPosture(const PostureProfile &v) {
 if(v.magic!=POSTURE_MAGIC||v.testedLift<5||v.testedLift>100||!isfinite(v.score)||v.score<0)return false;
 for(int l=0;l<4;l++) {
  if(v.lift[l]<5||v.lift[l]>v.testedLift)return false;
  if(v.stand[l]<10||v.stand[l]>90||abs(v.hip[l])>30)return false;
  for(int k=0;k<4;k++)if(abs(v.braceV[l][k])>12||abs(v.braceR[l][k])>18||
    (l==k&&(v.braceV[l][k]||v.braceR[l][k])))return false;
 }return true;
}
bool postureUsable(){return usePosture&&extra.calibrated&&validPosture(posture)&&posture.signature==postureContext();}
uint32_t postureKey() {
 uint32_t h=postureContext();bool on=postureUsable();h=hashBytes(h,&on,sizeof(on));
 if(on){h=hashBytes(h,posture.stand,sizeof(posture.stand));h=hashBytes(h,posture.hip,sizeof(posture.hip));h=hashBytes(h,posture.braceV,sizeof(posture.braceV));h=hashBytes(h,posture.braceR,sizeof(posture.braceR));h=hashBytes(h,posture.lift,sizeof(posture.lift));}
 return h;
}
bool hasLearnedGait(){return learned.magic==GAIT_MAGIC&&learnedPostureKey==locomotionKey();}
uint32_t gaitContext() {
 uint32_t h=locomotionKey();
 h=hashBytes(h,&amplitude,sizeof(amplitude));h=hashBytes(h,&extra.height,sizeof(extra.height));h=hashBytes(h,&walkTrim,sizeof(walkTrim));
 h=hashBytes(h,&headingEnabled,sizeof(headingEnabled));h=hashBytes(h,&headingSign,sizeof(headingSign));return h;
}
bool validCandidate(const GaitCandidate &c){return c.magic==GAIT_MAGIC&&validShape(c.shape)&&isfinite(c.score)&&c.score>=0&&c.signature==gaitContext();}
int supportPosition(int l){return postureUsable()?int(posture.stand[l]):bodySupport;}
int hipPosition(int l){return postureUsable()?int(posture.hip[l]):0;}
int supportBrace(int swing,int l){return postureUsable()?int(posture.braceV[swing][l]):0;}
int rotationBrace(int swing,int l){return postureUsable()?int(posture.braceR[swing][l]):0;}
int gaitStageCount(){return 4;}
void invalidatePosture() {
 learned={};useLearned=false;bestReady=false;usePosture=false;autoCandidate={};autoCheckpoint={};autoPaused=false;autoCandidatePending=false;gaitCandidatePending=false;autoCheckpointPending=false;autoBlocked=false;autoRecovering=false;
 gaitCandidate={};gaitCandidateActive=false;trainingPaused=false;trainCheckpoint={};
 if(storageOK){nvRemove("auto-job23");nvRemove("auto-cand23");nvRemove("train-job23");nvRemove("gait-cand23");}
}
bool servosSettled(){for(int i=0;i<8;i++)if(pos[i]!=target[i]||cycling[i])return false;return true;}
bool prepareAutoServos() {
 for(int i=0;i<8;i++)if(!validCalibration(cfg.servo[i])||cfg.servo[i].zero<=cfg.servo[i].low||cfg.servo[i].zero>=cfg.servo[i].high)return false;
 for(int i=0;i<8;i++)if(!enableServo(i))return false;
 return true;
}
void autoPose(const PostureProfile &v,int leg,int liftPercent) {
 for(int l=0;l<4;l++) {
  int vertical=v.stand[l],rotation=v.hip[l];
  if(leg>=0){vertical=constrain(vertical+int(v.braceV[leg][l]),10,90);rotation+=v.braceR[leg][l];}
  if(l==leg)vertical=v.stand[l]-(v.stand[l]+100)*v.lift[leg]*liftPercent/10000;
  pose(l*2,constrain(rotation,-90,90));pose(l*2+1,constrain(vertical,-90,90));
 }
}
void printPoseDiagnostics(const char* reason) {
 logPrintf("Alvos %s | S1..8 us [%d,%d,%d,%d,%d,%d,%d,%d]",reason,target[0],target[1],target[2],target[3],target[4],target[5],target[6],target[7]);
}
void saveAutoCheckpoint(bool force) {
 autoCheckpoint={};autoCheckpoint.magic=JOB_MAGIC;autoCheckpoint.best=autoBest;autoCheckpoint.safe=autoSafe;
 autoCheckpoint.round=autoRound;autoCheckpoint.index=autoIndex;autoCheckpoint.leg=autoLeg;autoCheckpoint.completed=autoCompleted;
 autoCheckpoint.goal=autoGoal;autoCheckpoint.repeat=autoRepeat;autoCheckpoint.repairMode=autoRepairMode?1:0;autoCheckpoint.blocked=autoBlocked?1:0;
 autoCheckpoint.bestScore=autoBestScore;autoCheckpoint.validationSum=autoValidationSum;
 for(int l=0;l<4;l++){autoCheckpoint.legScores[l]=autoLegScores[l];autoCheckpoint.caps[l]=autoCaps[l];autoCheckpoint.valid[l]=autoLegValid[l];autoCheckpoint.repairs[l]=autoRepairs[l];}
 autoCheckpointPending=true;
 if(!force&&autoCheckpointAt&&(uint32_t)(millis()-autoCheckpointAt)<15000)return;
 autoCheckpointAt=millis();
 if(storageOK&&nvPutBytes("auto-job23",&autoCheckpoint,sizeof(autoCheckpoint))==sizeof(autoCheckpoint)) {
  autoCheckpointPending=false;autoCheckpointSaved=autoCompleted;
  logPrintf("Progresso persistido: teste=%d etapa=%d pata=%d proximo=%d elevacao=%d%%",autoCompleted,autoRound,autoLeg+1,autoIndex,autoGoal);
 }
}
PostureProfile recoveryProfile={};
bool recoveryUseApplied=false;
int autoSuspendedLeg=-1;
bool beginAutoRecovery(const char* reason) {
 if(!imuFresh||!extra.calibrated||max(fabs(roll),fabs(pitch))>12)return false;
 for(int i=0;i<8;i++)if(!enabled[i])return false;
 recoveryProfile=recoveryUseApplied?posture:(validPosture(autoBest)?autoBest:posture);
 if(!validPosture(recoveryProfile))return false;
 haltMotion();autoRecovering=true;autoRecoverAt=millis();autoRecoverStep=0;
 int leg=autoSuspendedLeg>=0?autoSuspendedLeg:constrain(autoLeg,0,3);
 uint8_t mask=recoveryUseApplied&&autoSuspendedMask?autoSuspendedMask:uint8_t(1U<<leg);
 for(int l=0;l<4;l++)if(mask&(1U<<l))pose(l*2+1,recoveryProfile.stand[l]);
 logPrintf("Recuperacao de quatro apoios: %s | primeiro baixar pata %d | roll %.1f pitch %.1f",reason,leg+1,roll,pitch);
 printPoseDiagnostics("recuperacao");return true;
}
void updateAutoRecovery(uint32_t now) {
 if(!autoRecovering)return;
 if(!imuFresh||max(fabs(roll),fabs(pitch))>12||(uint32_t)(now-autoRecoverAt)>25000) {
  autoRecovering=false;haltMotion();autoMessage="Recuperacao pausada. Reposicione o corpo, confira o MPU e use Apoiar quatro patas.";
  logPrintf("Recuperacao interrompida | MPU=%d roll=%.1f pitch=%.1f tempo=%lu",imuFresh,roll,pitch,(unsigned long)(now-autoRecoverAt));return;
 }
 if(!servosSettled())return;
 if(autoRecoverStep==0){autoRecoverStep=1;autoSettledAt=now;return;}
 if((uint32_t)(now-autoSettledAt)<500)return;
 if(autoRecoverStep==1){autoPose(recoveryProfile,-1,0);autoSuspendedLeg=-1;autoSuspendedMask=0;autoRecoverStep=2;autoSettledAt=now;printPoseDiagnostics("base restaurada");return;}
 autoRecovering=false;autoMessage="Quatro apoios comandados. Confira o contato dos pes e use Retomar; nada reinicia sozinho.";
 logPrintf("Base restaurada | roll %.1f pitch %.1f | aguardando retomada manual",roll,pitch);
}
void pauseAuto(const char* reason) {
 if(!autoRunning)return;
 autoRunning=false;autoPaused=true;autoSent=false;haltMotion();saveAutoCheckpoint(true);
 autoMessage=reason;
 logPrintf("Ajuste pausado: %s | etapa=%d teste=%d pata=%d elevacao=%d%% roll=%.1f pitch=%.1f",reason,autoRound,autoIndex,autoLeg+1,autoGoal,roll,pitch);
 beginAutoRecovery(reason);
}
void resetAutoMetrics() {
 autoMetrics={};autoMetrics.at=millis();autoMetrics.minG=10;autoMetrics.maxG=0;
 autoSamples=0;autoSum=0;autoSampleAt=0;autoFailure="OK";autoFailed=false;
}
void captureAutoMetrics() {
 if(imuAt==autoMetrics.lastSample)return;
 if(autoMetrics.lastSample)autoMetrics.maxGap=max(autoMetrics.maxGap,imuAt-autoMetrics.lastSample);
 autoMetrics.lastSample=imuAt;
 autoMetrics.peakR=max(autoMetrics.peakR,float(fabs(roll)));autoMetrics.peakP=max(autoMetrics.peakP,float(fabs(pitch)));
 autoMetrics.peakRate=max(autoMetrics.peakRate,angularRate);
 autoMetrics.minG=min(autoMetrics.minG,accelMagnitude);autoMetrics.maxG=max(autoMetrics.maxG,accelMagnitude);
}
void prepareAutoTrial() {
 autoTrial=autoBest;
 if(autoRound==0) {
  if(autoIndex==1||autoIndex==2)for(int l=0;l<4;l++)autoTrial.stand[l]=constrain(int(autoTrial.stand[l])+(autoIndex==1?8:-8),10,90);
  if(autoIndex>=3&&autoIndex<=10){int l=(autoIndex-3)/2;autoTrial.stand[l]=constrain(int(autoTrial.stand[l])+(autoIndex%2?6:-6),10,90);}
  if(autoIndex>=11){int l=(autoIndex-11)/2;autoTrial.hip[l]=constrain(int(autoTrial.hip[l])+(autoIndex%2?6:-6),-30,30);}
 } else {
  autoTrial.lift[autoLeg]=autoGoal;
  if(autoRound==1&&autoIndex>0) {
   int option=(autoIndex-1)%6,slot=option/2,l=0;
   for(int k=0,seen=0;k<4;k++)if(k!=autoLeg){if(seen==slot){l=k;break;}seen++;}
   int delta=option%2?-1:1;
   if(autoIndex<=6)autoTrial.braceV[autoLeg][l]=constrain(int(autoTrial.braceV[autoLeg][l])+delta*4,-12,12);
   else autoTrial.braceR[autoLeg][l]=constrain(int(autoTrial.braceR[autoLeg][l])+delta*6,-18,18);
  }
 }
 autoTrialId++;autoStep=-1;autoSent=false;autoUnstableAt=0;autoSettledAt=0;resetAutoMetrics();
 autoMessage=autoRound==0?"Comparando posturas de quatro apoios.":autoRound==1?"Procurando apoio em uma elevacao pequena.":autoRound==2?"Aumentando elevacao; duas repeticoes antes de aceitar.":"Validando cada pata duas vezes; falha retorna a busca.";
 logPrintf("A%lu inicio etapa=%d teste=%d pata=%d repeticao=%d elevacao=%d%% teto=%d%% apoio solicitado=%d%% vel usuario=%d ajuste=%d",(unsigned long)autoTrialId,autoRound,autoIndex,autoLeg+1,autoRepeat,autoRound?autoGoal:0,extra.height,bodySupport,speedStep,min(speedStep,8));
 logPrintf("A%lu perfil apoio [%ld,%ld,%ld,%ld] rot [%ld,%ld,%ld,%ld] elevacao validada [%ld,%ld,%ld,%ld]",(unsigned long)autoTrialId,(long)autoTrial.stand[0],(long)autoTrial.stand[1],(long)autoTrial.stand[2],(long)autoTrial.stand[3],(long)autoTrial.hip[0],(long)autoTrial.hip[1],(long)autoTrial.hip[2],(long)autoTrial.hip[3],(long)autoBest.lift[0],(long)autoBest.lift[1],(long)autoBest.lift[2],(long)autoBest.lift[3]);
 if(autoRound)logPrintf("A%lu suporte V[%ld,%ld,%ld,%ld] R[%ld,%ld,%ld,%ld]",(unsigned long)autoTrialId,(long)autoTrial.braceV[autoLeg][0],(long)autoTrial.braceV[autoLeg][1],(long)autoTrial.braceV[autoLeg][2],(long)autoTrial.braceV[autoLeg][3],(long)autoTrial.braceR[autoLeg][0],(long)autoTrial.braceR[autoLeg][1],(long)autoTrial.braceR[autoLeg][2],(long)autoTrial.braceR[autoLeg][3]);
}
void rejectAuto(const char* reason) {
 if(autoFailed)return;
 autoFailed=true;autoFailure=reason;autoLastFailure=reason;
 logPrintf("A%lu REPROVADO motivo=%s fase=%d | instante r=%.2f p=%.2f taxa=%.1f g=%.3f | pico r=%.2f p=%.2f",(unsigned long)autoTrialId,reason,autoStep,roll,pitch,angularRate,accelMagnitude,autoMetrics.peakR,autoMetrics.peakP);
 logPrintf("A%lu PWM atual(us) [%d,%d,%d,%d,%d,%d,%d,%d]",(unsigned long)autoTrialId,pos[0],pos[1],pos[2],pos[3],pos[4],pos[5],pos[6],pos[7]);
 printPoseDiagnostics("falha antes do retorno");
}
bool persistAutoCandidate() {
 if(!validPosture(autoCandidate))return false;
 bool ok=storageOK&&nvPutBytes("auto-cand23",&autoCandidate,sizeof(autoCandidate))==sizeof(autoCandidate);
 autoCandidatePending=!ok;
 if(ok){nvRemove("auto-job23");autoCheckpoint={};autoCheckpointPending=false;autoCheckpointSaved=autoCompleted;}
 return ok;
}
void blockAuto(const char* reason) {
 autoRunning=false;autoPaused=false;autoBlocked=true;haltMotion();saveAutoCheckpoint(true);
 autoMessage=reason;logPrintf("Ajuste bloqueado: %s | pata=%d elevacao=%d%%",reason,autoLeg+1,autoGoal);beginAutoRecovery(reason);
}
void nextAutoLeg() {
 if(autoRepairMode){autoRound=3;autoLeg=0;autoIndex=0;autoRepeat=0;autoValidationSum=0;for(int l=0;l<4;l++)autoLegScores[l]=-1;autoGoal=autoBest.lift[0];return;}
 autoLeg++;autoIndex=autoRepeat=0;autoBestScore=1e6f;autoSafe=autoBest;
 if(autoLeg>=4){autoRound=3;autoLeg=0;autoGoal=autoBest.lift[0];autoValidationSum=0;}
 else {autoRound=1;autoGoal=min(15,autoCaps[autoLeg]);}
}
void finishAutoTrial() {
 float score=autoFailed||autoSamples<25?1e6f:autoSum/max(1,autoSamples);
 logPrintf("A%lu fim resultado=%s motivo=%s nota=%.3f amostras=%d gapMax=%lu ms picoR=%.2f picoP=%.2f taxaMax=%.1f gMin=%.3f gMax=%.3f",(unsigned long)autoTrialId,score>=1e5f?"DESCARTADO":"VALIDO",autoFailure,score,autoSamples,(unsigned long)autoMetrics.maxGap,autoMetrics.peakR,autoMetrics.peakP,autoMetrics.peakRate,autoMetrics.minG,autoMetrics.maxG);
 autoCompleted++;
 if(autoRound==0||autoRound==1) {
  if(score<autoBestScore-max(0.05f,autoBestScore*0.03f)){autoBest=autoTrial;autoBestScore=score;}
  autoIndex++;
  if(autoRound==0&&autoIndex>=19) {
   if(autoBestScore>=1e5f){blockAuto("Nenhuma postura estavel. Confira referencia e montagem; use novo ajuste apos corrigir.");return;}
   autoRound=1;autoLeg=autoIndex=0;autoGoal=min(15,autoCaps[0]);autoSafe=autoBest;autoBestScore=1e6f;
  } else if(autoRound==1&&autoIndex>=13) {
   autoIndex=0;
   if(autoBestScore<1e5f) {
    autoLegValid[autoLeg]=1;autoSafe=autoBest;
    if(!autoRepairMode&&autoGoal<autoCaps[autoLeg]){autoRound=2;autoGoal=min(autoCaps[autoLeg],autoGoal+10);autoRepeat=0;}
    else nextAutoLeg();
   } else if(autoLegValid[autoLeg]&&autoGoal>autoSafe.lift[autoLeg]) {
    autoBest=autoSafe;logPrintf("Pata %d: teto solicitado %d%%; mantida elevacao estavel %ld%%",autoLeg+1,autoCaps[autoLeg],(long)autoBest.lift[autoLeg]);nextAutoLeg();
   } else if(autoGoal>5) {
    autoBest=autoSafe;autoGoal=max(5,autoGoal-5);autoBestScore=1e6f;
    logPrintf("Pata %d sem apoio nesta altura; nova busca em %d%%",autoLeg+1,autoGoal);
   } else {blockAuto("Sem apoio validado mesmo com elevacao pequena. Confira peso, aderencia e montagem antes de novo ajuste.");return;}
  }
 } else if(autoRound==2) {
  if(score<1e5f) {
   if(++autoRepeat>=2){autoBest=autoTrial;autoSafe=autoBest;autoRepeat=0;if(autoGoal>=autoCaps[autoLeg])nextAutoLeg();else autoGoal=min(autoCaps[autoLeg],autoGoal+10);}
  } else {autoRound=1;autoIndex=autoRepeat=0;autoBestScore=1e6f;autoSafe=autoBest;logPrintf("Pata %d: procurando novos apoios antes de aumentar para %d%%",autoLeg+1,autoGoal);}
 } else {
  if(score>=1e5f) {
   if(++autoRepairs[autoLeg]>2||autoBest.lift[autoLeg]<=5){blockAuto("Validacao inconsistente apos duas reparacoes. Confira montagem e reinicie o ajuste.");return;}
   autoRepairMode=true;autoCaps[autoLeg]=max(5,int(autoBest.lift[autoLeg])-5);autoGoal=autoCaps[autoLeg];
   autoLegValid[autoLeg]=0;autoSafe=autoBest;autoRound=1;autoIndex=autoRepeat=0;autoBestScore=1e6f;
   logPrintf("Validacao falhou na pata %d: retornando a busca em %d%%, reparacao %d/2",autoLeg+1,autoGoal,autoRepairs[autoLeg]);
  } else {
   autoLegScores[autoLeg]=max(autoLegScores[autoLeg],score);autoValidationSum+=score;
   if(++autoRepeat>=2){autoLeg++;autoRepeat=0;}
   if(autoLeg>=4) {
    autoBest.score=autoValidationSum/8;autoCandidate=autoBest;autoRunning=autoPaused=false;autoBlocked=false;
    autoCandidatePending=true;persistAutoCandidate();
    autoMessage="Candidato concluido e repetido. Teste a postura, confira os quatro apoios e aplique.";
    logPrintf("AJUSTE CONCLUIDO: elevacoes [%ld,%ld,%ld,%ld]%% teto pedido=%d%% nota=%.3f; contato e avanco nao medidos",(long)autoBest.lift[0],(long)autoBest.lift[1],(long)autoBest.lift[2],(long)autoBest.lift[3],extra.height,autoBest.score);return;
   }
   autoGoal=autoBest.lift[autoLeg];
  }
 }
 saveAutoCheckpoint();prepareAutoTrial();
}
void updateAutoPosture(uint32_t now) {
 if(!autoRunning)return;
 if(!imuFresh||!extra.calibrated){pauseAuto("MPU sem leitura atual. Confirme sensores antes de retomar.");return;}
 if(autoBest.signature!=postureContext()){pauseAuto("Referencia ou limites mudaram; inicie novo ajuste.");return;}
 captureAutoMetrics();float tilt=max(fabs(roll),fabs(pitch));
 if(tilt>12) {
  rejectAuto("INCLINACAO_ABSOLUTA_ACIMA_12");finishAutoTrial();
  if(autoRunning)pauseAuto("Inclinacao acima de 12 graus. Candidata descartada; reposicione antes de retomar.");return;
 }
 bool disturbance=tilt>10||angularRate>90||accelMagnitude<0.65f||accelMagnitude>1.35f;
 if(disturbance&&autoStep>=0&&autoStep<=3) {
  if(!autoUnstableAt)autoUnstableAt=now;
  if((uint32_t)(now-autoUnstableAt)>250){rejectAuto(tilt>10?"INCLINACAO_ACIMA_10_POR_250MS":angularRate>90?"GIRO_RAPIDO_ACIMA_90": "ACELERACAO_FORA_0.65_1.35G");autoStep=4;autoSent=false;}
 } else autoUnstableAt=0;
 if(!autoSent) {
  int leg=autoRound==0?-1:autoLeg;
  if(autoStep==-2){int down=autoSuspendedLeg>=0?autoSuspendedLeg:autoLeg;pose(down*2+1,autoBest.stand[down]);}
  else if(autoStep==-1||autoStep==5)autoPose(autoBest,-1,0);
  else if(autoStep==4){if(leg>=0)pose(leg*2+1,autoBest.stand[leg]);}
  else {const int lift[]={0,25,50,100};autoPose(autoTrial,leg,lift[constrain(autoStep,0,3)]);if(leg>=0&&autoStep>=1)autoSuspendedLeg=leg;}
  autoSent=true;autoStageAt=now;autoSettledAt=0;autoSampleAt=0;
  char phase[40];snprintf(phase,sizeof(phase),"A%lu fase %d",(unsigned long)autoTrialId,autoStep);printPoseDiagnostics(phase);
 }
 if((uint32_t)(now-autoStageAt)>45000){rejectAuto("ALVO_NAO_CONCLUIDO_45S");finishAutoTrial();if(autoRunning)pauseAuto("Tempo de movimento excedido. Confira os servos.");return;}
 if(!servosSettled())return;
 if(!autoSettledAt){autoSettledAt=now;return;}
 uint32_t elapsed=now-autoSettledAt;
 if(autoStep==-2){if(elapsed>=500){autoSuspendedLeg=-1;autoStep=-1;autoSent=false;}return;}
 if(autoStep==-1){if(elapsed>=700){autoMetrics.baseR=roll;autoMetrics.baseP=pitch;autoStep=0;autoSent=false;}return;}
 if(autoStep==4){if(elapsed>=500){autoSuspendedLeg=-1;autoStep=5;autoSent=false;}return;}
 if(autoStep==5){if(elapsed>=500)finishAutoTrial();return;}
 bool measure=autoRound==0||autoStep==3;
 if(!measure){if(elapsed>=400){autoStep++;autoSent=false;}return;}
 if(elapsed<600)return;
 if(imuAt!=autoSampleAt) {
  autoSampleAt=imuAt;autoSamples++;autoSum+=roll*roll+pitch*pitch+angularRate*0.04f;
  autoMetrics.sumR+=roll;autoMetrics.sumP+=pitch;autoMetrics.sumRR+=roll*roll;autoMetrics.sumPP+=pitch*pitch;autoMetrics.sumRate+=angularRate;
  if(elapsed<1100){autoMetrics.firstR+=roll;autoMetrics.firstP+=pitch;autoMetrics.firstN++;}
 }
 if(elapsed<1600||(autoSamples<25&&elapsed<2600))return;
 if(autoSamples<25)rejectAuto("AMOSTRAGEM_MENOR_25");
 else {
  float n=autoSamples,mr=autoMetrics.sumR/n,mp=autoMetrics.sumP/n;
  float sr=sqrtf(max(0.0f,autoMetrics.sumRR/n-mr*mr)),sp=sqrtf(max(0.0f,autoMetrics.sumPP/n-mp*mp));
  float drift=0;int tail=autoSamples-autoMetrics.firstN;
  if(autoMetrics.firstN>0&&tail>0)drift=max(fabs((autoMetrics.sumR-autoMetrics.firstR)/tail-autoMetrics.firstR/autoMetrics.firstN),fabs((autoMetrics.sumP-autoMetrics.firstP)/tail-autoMetrics.firstP/autoMetrics.firstN));
  logPrintf("A%lu medicao n=%d mediaR=%.2f mediaP=%.2f desvioR=%.2f desvioP=%.2f deriva=%.2f taxaMedia=%.2f; limites media=9.5 desvio=1.5 deriva=1.5 taxa=6",(unsigned long)autoTrialId,autoSamples,mr,mp,sr,sp,drift,autoMetrics.sumRate/n);
  if(max(fabs(mr),fabs(mp))>9.5f)rejectAuto("MEDIA_INCLINACAO_ACIMA_9.5");
  else if(max(sr,sp)>1.5f)rejectAuto("OSCILACAO_DESVIO_ACIMA_1.5");
  else if(drift>1.5f)rejectAuto("DERIVA_ACIMA_1.5");
  else if(autoMetrics.sumRate/n>6)rejectAuto("MOVIMENTO_RESIDUAL_ACIMA_6");
 }
 autoStep=4;autoSent=false;
}

void applyPosture(const PostureProfile &v) {
 postureBackup=posture;
 if(storageOK&&validPosture(postureBackup)&&nvPutBytes("posture-old23",&postureBackup,sizeof(postureBackup))!=sizeof(postureBackup))logLine("Falha ao gravar copia da postura anterior.");
 posture=v;usePosture=true;learned={};useLearned=false;gaitCandidate={};gaitCandidatePending=false;trainingPaused=false;trainCheckpoint={};
 autoCandidatePending=autoCheckpointPending=false;autoCheckpoint={};if(storageOK)nvRemove("auto-job23");
 if(storageOK){nvRemove("train-job23");nvRemove("gait-cand23");}markDirty();
}
bool autoCommand(const String &op) {
 if(!op.startsWith("auto_"))return false;
 if(op=="auto_reject") {
  if(!autoRunning){respond(409,"Nenhum teste em andamento.");return true;}
  rejectAuto("APOIO_RUIM_INFORMADO_PELO_USUARIO");autoStep=4;autoSent=false;respond(200,"Teste descartado; baixando a pata antes de continuar.");return true;
 }
 if(op=="auto_pause") {
  if(autoRecovering){haltMotion();autoMessage="Recuperacao pausada pelo usuario.";}
  else pauseAuto("Pausado pelo usuario. Quatro apoios serao comandados quando for seguro.");
  respond(200,"Ajuste pausado; sem retomada automatica.");return true;
 }
 if(autoRunning||autoRecovering){respond(409,"Aguarde a base ou pause o ajuste antes deste comando.");return true;}
 if(training||calibrating){respond(409,"Pause o aprendizado e aguarde a calibracao.");return true;}
 if(op=="auto_recover") {
  if(motionMode||explore>=0){respond(409,"Pare os movimentos primeiro.");return true;}
  if(!imuFresh||!extra.calibrated||max(fabs(roll),fabs(pitch))>12){respond(409,"Confira o MPU e reposicione abaixo de 12 graus antes da recuperacao.");return true;}
  if(!prepareAutoServos()){stopAll();respond(409,"Confira limites e sinais PWM.");return true;}
  bool ok=beginAutoRecovery("comando Apoiar quatro patas");respond(ok?200:409,ok?"Baixando a pata e restaurando quatro apoios.":"Inicie um ajuste para obter uma base compativel.");return true;
 }
 if(op=="auto_use") {
  int v;if(!integerArg("delta",v)||(v!=0&&v!=1)){respond(400,"Opcao invalida.");return true;}
  if(motionMode||!servosSettled()){respond(409,"Pare os movimentos primeiro.");return true;}
  if(v&&(!validPosture(posture)||posture.signature!=postureContext())){respond(409,"Aplique um ajuste compativel primeiro.");return true;}
  usePosture=v;learned={};useLearned=false;gaitCandidate={};trainingPaused=false;trainCheckpoint={};
  if(storageOK){nvRemove("train-job23");nvRemove("gait-cand23");}markDirty();dumpConfiguration("troca de postura");respond(200,"Postura selecionada. Novo treino de marcha necessario.");return true;
 }
 if(op=="auto_apply"||op=="auto_restore") {
  if(motionMode||!servosSettled()){respond(409,"Pare os movimentos primeiro.");return true;}
  PostureProfile v=op=="auto_apply"?autoCandidate:postureBackup;
  if(!validPosture(v)||v.signature!=postureContext()){respond(409,"Sem perfil compativel. Confira limites e referencia.");return true;}
  if(!storageOK||(validPosture(posture)&&nvPutBytes("posture-old23",&posture,sizeof(posture))!=sizeof(posture))||nvPutBytes("posture23",&v,sizeof(v))!=sizeof(v)){respond(500,"Falha NVS. Perfil anterior preservado; veja diagnostico.");return true;}
  applyPosture(v);dumpConfiguration("postura aplicada");respond(200,"Postura e elevacoes individuais aplicadas. Limites manuais preservados.");return true;
 }
 if(op=="auto_stand") {
  if(motionMode||explore>=0||!servosSettled()){respond(409,"Pare os movimentos e encerre a exploracao.");return true;}
  if(!validPosture(autoCandidate)||autoCandidate.signature!=postureContext()){respond(409,"Conclua o ajuste primeiro.");return true;}
  if(!imuFresh||gaitTiltLatched||max(fabs(roll),fabs(pitch))>10){respond(409,"Reposicione e confira o MPU.");return true;}
  haltMotion();if(!prepareAutoServos()){stopAll();respond(409,"Confira limites e PWM.");return true;}
  recoveryProfile=autoCandidate;autoBest=autoCandidate;beginAutoRecovery("testar postura candidata");
  respond(200,"Restaurando a postura candidata; confira os quatro apoios.");return true;
 }
 if(op!="auto_start"&&op!="auto_resume"){respond(400,"Comando desconhecido.");return true;}
 if(!storageOK||!imuFresh||!extra.calibrated||!yawCalibrated){respond(409,"Calibre o MPU e confira a NVS antes de iniciar.");return true;}
 if(gaitTiltLatched||max(fabs(roll),fabs(pitch))>12){respond(409,"Reposicione abaixo de 12 graus e libere a marcha. Depois use Apoiar quatro patas.");return true;}
 if(explore>=0||motionMode||!servosSettled()){respond(409,"Pare os movimentos e encerre a exploracao.");return true;}
 if(!saveSettings()){respond(500,"Falha ao preservar configuracoes na NVS. Veja o erro detalhado no Log.");return true;}
 if(op=="auto_resume") {
  if(autoBlocked||autoCheckpoint.magic!=JOB_MAGIC||!validPosture(autoCheckpoint.best)||autoCheckpoint.best.signature!=postureContext()){respond(409,"Sem progresso retomavel compativel. Confira o motivo no Log ou inicie novo ajuste.");return true;}
  autoBest=autoCheckpoint.best;autoSafe=autoCheckpoint.safe;autoRound=autoCheckpoint.round;autoIndex=autoCheckpoint.index;
  autoLeg=autoCheckpoint.leg;autoCompleted=autoCheckpoint.completed;autoGoal=autoCheckpoint.goal;autoRepeat=autoCheckpoint.repeat;
  autoRepairMode=autoCheckpoint.repairMode!=0;autoBestScore=autoCheckpoint.bestScore;autoValidationSum=autoCheckpoint.validationSum;
  for(int l=0;l<4;l++){autoLegScores[l]=autoCheckpoint.legScores[l];autoCaps[l]=autoCheckpoint.caps[l];autoLegValid[l]=autoCheckpoint.valid[l];autoRepairs[l]=autoCheckpoint.repairs[l];}
 } else {
  autoCandidate={};autoCandidatePending=false;nvRemove("auto-cand23");autoBest={};
  autoBest.magic=POSTURE_MAGIC;autoBest.signature=postureContext();autoBest.testedLift=extra.height;
  if(postureUsable())autoBest=posture;
  else for(int l=0;l<4;l++)autoBest.stand[l]=constrain(bodySupport,10,70);
  for(int l=0;l<4;l++){autoBest.lift[l]=min(15,int(extra.height));autoCaps[l]=extra.height;autoLegValid[l]=autoRepairs[l]=0;autoLegScores[l]=-1;}
  autoSafe=autoBest;autoRound=autoIndex=autoLeg=autoCompleted=autoRepeat=0;autoGoal=min(15,int(extra.height));
  autoBestScore=1e6f;autoValidationSum=0;autoRepairMode=false;
 }
 joystickSeq++;haltMotion();if(!prepareAutoServos()){stopAll();respond(409,"Confira os limites e os oito sinais PWM.");return true;}
 autoRunning=true;autoPaused=false;autoBlocked=false;alertMessage="";saveAutoCheckpoint(true);prepareAutoTrial();
 if(op=="auto_resume"){autoStep=-2;autoSent=false;}
 dumpConfiguration(op=="auto_start"?"inicio de ajuste":"retomada de ajuste");
 respond(200,"Ajuste progressivo iniciado. Teto solicitado preservado; altura efetiva sera procurada por pata.");return true;
}

// Um controlador por vez; outros navegadores podem observar e usar Parar.
char controlId[17]={};
uint32_t httpStates=0,httpCommands=0,httpMaxMs=0,loopMaxMs=0,httpLastAt=0,httpIdleClosed=0;
uint32_t httpIdleAt=0;int httpIdleFd=-1;
struct WiFiDiagEvent {bool joined;int aid,reason;};
WiFiDiagEvent wifiEvents[8]={};uint8_t wifiEventHead=0,wifiEventTail=0;
portMUX_TYPE wifiEventMux=portMUX_INITIALIZER_UNLOCKED;
void queueWiFiDiagnostic(bool joined,int aid,int reason) {
 portENTER_CRITICAL(&wifiEventMux);
 uint8_t next=(wifiEventHead+1)%8;
 if(next!=wifiEventTail){wifiEvents[wifiEventHead]={joined,aid,reason};wifiEventHead=next;}
 portEXIT_CRITICAL(&wifiEventMux);
}
void wifiStationLeft(WiFiEvent_t event,WiFiEventInfo_t info) {
 (void)event;int reason=-1;
#if ESP_ARDUINO_VERSION_MAJOR >= 3
 reason=info.wifi_ap_stadisconnected.reason;
#endif
 queueWiFiDiagnostic(false,info.wifi_ap_stadisconnected.aid,reason);
}
void drainWiFiDiagnostics() {
 for(int n=0;n<8;n++) {
  WiFiDiagEvent e={};bool found=false;
  portENTER_CRITICAL(&wifiEventMux);
  if(wifiEventTail!=wifiEventHead){e=wifiEvents[wifiEventTail];wifiEventTail=(wifiEventTail+1)%8;found=true;}
  portEXIT_CRITICAL(&wifiEventMux);if(!found)break;
  logPrintf("WiFi evento=%s aid=%d motivo=%d clientes=%d idadeHTTP=%lu ms heap=%lu",e.joined?"ENTROU":"SAIU",e.aid,e.reason,WiFi.softAPgetStationNum(),(unsigned long)(millis()-httpLastAt),(unsigned long)ESP.getFreeHeap());
 }
}
bool validClientId(const String &id) {
 if(id.length()<8||id.length()>16)return false;
 for(unsigned int i=0;i<id.length();i++)if(!((id[i]>='0'&&id[i]<='9')||(id[i]>='a'&&id[i]<='f')))return false;
 return true;
}
bool controlBusy() {
 if(roam39||parking39)return true;
 if(navTask||playing28||manual28)return true;
 if(autoRunning||training||autoRecovering||motionMode||calibrating||explore>=0)return true;
 for(int i=0;i<8;i++)if(cycling[i]||(enabled[i]&&pos[i]!=target[i]))return true;
 return false;
}
bool isController(){String id=server.arg("cid");return validClientId(id)&&id==controlId;}
void touchController() {
 httpLastAt=millis();
 if(!controlId[0]||isController())lastContact=millis();
}
bool acceptCommandClient(const String &op) {
 String id=server.arg("cid");
 bool emergency=op=="stop"||op=="halt"||op=="zero_all"||op=="auto_pause"||op=="learn_pause"||op=="learn_stop";
 if(emergency){lastContact=millis();controlId[0]=0;return true;}
 if(!validClientId(id)){respond(409,"Recarregue a pagina v24 para identificar o controlador.");return false;}
 if(op=="diag_visibility"){httpLastAt=millis();return true;}
 if(controlId[0]&&id!=controlId&&controlBusy()){respond(409,"Outro navegador controla o robo. Use Parar para liberar e depois assuma o controle.");return false;}
 if(id!=controlId) {snprintf(controlId,sizeof(controlId),"%s",id.c_str());logPrintf("Controlador=%s IP=%s",controlId,server.client().remoteIP().toString().c_str());}
 lastContact=httpLastAt=millis();return true;
}
void closeHTTPHeaders(){server.sendHeader("Cache-Control","no-store");server.sendHeader("Connection","close");}
void health() {
 touchController();closeHTTPHeaders();String body="{\"version\":43,\"boot\":\""+String(logBootId)+"\",\"uptime\":"+String(millis()/1000)+",\"heap\":"+String(ESP.getFreeHeap())+"}";
 server.send(200,"application/json",body);
}
void guardIdleHTTP() {
 auto &client=server.client();
 if(!client||!client.connected()||client.available()){httpIdleAt=0;httpIdleFd=-1;return;}
 int fd=client.fd();uint32_t now=millis();
 if(fd!=httpIdleFd||!httpIdleAt){httpIdleFd=fd;httpIdleAt=now;return;}
 if((uint32_t)(now-httpIdleAt)>400) {
  client.stop();httpIdleClosed++;httpIdleAt=0;httpIdleFd=-1;
  logPrintf("HTTP: conexao sem dados fechada apos 400 ms; total=%lu clientesWiFi=%d",(unsigned long)httpIdleClosed,WiFi.softAPgetStationNum());
 }
}
void dumpConfiguration(const char* reason) {
 noteNvsStats();
 logPrintf("CONFIG v43 %s | build %s %s | boot=%s assinatura=%08lX",reason,__DATE__,__TIME__,logBootId,(unsigned long)postureContext());
 logPrintf("Movimentos: padrao=%s escalaPasso=%d escalaElevacao=%d escalaGiro=%d escalaGestos=%d | motor24",patternName(),motionOptions.strideScale,motionOptions.liftScale,motionOptions.turnScale,motionOptions.gestureScale);
 logPrintf("Solicitado: apoio=%d%% levantamento=%d%% amplitude=%d%% velocidade=%d/100 pausa=%dms orientacao=%d inversoes=0x%02X perfil=%d",bodySupport,extra.height,amplitude,speedStep,extra.pause,extra.orientation,invertedMask,postureUsable());
 for(int i=0;i<8;i++)logPrintf("S%d GPIO%d %s | min=%ld zero=%ld max=%ld us invertido=%d atual=%d alvo=%d sinal=%d",i+1,PINS[i],NAMES[i],(long)cfg.servo[i].low,(long)cfg.servo[i].zero,(long)cfg.servo[i].high,(invertedMask>>i)&1,pos[i],target[i],enabled[i]);
 logPrintf("MPU id=0x%02X addr=0x%02X fresco=%d calibrado=%d refR=%.3f refP=%.3f biasXYZ=[%.3f,%.3f,%.3f] taxa=%.2f g=%.3f",imuIdentity,imuAddr,imuFresh,extra.calibrated,extra.rollZero,extra.pitchZero,extra.biasX,extra.biasY,biasZ,angularRate,accelMagnitude);
 logPrintf("NVS utilizaveis=%lu (livres incluem reserva de pagina)",(unsigned long)nvsAvailable);
 logPrintf("NVS: livres=%lu usadas=%lu total=%lu erro=%s chave=%s ultimoSave=%lu ms | HTTP estados=%lu comandos=%lu max=%lu ms controlador=%s",(unsigned long)nvsFree,(unsigned long)nvsUsed,(unsigned long)nvsTotal,esp_err_to_name(nvsLastError),nvsLastKey,(unsigned long)nvsSavedAt,(unsigned long)httpStates,(unsigned long)httpCommands,(unsigned long)httpMaxMs,controlId);
 if(postureUsable())logPrintf("Perfil aplicado: apoio [%ld,%ld,%ld,%ld] elevacao [%ld,%ld,%ld,%ld] teto=%ld%%",(long)posture.stand[0],(long)posture.stand[1],(long)posture.stand[2],(long)posture.stand[3],(long)posture.lift[0],(long)posture.lift[1],(long)posture.lift[2],(long)posture.lift[3],(long)posture.testedLift);
}
void inventoryNvs() {
 noteNvsStats();
 logPrintf("INVENTARIO NVS inicio: disponiveis=%lu livresComReserva=%lu usadas=%lu total=%lu; somente nomes, tipos e tamanhos",(unsigned long)nvsAvailable,(unsigned long)nvsFree,(unsigned long)nvsUsed,(unsigned long)nvsTotal);
 int count=0;
#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5,0,0)
 nvs_iterator_t it=nullptr;esp_err_t err=nvs_entry_find("nvs",nullptr,NVS_TYPE_ANY,&it);
 while(err==ESP_OK&&it&&count<64) {
#else
 nvs_iterator_t it=nvs_entry_find("nvs",nullptr,NVS_TYPE_ANY);
 while(it&&count<64) {
#endif
  nvs_entry_info_t info={};nvs_entry_info(it,&info);size_t bytes=0;
  if(info.type==NVS_TYPE_BLOB||info.type==NVS_TYPE_STR) {
   nvs_handle_t handle=0;
   if(nvs_open(info.namespace_name,NVS_READONLY,&handle)==ESP_OK) {
    if(info.type==NVS_TYPE_BLOB)nvs_get_blob(handle,info.key,nullptr,&bytes);
    else nvs_get_str(handle,info.key,nullptr,&bytes);
    nvs_close(handle);
   }
  } else bytes=uint8_t(info.type)&0x0F;
  logPrintf("NVS item ns=%s chave=%s tipo=0x%02X bytes=%u",info.namespace_name,info.key,unsigned(info.type),unsigned(bytes));count++;
#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5,0,0)
  err=nvs_entry_next(&it);
#else
  it=nvs_entry_next(it);
#endif
 }
 bool truncated=it!=nullptr;nvs_release_iterator(it);
 logPrintf("INVENTARIO NVS fim: %d registros%s; nenhum valor ou senha exibido; nada apagado",count,truncated?" (limite de 64)":"");
}
bool diagnosticCommand(const String &op) {
 if(op=="diag_memory") {
  if(controlBusy()){respond(409,"Pare o robo e aguarde antes do inventario da memoria.");return true;}
  inventoryNvs();respond(200,"Inventario registrado no Log; nenhum dado foi apagado.");return true;
 }
 if(op=="diag_snapshot"){dumpConfiguration("solicitado pelo usuario");respond(200,"Configuracao completa registrada no Log.");return true;}
 if(op=="diag_save") {
  nvsRetryAt=0;
  bool ok=true;
  if(autoCandidatePending)ok=persistAutoCandidate();
  else if(autoCheckpoint.magic==JOB_MAGIC)saveAutoCheckpoint(true);
  if(gaitCandidatePending&&validCandidate(gaitCandidate)){gaitCandidatePending=nvPutBytes("gait-cand23",&gaitCandidate,sizeof(gaitCandidate))!=sizeof(gaitCandidate);ok=ok&&!gaitCandidatePending;}
  ok=ok&&((training||autoRunning||autoRecovering)?!autoCheckpointPending:saveSettings());
  respond(ok?200:500,ok?"Gravacao concluida ou dados ja identicos.":"Falha de gravacao. Veja NVS FALHA e o espaco disponivel.");return true;
 }
 if(op=="diag_cleanup") {
  if(controlBusy()){respond(409,"Pause o robo e aguarde quatro apoios antes de limpar testes antigos.");return true;}
  // Somente temporarios da v22: nunca limites, zeros, sentidos ou perfil aplicado.
  const char* keys[]={"auto-job22","auto-cand22","train-job22","gait-cand22"};
  for(const char* key:keys)if(prefs.isKey(key)){size_t size=prefs.getBytesLength(key);bool ok=nvRemove(key);logPrintf("Limpeza temporario obsoleto %s bytes=%u resultado=%d",key,unsigned(size),ok);}
  noteNvsStats();nvsRetryAt=0;respond(200,"Somente testes temporarios da v22 removidos; calibracoes preservadas.");return true;
 }
 if(op=="diag_visibility") {
  int visible;if(!integerArg("delta",visible)||(visible!=0&&visible!=1)){respond(400,"Visibilidade invalida.");return true;}
  bool own=isController();logPrintf("Navegador cid=%s visivel=%d controlador=%d",server.arg("cid").c_str(),visible,own);
  if(!visible&&own) {
   pauseAuto("Pagina do controlador oculta ou tela bloqueada; retome quando voltar.");pauseTraining("Pagina do controlador oculta; progresso preservado.");
   if(motionMode)haltMotion();
  }
  respond(200,"Visibilidade registrada.");return true;
 }
 return false;
}
void checkControlLease(uint32_t now) {
 if(parking39||low39||localUntil40)return;
 uint32_t lease=(autoRunning||training||autoRecovering)?12000:5000;
 if((uint32_t)(now-lastContact)<=lease)return;
 if(autoRunning||training)logPrintf("Lease do controlador expirou: idade=%lu limite=%lu ms cid=%s HTTP=%lu ms",(unsigned long)(now-lastContact),(unsigned long)lease,controlId,(unsigned long)(now-httpLastAt));
 pauseAuto("Controlador sem consultas por 12 s. Base sera restaurada quando seguro; retome manualmente.");
 pauseTraining("Controlador sem consultas; progresso preservado. Retome manualmente.");calibrating=false;
 if(soundId!=7&&soundId<10&&int32_t(localAudio42-now)<=0)stopSound(); // Reações locais funcionam sem navegador.
 if(motionMode){haltMotion();logLine("Movimento parado por perda de consultas do controlador.");}
 for(int i=0;i<8;i++)if(cycling[i]){cycling[i]=false;target[i]=pos[i];}
 if(!autoRecovering)controlId[0]=0;
}

// v24: cada par diagonal e levantado antes de avancar. Os outros dois pes
// fazem o trecho de apoio ao mesmo tempo. Nao presume contato medido.
bool diagonalPattern(){return true;}
bool locomotionMode(){return motionMode>=1&&motionMode<=4;}
int gaitCyclePhases(){return 8;}
const char* patternName(){return "Diagonal";}
uint32_t locomotionKey() {
 uint32_t h=postureKey();h=hashBytes(h,&motionOptions.pattern,sizeof(motionOptions.pattern));
 const int engine=24;h=hashBytes(h,&engine,sizeof(engine));
 if(diagonalPattern()){h=hashBytes(h,&motionOptions.strideScale,sizeof(int32_t));h=hashBytes(h,&motionOptions.liftScale,sizeof(int32_t));}
 return h;
}
int walkDirection(int leg) {
 if(joystickActive&&locomotionMode())return joystickSide(leg)<0?-1:1;
 if(motionMode==2)return -1;
 bool left=leg==0||leg==2;
 if(motionMode==3)return left?-1:1;
 if(motionMode==4)return left?1:-1;
 return 1;
}
bool learnedActive(){return useLearned&&hasLearnedGait()&&!training&&(motionMode==1||motionMode==2);}
GaitShape activeShape() {
 if(training)return trialShape;
 if(gaitCandidateActive&&validCandidate(gaitCandidate))return gaitCandidate.shape;
 if(learnedActive())return learned.shape;
 return defaultShape(amplitude,extra.height,walkTrim);
}
bool headingActive() {
 return navTask!=3&&(!joystickActive||abs(joystickX)<8)&&headingEnabled&&(training||learnedActive()||gaitCandidateActive||navTask==0||navTask==2||navTask==4||navTask==5)&&(motionMode==1||motionMode==2)&&imuFresh&&extra.calibrated&&yawCalibrated&&!calibrating;
}
float deadband(float value,float band) {return value>band?value-band:value< -band?value+band:0;}
void updateHeading() {
 if(!headingActive()){headingTrim=headingGoal=0;return;}
 float correction=0.9f*deadband(yawAngle,1.5f)+0.55f*deadband(filteredYawRate,0.8f);
 headingGoal=constrain(correction*headingSign*(motionMode==2?-1:1),-20.0f,20.0f);
 if(!training&&!learnedActive()&&!gaitCandidateActive)headingGoal=constrain(headingGoal,-5.f,5.f);
 headingTrim+=0.08f*(headingGoal-headingTrim);
}
int legAmplitude(int leg,int amp) {
 if(joystickActive&&locomotionMode()) {
  float scale=motionMode==3||motionMode==4?motionOptions.turnScale/100.0f:motionOptions.strideScale/100.0f;
  if(motionMode==3||motionMode==4)return max(1,int(lroundf(amp*scale)));
  GaitShape g=activeShape();float trim=constrain(float(g.trim)+(headingActive()?headingTrim:0),-45.0f,45.0f);
  if(g.order)scale*=1.0f+((leg<2)==(g.order==1)?0.10f:-0.10f);
  float side=(leg==0||leg==2)?trim:-trim;
  return constrain(int(lroundf(amp*scale*fabs(joystickSide(leg))*g.stride[leg]/100.0f*(1+side/100.0f))),0,100);
 }
 if(motionMode!=1&&motionMode!=2)return max(1,int(amp*motionOptions.turnScale/100));
 GaitShape g=activeShape();
 float trim=constrain(float(g.trim)+(headingActive()?headingTrim:0),-45.0f,45.0f);
 float scale=1.0f+((leg==0||leg==2)?trim:-trim)/100.0f;
 if(diagonalPattern()) {
  scale*=motionOptions.strideScale/100.0f;
  // Ordem 1/2 redistribui o curso entre frente e traseira, sem mudar pausas.
  if(g.order)scale*=1.0f+((leg<2)==(g.order==1)?0.10f:-0.10f);
 }
 return constrain(int(lroundf(amp*g.stride[leg]*scale/100.0f)),1,100);
}
int legHeight(int leg) {
 GaitShape g=activeShape();int h=constrain((g.height*g.lift[leg]+50)/100,5,100);
 if(diagonalPattern()&&(locomotionMode()||motionMode==10||motionMode==11||training||motionMode==0))h=max(1,int((h*motionOptions.liftScale+50)/100));
 return postureUsable()?min(h,int(posture.lift[leg])):h;
}
int swingLeg(){return motionPhase/4%2?1:0;}
uint8_t suspendedPaws() {
 if(locomotionPreparing>=0)return 0;
 if(locomotionMode()) {
  int stage=motionPhase%gaitStageCount();
  if(diagonalPattern())return stage<2?(motionPhase/4%2?0x06:0x09):0;
  return 0;
 }
 if(motionMode==10||motionMode==11)return motionPhase%4<2?(motionPhase/4%2?0x06:0x09):0;
 return 0;
}
int walkingSupport(int leg){return diagonalPattern()&&(locomotionMode()||motionMode==10||motionMode==11)?constrain(supportPosition(leg),10,90):supportPosition(leg);}
int swingHeight(int leg) {
 int support=walkingSupport(leg);int v=support-(support+100)*legHeight(leg)/100;
 return postureUsable()?constrain(v,-90,90):v;
}
int commonHipTravel() {
 int span=HARD_MAX-HARD_MIN;
 for(int l=0;l<4;l++) {
  int i=2*l,center=semanticPosition(i,hipPosition(l));
  span=min(span,min(abs(endpoint(i,true)-center),abs(endpoint(i,false)-center)));
 }
 return max(0,span);
}
void gaitHip(int leg,int offset) {
 if(!diagonalPattern()){pose(leg*2,hipPosition(leg)+offset);return;}
 // Igual excursao PWM nos quatro quadris, apesar de limites assimetricos.
 // E uma aproximacao angular; nao mede trajetoria cartesiana do pe.
 int i=leg*2,center=semanticPosition(i,hipPosition(leg));
 int sign=endpoint(i,true)>=cfg.servo[i].zero?1:-1;
 target[i]=constrain(center+sign*commonHipTravel()*constrain(offset,-100,100)/100,int(cfg.servo[i].low),int(cfg.servo[i].high));
}
void beginMotionSegment() {
 segmentTravel=segmentProgress=0;
 for(int i=0;i<8;i++){segmentStart[i]=pos[i];segmentTravel=max(segmentTravel,abs(target[i]-pos[i]));}
}
bool coordinatedMotion(){return motionMode>0&&motionMode!=8&&!autoRunning&&!autoRecovering;}
void advanceCoordinatedMotion() {
 if(!segmentTravel)return;
 int step=servoMotionStep(0);
 if(joystickActive&&locomotionMode()) {
  joystickRemainder+=speedStep*joystickPower;
  step=joystickRemainder/100;joystickRemainder%=100;
 }
 segmentProgress=min(segmentTravel,segmentProgress+step);
 for(int i=0;i<8;i++)if(enabled[i]) {
  int next=segmentStart[i]+int(int32_t(target[i]-segmentStart[i])*segmentProgress/segmentTravel);
  next=constrain(next,int(cfg.servo[i].low),int(cfg.servo[i].high));
  if(next!=pos[i]){pos[i]=next;pulse(i,pos[i]);}
 }
}
void baseGesturePose() {
 for(int l=0;l<4;l++){pose(2*l,hipPosition(l));pose(2*l+1,constrain(supportPosition(l),10,90));}
}
void wavePose(int hand,int stage,int extent){
 // Low stance. Transfer load before lift and retain brace through landing.
 bool paw=motionMode==18||motionMode==19;
 int travel=constrain(extent*(paw?52:25)/100,0,42);
 int swing=paw?travel:(stage==4?-travel:travel);
 baseGesturePose();
 if(stage<1||stage>6)return;
 for(int l=0;l<4;l++){
  int base=constrain(supportPosition(l),10,90);
  if(l!=hand){
   int brace=constrain(rotationBrace(hand,l),-10,10);
   pose(2*l,constrain(hipPosition(l)+brace,-90,90));
   int lean=l==(hand^1)?-4:(l==(hand^2)?-2:0);
   pose(2*l+1,constrain(base+lean+constrain(supportBrace(hand,l),-6,0),5,base));
  }else{
   int rise=min(extent*3/5,45);
   if(postureUsable())rise=min(rise,int(posture.lift[hand]));
   if(stage>=2&&stage<=5)pose(2*l+1,constrain(base-(base+100)*rise/100,-70,base));
   if(stage>=3)pose(2*l,constrain(hipPosition(l)+swing,-95,95));
  }
 }
}
void motionFrame() {
 phaseWaiting=false;
 if(joystickActive&&locomotionMode()&&motionPhase%4==0){joyFrameX=joystickX;joyFrameY=joystickY;}
 GaitShape gait=activeShape();int a=(training||learnedActive()||gaitCandidateActive)?gait.amp:amplitude;
 int gesture=max(1,int(a*motionOptions.gestureScale/100));
 if((locomotionMode()||motionMode==10||motionMode==11)&&locomotionPreparing>=0) {
  for(int l=0;l<4;l++) {
   pose(2*l+1,walkingSupport(l));
   if(locomotionPreparing==1){
    if(motionMode==10||motionMode==11)gaitHip(l,l<2?26:-26);
    else pose(2*l,hipPosition(l));
   }
  }
 } else if(locomotionMode()&&diagonalPattern()) {
  int stage=motionPhase%4;uint8_t pair=motionPhase/4%2?0x06:0x09;
  if(stage==1)for(int l=0;l<4;l++) {
   int stride=legAmplitude(l,a),front=stride?constrain(stride*gait.swing/100,1,100):0;
   gaitRotation[l]=walkDirection(l)*((pair&(1U<<l))?front:-stride);
  }
  for(int l=0;l<4;l++) {
   gaitHip(l,gaitRotation[l]);
   pose(2*l+1,(stage<2&&(pair&(1U<<l)))?swingHeight(l):walkingSupport(l));
  }
 } else if(motionMode==10||motionMode==11) {
  // Lateral por arcos opostos na frente/traseira, com pares diagonais.
  // Aproximacao de dois eixos por pata, dependente da montagem.
  int stage=motionPhase%4,side=motionMode==10?1:-1;
  uint8_t pair=motionPhase/4%2?0x06:0x09;
  if(stage==1)for(int l=0;l<4;l++) {
   // Frente e traseira fazem arcos opostos. Corrigir apenas o giro residual.
   // Com os quadris abertos, a pata do lado de destino se estende.
   // No lado oposto, o pé recolhe. Os pares se alternam a cada meio ciclo.
   int direction=(l<2?-1:1)*(l%2?-1:1)*side;
   int travel=constrain(int(a*motionOptions.strideScale/100),1,48);
   float err=(imuFresh&&extra.calibrated&&yawCalibrated&&headingEnabled)?deadband(yawAngle,2.f)*headingSign:0;
   int trim=constrain(int(lroundf(err*.6f)),-travel/3,travel/3);
   int push=direction*travel+((l%2)?-trim:trim);
   gaitRotation[l]=constrain((pair&(1U<<l))?push:-push,-100,100);
  }
  for(int l=0;l<4;l++) {
   gaitHip(l,(l<2?26:-26)+gaitRotation[l]);
   pose(2*l+1,stage<2&&(pair&(1U<<l))?swingHeight(l):constrain(supportPosition(l),10,90));
  }
 } else if(motionMode==12||motionMode==13||motionMode==23) {
  int hand=motionMode==12?0:motionMode==13?1:motionPhase<8?0:1;
  if(motionMode==23&&motionPhase>=16)baseGesturePose();
  else wavePose(hand,motionMode==23?motionPhase%8:motionPhase,gesture);
 } else if(motionMode==18||motionMode==19) {
  wavePose(motionMode==18?0:1,motionPhase,gesture);
 } else if(motionMode==20) {
  baseGesturePose();
  if(motionPhase>=1) {
   pose(4,-gesture);pose(5,-gesture);pose(6,-gesture);pose(7,-gesture);
   pose(0,0);pose(2,0);
   if(motionPhase>=2){pose(1,motionPhase%2?gesture:-gesture);pose(3,motionPhase%2?gesture:-gesture);}
  }
 } else if(motionMode==22||motionMode==25) {
  baseGesturePose();float angle=motionPhase*0.7853981634f;
  int depth=motionMode==25?max(1,gesture/8):max(1,gesture/4);
  for(int l=0;l<4;l++) {
   float delta=motionMode==25?sinf(angle)*depth:(sinf(angle)*(l<2?1:-1)+cosf(angle)*((l==0||l==2)?1:-1))*depth;
   int margin=min(40,motionMode==25?depth:depth*2);
   int center=constrain(supportPosition(l),10+margin,90-margin);
   pose(2*l+1,constrain(center+int(lroundf(delta)),10,90));
  }
 } else if(motionMode==24) {
  baseGesturePose();
  if(motionPhase%2)for(int l=0;l<4;l++)pose(2*l+1,-min(squatDepth,gesture));
 } else if(motionMode==GAIT_STAND&&demo42&&motionPhase<3){
  baseGesturePose();
  int sign=demo42==3?(motionPhase==1?-1:1):demo42;
  for(int l=0;l<4;l++){
   bool down=(l%2)==(sign>0?1:0);
   if(demo42==3){if(down)pose(2*l+1,max(0,supportPosition(l)-10));}
   else pose(2*l+1,constrain(supportPosition(l)+(down?-14:6),0,100));
  }
 } else if(motionMode==GAIT_STAND)baseGesturePose();
 else if(motionMode==5) {
  baseGesturePose();int sign=motionPhase%2?-1:1;
  for(int l=0;l<4;l++){pose(l*2,hipPosition(l)+((l==0||l==2)?sign:-sign)*gesture/2);pose(l*2+1,constrain(supportPosition(l)+((l==0||l==3)?sign:-sign)*gesture/3,10,90));}
 } else if(motionMode>=14&&motionMode<=17) {
  baseGesturePose();
  int last=motionMode==17?6:4;
  if(motionPhase<last) {
   if(motionMode==14&&motionPhase<3){pose(1,-gesture);pose(3,-gesture);pose(5,constrain(supportPosition(2),10,90));pose(7,constrain(supportPosition(3),10,90));}
   if(motionMode==15)for(int l=0;l<4;l++)pose(2*l+1,(l<2)==(motionPhase<2)?-gesture/2:constrain(supportPosition(l),10,90));
   if(motionMode==16){int sign=motionPhase%2?1:-1;for(int l=0;l<4;l++)pose(l*2+1,constrain(supportPosition(l)+(l<2?1:-1)*sign*gesture/5,10,90));}
   if(motionMode==17){int sign=motionPhase%2?1:-1;for(int l=0;l<4;l++)pose(l*2,hipPosition(l)+(l<2?sign:-sign)*gesture/2);}
  }
 } else if(motionMode==8) {
  int jumpAmplitude=min(a,60);
  for(int l=0;l<4;l++) {
   bool front=l<2;int rotation=0,vertical=0;
   if(motionPhase==0)vertical=jumpAmplitude/2;
   else if(motionPhase==1){rotation=front?0:-jumpAmplitude/2;vertical=front?jumpAmplitude:jumpAmplitude/3;}
   else if(motionPhase==2){rotation=front?0:-jumpAmplitude/3;vertical=front?-jumpAmplitude:-jumpAmplitude/2;}
   else if(motionPhase==3){rotation=front?0:-jumpAmplitude/3;vertical=-jumpAmplitude/3;}
   pose(l*2,rotation);pose(l*2+1,vertical);
  }
 } else for(int l=0;l<4;l++){pose(2*l,0);pose(2*l+1,motionMode==6?-squatDepth:motionMode==7?100:0);}
 beginMotionSegment();
 if(locomotionMode()&&(training||gaitCandidateActive||motionPhase%gaitStageCount()==0)) {
  logPrintf("Marcha %s modo=%d fase=%d preparo=%d suspensas=0x%X vel=%d cursoR=%dus giro=%d%% lift[%d,%d,%d,%d]",patternName(),motionMode,motionPhase,locomotionPreparing,suspendedPaws(),speedStep,commonHipTravel(),motionOptions.turnScale,legHeight(0),legHeight(1),legHeight(2),legHeight(3));
  printPoseDiagnostics("marcha v24");
 }
}
int servoMotionStep(int i) {
 if(motionMode==12||motionMode==13||motionMode==18||motionMode==19||motionMode==23||motionMode==GAIT_STAND)return min(speedStep,18);
 if(parking39)return 12;
 if(autoRunning||autoRecovering)return min(speedStep,8);
 if(training&&trainStage!=1)return min(speedStep,10);
 if(joystickActive&&locomotionMode())return max(1,(speedStep*joystickPower+99)/100);
 if(motionMode!=8)return speedStep;
 if(motionPhase==2)return i<4?min(speedStep*3,60):min(speedStep*2,40);
 if(motionPhase>=3)return min(speedStep,8);
 return min(speedStep,12);
}
void beginNative31(int mode) {
 if(mode==5)dance42=millis();
 navAligned=false;
 motionMode=mode;motionPhase=0;autoSuspendedMask=0;
 locomotionPreparing=(locomotionMode()||mode==10||mode==11)?0:-1;
 if(mode>=0&&mode<=MOTION_LAST)logPrintf("Movimento: %s (%d) | padrao=%s",MOTIONS[mode],mode,patternName());
 if(mode==1||mode==2||mode==10||mode==11){yawAngle=0;filteredYawRate=0;headingTrim=headingGoal=0;}
 for(int l=0;l<4;l++)gaitRotation[l]=0;
 motionFrame();
 if(mode==16)playSound(1);
 else if(mode==12||mode==13||mode==18||mode==19||mode==23)playSound(0);
 else if(mode==5||mode==17||mode==22)playSound(5);
 else if(mode==14||mode==15)playSound(3);
}
void startMotion(int mode) {
 haltMotion();beginNative31(mode);
}
void updateMotion(uint32_t now) {
 if(motionMode==5&&int32_t(now-dance42)>=4000){
  stopSound();beginNative31(GAIT_STAND);return;
 }
 if(!motionMode||!servosSettled())return;
 if(!phaseWaiting){phaseWaiting=true;phaseReached=now;return;}
 bool walking=locomotionMode()||motionMode==10||motionMode==11;
 uint32_t hold=walking?extra.pause:120;
 if((locomotionMode()||motionMode==10||motionMode==11)&&locomotionPreparing>=0) {
  if((uint32_t)(now-phaseReached)<120)return;
  if(++locomotionPreparing>=2)locomotionPreparing=-1;
  motionFrame();return;
 }
 if(locomotionMode()) {
  int pause=training?basePause:extra.pause,stage=motionPhase%gaitStageCount();hold=pause;
  GaitShape g=activeShape();
  if(diagonalPattern()) {
   if(stage==0)hold=2*pause*g.liftShare/100;
   if(stage==2)hold=2*pause-2*pause*g.liftShare/100+40;
  } else {
   if(stage==1)hold=2*pause*g.liftShare/100;
   if(stage==3)hold=2*pause-2*pause*g.liftShare/100+200;
  }
 } else if(walking&&motionPhase%4==2)hold+=200;
 if(motionMode==8){const uint16_t h[5]={200,250,80,160,120};hold=h[constrain(motionPhase,0,4)];}
 if(motionMode==12||motionMode==13||motionMode==23)hold=motionPhase%8<3?200:160;
 if(motionMode==20)hold=220;
 if(motionMode==24)hold=400;
 if(motionMode==25)hold=220;
 if(joystickActive&&locomotionMode())hold=(hold*100+max(1,joystickPower)-1)/max(1,joystickPower);
 if((uint32_t)(now-phaseReached)<hold)return;
 if(motionMode==GAIT_STAND&&demo42){
  if(motionPhase<3){
   if(now-phaseReached<(demo42==3?240U:800U))return;
   motionPhase=demo42==3?motionPhase+1:3;motionFrame();return;
  }
  demo42=0;
 }
 if(motionMode==GAIT_STAND||motionMode==6||motionMode==7||motionMode==9||(motionMode==8&&motionPhase==4)){motionMode=0;return;}
 int last=motionMode==12||motionMode==13||motionMode==18||motionMode==19?7:motionMode==17?6:motionMode==23?16:4;
 if(((motionMode>=12&&motionMode<=19)||motionMode==23)&&motionPhase>=last){motionMode=0;return;}
 if(walking){navPhase(now);if(!motionMode)return;}
 motionPhase++;
 if(locomotionMode())motionPhase%=gaitCyclePhases();
 if(motionMode==10||motionMode==11)motionPhase%=8;
 if(training&&motionMode==1&&motionPhase==0)trainCycles++;
 if(gaitCandidateActive&&motionMode==1&&motionPhase==0)candidateCycles++;
 if(motionMode==5)motionPhase%=4;

 if(motionMode==20&&motionPhase>3)motionPhase=2;
 if(motionMode==22||motionMode==25)motionPhase%=8;
 if(motionMode==24)motionPhase%=2;
 motionFrame();
}


bool validCalibration(const Calibration &c) {
  return c.low >= HARD_MIN && c.high <= HARD_MAX &&
         c.low <= c.zero && c.zero <= c.high;
}
void pulse(int i, int us) {
  uint32_t duty = ((uint32_t)us * 16383UL + 10000UL) / 20000UL;
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(PINS[i], duty);
#else
  ledcWrite(i, duty);
#endif
}
void disableServo(int i) {
  if(motionMode)haltMotion();
  cycling[i] = false;
  if (enabled[i]) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
    ledcDetach(PINS[i]);
#else
    ledcDetachPin(PINS[i]);
#endif
  }
  pinMode(PINS[i], OUTPUT); digitalWrite(PINS[i], LOW);
  enabled[i] = false; target[i] = pos[i];
}
bool enableServo(int i) {
  if (enabled[i]) return true;
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  if (!ledcAttachChannel(PINS[i], 50, 14, i)) return false;
#else
  if (ledcSetup(i, 50, 14) == 0) return false;
  ledcAttachPin(PINS[i], i);
#endif
  // Reativa na ultima posicao comandada; nao mede a posicao fisica.
  target[i] = pos[i];
  enabled[i] = true; pulse(i, pos[i]); return true;
}
void stopAll() {
  haltMotion();
  explore = -1;
  for (int i=0;i<8;i++) disableServo(i);
}
void respond(int code, const String &s) {
 String op=server.arg("op");static uint32_t joyErrorAt=0;
 bool report=op!="joy"&&(op!="axis28"||code>=400);
 if(op=="joy"&&code>=400&&(!joyErrorAt||(uint32_t)(millis()-joyErrorAt)>2000)){joyErrorAt=millis();report=true;}
 if(report)logPrintf("Comando %s id=%s valor=%s | HTTP %d | %s",op.c_str(),server.arg("id").c_str(),server.arg("delta").c_str(),code,s.c_str());
 closeHTTPHeaders();
 server.send(code,"text/plain; charset=utf-8",s);
}
bool integerArg(const char *name, int &v) {
  if (!server.hasArg(name)) return false;
  String s=server.arg(name); if (!s.length() || s.length()>6) return false;
  unsigned int k = s[0]=='-' ? 1 : 0;
  if (k==s.length()) return false;
  for (;k<s.length();k++) if(s[k]<'0'||s[k]>'9') return false;
  v=s.toInt(); return true;
}
bool readI2C(uint8_t address,uint8_t reg,uint8_t* data,uint8_t count) {
 Wire.beginTransmission(address);Wire.write(reg);
 if(Wire.endTransmission(false)!=0)return false;
#if ESP_ARDUINO_VERSION_MAJOR >= 3
 size_t received=Wire.requestFrom((uint8_t)address,(size_t)count,true);
#else
 size_t received=Wire.requestFrom((uint16_t)address,(size_t)count,true);
#endif
 if(received!=(size_t)count){while(Wire.available())Wire.read();return false;}
 for(int i=0;i<count;i++)data[i]=Wire.read();return true;
}
bool writeI2C(uint8_t address,uint8_t reg,uint8_t value) {
 Wire.beginTransmission(address);Wire.write(reg);Wire.write(value);return Wire.endTransmission()==0;
}
void loadExtra() {
 if(storageOK && prefs.getBytesLength("sensors9")==sizeof(extra)) {
  ExtraSettings e;
  if(prefs.getBytes("sensors9",&e,sizeof(e))==sizeof(e) && e.magic==extra.magic &&
   e.height>=5&&e.height<=100&&e.pause>=80&&e.pause<=500&&e.orientation>=0&&e.orientation<4&&
   e.guard>=0&&e.guard<=1&&e.led>=0&&e.led<=1&&e.brightness>=0&&e.brightness<=100&&
   e.calibrated>=0&&e.calibrated<=1&&isfinite(e.rollZero)&&isfinite(e.pitchZero)&&
   isfinite(e.biasX)&&isfinite(e.biasY)&&fabs(e.rollZero)<35&&fabs(e.pitchZero)<35&&fabs(e.biasX)<20&&fabs(e.biasY)<20)extra=e;
 }
}
bool configureIMU(uint8_t address,uint8_t id) {
 if(!writeI2C(address,0x6B,0x80))return false;
 delay(150);
 if(!writeI2C(address,0x6B,1))return false;
 delay(100);
 const uint8_t regs[]={0x6C,0x1A,0x19,0x1B,0x1C};
 const uint8_t values[]={0,3,9,0,0};
 for(unsigned int i=0;i<sizeof(regs);i++)if(!writeI2C(address,regs[i],values[i]))return false;
 if(id==0x70&&!writeI2C(address,0x1D,3))return false; // Filtro accel do MPU6500.
 delay(50);
 const uint8_t checks[]={0x75,0x6B,0x6C,0x1A,0x19,0x1B,0x1C,0x1D};
 const uint8_t expected[]={id,1,0,3,9,0,0,3};
 for(unsigned int i=0;i<(id==0x70?8U:7U);i++) {
  uint8_t value=0;
  if(!readI2C(address,checks[i],&value,1)||value!=expected[i]) {
   logPrintf("MPU falha ao conferir reg 0x%02X: lido 0x%02X esperado 0x%02X\n",checks[i],value,expected[i]);return false;
  }
 }
 return true;
}
struct Optics29 {int profile,limit,signal,pre,finalPulse;} optics29={1,200,10,18,14};
const int budget29[]={33,100,200};
uint32_t good29=0,bad29=0,seen29=0;
int raw29=-1,filtered29=-1,history29[3];uint32_t count29=0;
bool validOptics29(){
 auto &o=optics29;
 return o.profile>=0&&o.profile<=2&&o.limit>=30&&o.limit<=400&&o.signal>=5&&o.signal<=100&&o.pre>=12&&o.pre<=18&&!(o.pre%2)&&o.finalPulse>=8&&o.finalPulse<=14&&!(o.finalPulse%2);
}
void clearTof29(){
 good29=bad29=count29=0;raw29=filtered29=distanceMM=-1;rangeAt=0;rangeFresh=false;rangeStatus=255;seen29=millis();
}
bool startTof29(){
 if(tofFound)tof.stopRangeContinuous();
 clearTof29();tofFound=false;
 Wire.beginTransmission(0x29);if(Wire.endTransmission()!=0)return false;
 auto &o=optics29;
 int ms=budget29[o.profile];
 bool ok=tof.begin(0x29,false,&Wire)&&
  tof.setLimitCheckEnable(VL53L0X_CHECKENABLE_RANGE_IGNORE_THRESHOLD,0)&&
  tof.setLimitCheckEnable(VL53L0X_CHECKENABLE_SIGNAL_RATE_FINAL_RANGE,1)&&
  tof.setLimitCheckValue(VL53L0X_CHECKENABLE_SIGNAL_RATE_FINAL_RANGE,FixPoint1616_t(o.signal*65536/100))&&
  tof.setLimitCheckValue(VL53L0X_CHECKENABLE_SIGMA_FINAL_RANGE,FixPoint1616_t((o.profile?60:18)*65536))&&
  tof.setVcselPulsePeriod(VL53L0X_VCSEL_PERIOD_PRE_RANGE,o.pre)&&
  tof.setVcselPulsePeriod(VL53L0X_VCSEL_PERIOD_FINAL_RANGE,o.finalPulse)&&
  tof.setMeasurementTimingBudgetMicroSeconds(ms*1000)&&tof.startRangeContinuous(ms+5);
 Wire.setTimeOut(25);tofFound=ok;seen29=millis();
 logPrintf("VL53L0X %dms max=%dcm sinal=%d/100 VCSEL=%d,%d ativo=%d",ms,o.limit,o.signal,o.pre,o.finalPulse,ok);
 return ok;
}
int lastMM40=0;
bool closing40=false;
uint32_t lastRange40=0;
void sample29(int mm,int status,uint32_t now){
 raw29=mm;rangeStatus=status;seen29=now;
 if(!status&&(mm<=0||mm>=8190))rangeStatus=250;
 if(!rangeStatus&&mm>10*optics29.limit)rangeStatus=251;
 if(rangeStatus==251){
  closing40=lastRange40&&now-lastRange40<500&&mm+20<lastMM40;
  lastMM40=mm;lastRange40=now;
 }
 if(rangeStatus){bad29++;rangeFresh=false;distanceMM=filtered29=-1;count29=0;return;}
 closing40=lastRange40&&now-lastRange40<500&&mm+20<lastMM40;
 lastMM40=mm;lastRange40=now;
 good29++;rangeAt=now;rangeFresh=true;distanceMM=mm;
 history29[count29%3]=mm;count29++;
 int a=history29[0],b=history29[1],c=history29[2];
 filtered29=count29<3?mm:a+b+c-min(a,min(b,c))-max(a,max(b,c));
}
void pollTof29(uint32_t now){
 if(!tofFound||now-tofTick<12)return;
 tofTick=now;
 if(tof.isRangeComplete()){
  VL53L0X_RangingMeasurementData_t data={};
  if(tof.Status||tof.getRangingMeasurement(&data)!=0||tof.clearInterruptMask()!=0)sample29(-1,252,now);
  else sample29(data.RangeMilliMeter,data.RangeStatus,now);
 }else if(now-seen29>600)sample29(-1,253,now);
}
void tofJson29(String &s){
 auto &o=optics29;
 s+=",\"tofAge43\":"+String(millis()-seen29);
 s+=",\"optics\":["+String(o.profile)+","+String(o.limit)+","+String(o.signal)+","+String(o.pre)+","+String(o.finalPulse)+","+String(raw29)+","+String(rangeFresh?filtered29:-1)+","+String(good29)+","+String(bad29)+"]";
}

void initSensors() {
 imuFound=false;imuIdentity=0;imuAddr=0;imuAt=0;imuFresh=false;
 bool busOK=Wire.begin(SDA_PIN,SCL_PIN,100000);Wire.setTimeOut(25);
 if(busOK)for(uint8_t address=0x68;address<=0x69;address++) {
  uint8_t id=0;
  if(!readI2C(address,0x75,&id,1)){logPrintf("MPU 0x%02X: sem leitura WHO_AM_I\n",address);continue;}
  logPrintf("MPU endereco 0x%02X | WHO_AM_I=0x%02X\n",address,id);
  imuIdentity=id;
  if(id!=0x68&&id!=0x70){logLine("MPU: ID nao suportado; inicializacao recusada.");continue;}
  uint8_t again=0;
  if(!readI2C(address,0x75,&again,1)||again!=id){logLine("MPU: identificacao instavel.");continue;}
  if(!configureIMU(address,id))continue;
  imuFound=true;imuAddr=address;
  int previousID=storageOK?prefs.getInt("imu-model",0x68):0x68;
  if(previousID!=id) {
   extra.calibrated=0;extra.rollZero=extra.pitchZero=extra.biasX=extra.biasY=0;biasZ=0;yawCalibrated=false;yawRate=yawAngle=0;
   sensorMessage="Modelo do MPU alterado: calibre o nivel com o corpo imovel e nivelado.";markDirty();
  }
  break;
 }
 if(!busOK)sensorMessage="Falha ao iniciar I2C SDA13/SCL2.";
 else if(!imuFound)sensorMessage="MPU sem inicializacao: confira endereco e WHO_AM_I no Monitor Serial.";
 // Sensor frontal independente; uma falha de MPU nao impede inicializar VL53.
 tofFound=false;
 if(storageOK&&prefs.getBytesLength("vl29")==sizeof(optics29)){
  prefs.getBytes("vl29",&optics29,sizeof(optics29));if(!validOptics29())optics29={1,200,10,18,14};
 }
 if(busOK)startTof29();
 Wire.setTimeOut(25);
 logPrintf("I2C SDA13 SCL2 | %s: %s | VL53L0X: %s\n",imuModel(),imuFound?"OK":"ausente/falha",tofFound?"OK":"ausente/falha");
 rgb.begin();rgb.clear();rgb.show();
}
uint32_t trainingContext() {
 uint32_t h=gaitContext();h=hashBytes(h,&speedStep,sizeof(speedStep));h=hashBytes(h,&extra.pause,sizeof(extra.pause));return h;
}
void saveTrainingCheckpoint() {
 trainCheckpoint={};trainCheckpoint.magic=TRAIN_MAGIC;trainCheckpoint.signature=trainingContext();
 trainCheckpoint.base=baseShape;trainCheckpoint.best=bestShape;trainCheckpoint.nextTrial=trial;
 trainCheckpoint.speed=baseSpeed;trainCheckpoint.pause=basePause;trainCheckpoint.step=searchStep;
 trainCheckpoint.hasBest=bestReady?1:0;trainCheckpoint.bestScore=bestScore;
 for(int i=0;i<TRIALS;i++){trainCheckpoint.scores[i]=scores[i];trainCheckpoint.feedback[i]=feedback[i];}
 if(storageOK&&nvPutBytes("train-job23",&trainCheckpoint,sizeof(trainCheckpoint))!=sizeof(trainCheckpoint))logLine("Aprendizado: progresso apenas em RAM; falha ao gravar.");
}
bool saveGaitCandidate() {
 if(!bestReady)return false;
 gaitCandidate={GAIT_MAGIC,gaitContext(),bestShape,bestScore};gaitCandidateTested=false;
 gaitCandidatePending=!storageOK||nvPutBytes("gait-cand23",&gaitCandidate,sizeof(gaitCandidate))!=sizeof(gaitCandidate);
 return !gaitCandidatePending;
}
void pauseTraining(const char* reason) {
 if(!training)return;
 uint8_t pausedMask=suspendedPaws();int pausedLeg=pausedMask?swingLeg():-1;
 training=false;trainingPaused=true;calibrating=false;extra.guard=restoreGuard;
 haltMotion();saveTrainingCheckpoint();saveGaitCandidate();
 if(postureUsable()){autoSuspendedLeg=pausedLeg;autoSuspendedMask=pausedMask;recoveryUseApplied=true;beginAutoRecovery(reason);recoveryUseApplied=false;}
 trainingMessage=reason;logPrintf("Aprendizado pausado: %s | repetir tentativa %d",reason,trial+1);markDirty();
}
void cancelTraining(const char* reason){pauseTraining(reason);}
// Mapa em cm, +X à direita, +Y para a frente, rumo horário.
enum NavTask { IDLE27, DRAW27, RECORD27, PLAY27, WALL27, TAPE27, LEFT27, RIGHT27 };

float mapX=0,mapY=0,mapH=0;
struct NavProfile {uint32_t key; float cm,left,right; int amp,height,speed;};
struct NavStore {uint32_t magic;NavProfile slot[6];uint32_t next;} navStore={};
struct NavEvent {uint32_t ms;int8_t x,y;int16_t angle;};
NavEvent events27[640];
int eventN=0,eventI=0,navHalf=0,navGoal=0,navPoint=0,navCount=0;
uint32_t navStart=0,navPing=0,navProgress=0,recordKey=0,tapeKey=0,navEpoch=1;
float navX[64],navY[64],navInitialH=0,navLastH=0,navBest=0;
bool navTurning=false,navRecorded=false;
const char *navMsg="Pronto";
int wallN=0,wallData[5],wallStart=0;
uint32_t wallSample=0,wallWait=0;
int navMin[8],navMax[8];
float wrap27(float a){return a-360.f*floorf((a+180.f)/360.f);}
uint32_t navKey(){
 uint32_t h=gaitContext();
 h=hashBytes(h,&speedStep,sizeof(speedStep));h=hashBytes(h,&extra.pause,sizeof(extra.pause));
 h=hashBytes(h,&motionOptions.turnScale,sizeof(motionOptions.turnScale));
 if(useLearned&&hasLearnedGait())h=hashBytes(h,&learned.shape,sizeof(learned.shape));
 return h?h:1;
}
int navSlot(){
 for(int i=0;i<6;i++)if(navStore.slot[i].key==navKey())return i;
 return -1;
}
int nearest36(){
 int i=navSlot();
 if(i>=0&&navStore.slot[i].cm>0)return i;
 int a=amplitude,h=extra.height,best=-1,score=INT_MAX;
 if(useLearned&&hasLearnedGait()){a=learned.shape.amp;h=learned.shape.height;}
 for(int k=0;k<6;k++){
  const auto &p=navStore.slot[k];if(!p.key||!(p.cm>0&&p.cm<=30))continue;
  int d=2*abs(a-p.amp)+abs(h-p.height)+abs(speedStep-p.speed);
  if(d<score){best=k;score=d;}
 }
 return best;
}
float navCm(){int i=nearest36();return i<0?4.f:navStore.slot[i].cm;}
void navSave(int field,float v){
 int i=navSlot();
 if(i<0){i=navStore.next++%6;navStore.slot[i]={navKey(),0,0,0};}
 auto &p=navStore.slot[i];
 p.amp=amplitude;p.height=extra.height;p.speed=speedStep;
 if(useLearned&&hasLearnedGait()){p.amp=learned.shape.amp;p.height=learned.shape.height;}
 if(!field)p.cm=v;else if(field==1)p.left=v;else p.right=v;
 navStore.magic=0x274D4150;
 bool ok=storageOK&&nvPutBytes("map27",&navStore,sizeof(navStore))==sizeof(navStore);
 navMsg=ok?"Medida salva nesta marcha":"Medida apenas em RAM. Confira a NVS";
 logPrintf("Mapa perfil %08lX cm/ciclo %.2f esquerda %.1f direita %.1f NVS=%d",(unsigned long)p.key,p.cm,p.left,p.right,ok);
}
void navReset(){
 mapX=mapY=mapH=0;navEpoch++;navAligned=false;
}
bool navIMU();
void navFinish(const char *why){
 if(!navTask)return;
 logPrintf("Mapa fim %d %s | meios ciclos %d X %.1f Y %.1f rumo %.1f",navTask,why,navHalf,mapX,mapY,mapH);
 int oldTask=navTask;
 navTask=0;navMsg=why;joystickSeq++;haltMotion();
 if((oldTask==PLAY27||oldTask==DRAW27)&&!gaitTiltLatched&&navIMU()&&fabsf(roll)<10&&fabsf(pitch)<10)
  for(int l=0;l<4;l++)pose(2*l+1,walkingSupport(l));
}
void navDrive(int x,int y,uint32_t now){
 int mode=y>0?1:y<0?2:x<0?3:x>0?4:0;
 if(!mode){if(motionMode)haltMotion();return;}
 if(motionMode!=mode)startMotion(mode);
 joystickActive=true;joystickAt=now;joystickDirection=mode;joystickX=x;joystickY=y;
 joystickPower=constrain(int(lroundf(hypotf(x,y))),1,100);
}
bool navIMU(){return imuFresh&&yawCalibrated&&extra.calibrated&&!calibrating;}
void navRecord(int x,int y,bool end){
 if(navTask!=RECORD27)return;
 if(!eventN&&!x&&!y)return;
 if(!eventN)navStart=millis();
 if(!end&&eventN&&events27[eventN-1].x==x&&events27[eventN-1].y==y)return;
 if(eventN>=639&&!end){navFinish("Memória de gravação cheia. Grave um trecho menor");return;}
 events27[eventN++]={millis()-navStart,(int8_t)x,(int8_t)y,(int16_t)lroundf(wrap27(mapH)*10)};
 if(end)navRecorded=eventN>=2&&events27[eventN-1].ms>=300;
}
// Uma transferência de apoio por par diagonal, duas por ciclo.
void navPhase(uint32_t now){
 if(!(locomotionMode()||motionMode==10||motionMode==11))return;
 if(motionPhase%4==2){
  float step=navCm();if(step<=0)step=4;
  float fwd=motionMode==1?1:motionMode==2?-1:0;
  if(joystickActive)fwd=(joystickSide(0)+joystickSide(1))*0.5f;
  float side=motionMode==10?-1:motionMode==11?1:0;
  float r=mapH*0.017453293f;
  mapX+=step*.5f*(sinf(r)*fwd+cosf(r)*side);
  mapY+=step*.5f*(cosf(r)*fwd-sinf(r)*side);
 }
 if(motionPhase%4!=3||!navTask)return;
 navHalf++;
 if(navTask<WALL27||navHalf<navGoal)return;
 haltMotion();
 for(int l=0;l<4;l++)logPrintf("Mapa pata %d excursao comandada rot %.1f vertical %.1f graus",l+1,(navMax[2*l]-navMin[2*l])*.09f,(navMax[2*l+1]-navMin[2*l+1])*.09f);
 if(navTask==WALL27){wallWait=now;wallN=0;wallSample=rangeAt;navMsg="Medindo distância final";return;}
 if(navTask==TAPE27){tapeKey=navKey();navFinish("Meça os 5 ciclos e informe a distância em cm");return;}
 int field=navTask==LEFT27?1:2;
 float turn=(mapH-navInitialH)*(field==1?-1:1)*2/navHalf;
 navFinish("Giro inválido. Confira sentido e MPU");
 if(turn>2&&turn<180)navSave(field,turn);
}
void navWall(uint32_t now){
 if(!rangeFresh||now-rangeAt>300||distanceMM>300||distanceMM<85){navFinish("Parede fora de alcance ou próxima demais");return;}
 if(fabsf(mapH-navInitialH)>8){navFinish("Desvio excessivo. Realinhe com a parede");return;}
 if(motionMode)return;
 if(now-wallWait>3500){navFinish("Sem leitura estável da parede");return;}
 if(now-wallWait<350||rangeAt==wallSample)return;
 wallSample=rangeAt;wallData[wallN++]=distanceMM;
 if(wallN<5)return;
 for(int i=1;i<5;i++)for(int j=i;j>0&&wallData[j]<wallData[j-1];j--){int t=wallData[j];wallData[j]=wallData[j-1];wallData[j-1]=t;}
 if(wallData[4]-wallData[0]>12){wallN=0;return;}
 if(!wallStart){
  wallStart=wallData[2];
  if(wallStart<240){navFinish("Comece entre 24 e 30 cm da parede");return;}
  navGoal=2;startMotion(1);navMsg="Medindo um ciclo";return;
 }
 float cm=(wallStart-wallData[2])/10.f;
 logPrintf("Parede inicio %d fim %d mm, avanco %.2f cm",wallStart,wallData[2],cm);
 navFinish("Avanço inconclusivo. Use a trena");
 if(cm>=1&&cm<=20)navSave(0,cm);
}
void navTick(uint32_t now){
 if(!navTask)return;
 if(now-navPing>2200||!controlId[0]){navFinish("Comunicação interrompida");return;}
 if(!navIMU()||gaitTiltLatched||fabsf(roll)>15||fabsf(pitch)>15){navFinish("Confira o MPU e a inclinação");return;}
 if(now-navStart>180000){navFinish("Tempo máximo de 3 minutos");return;}
 if(navTask>=WALL27){
  for(int i=0;i<8;i++){navMin[i]=min(navMin[i],pos[i]);navMax[i]=max(navMax[i],pos[i]);}
  if(navTask==WALL27)navWall(now);
  else if(!motionMode)navFinish("Teste interrompido");
  return;
 }
 if(navTask==RECORD27)return;
 if(navTask==PLAY27){
  uint32_t elapsed=now-navStart;
  while(eventI+1<eventN&&events27[eventI+1].ms<=elapsed)eventI++;
  if(eventI+1>=eventN){navFinish("Reprodução concluída");success28();return;}
  auto &a=events27[eventI];auto &b=events27[eventI+1];
  float t=float(elapsed-a.ms)/max(uint32_t(1),b.ms-a.ms);
  float error=wrap27(a.angle*.1f+wrap27((b.angle-a.angle)*.1f)*t-mapH);
  if(fabsf(error)>40){navFinish("Desvio de rumo na reprodução");return;}
  int x=a.x;
  if(headingEnabled&&a.y&&!a.x&&fabsf(error)>3){
   int adjust=constrain(int(lroundf(error*1.25f)), -14,14);
   x=(adjust<0?-1:1)*max(8,abs(adjust))*(a.y>0?1:-1);
  }
  navDrive(x,a.y,now);return;
 }
 float dx=0,dy=0,d=0;
 while(navPoint<navCount){
  dx=navX[navPoint]-mapX;dy=navY[navPoint]-mapY;d=hypotf(dx,dy);
  if(d>max(1.5f,navCm()*.55f))break;
  navPoint++;navBest=1e6;navProgress=now;
 }
 if(navPoint==navCount){navFinish("Fim do percurso estimado");success28();return;}
 float err=wrap27(atan2f(dx,dy)*57.29578f-mapH);
 if(fabsf(err)>38)navTurning=true;
 if(navTurning&&fabsf(err)<9){navTurning=false;navProgress=now;navBest=1e6;}
 if(navTurning){
  if(fabsf(mapH-navLastH)>2){navLastH=mapH;navProgress=now;}
  int i=navSlot();float g=i<0?0:err<0?navStore.slot[i].left:navStore.slot[i].right;
  int power=fabsf(err)<max(18.f,g*.65f)?50:100;
  navDrive(err<0?-power:power,0,now);
 }else{
  if(d<navBest-.5f){navBest=d;navProgress=now;}
  navDrive(constrain(int(err*1.4f),-48,48),100,now);
 }
 if(now-navProgress>15000)navFinish("Sem progresso estimado no trecho");
}


void sensorStop(const char* reason) {
 navFinish(reason);
 if(strcmp(alertMessage,reason)!=0)logPrintf("Protecao: %s | roll %.1f pitch %.1f giro %.1f | modo %d fase %d",reason,roll,pitch,yawAngle,motionMode,motionPhase);
 if(gaitCandidateActive)gaitCandidateTested=false;
 pauseAuto(reason);pauseTraining(reason);haltMotion();alertMessage=reason;
}
void protectGaitTilt(uint32_t now) {
 bool walking=(motionMode>=1&&motionMode<=4)||motionMode==10||motionMode==11||motionMode==GAIT_STAND;
 float tilt=max(fabs(roll),fabs(pitch));
 if(gaitTiltLatched&&imuFresh&&tilt>=28) {stopAll();return;}
 if(!extra.guard||!imuFresh||!extra.calibrated||calibrating){gaitLeanAt=0;return;}
 if(!walking){gaitLeanAt=0;return;}
 if(tilt>=28) {
  gaitTiltLatched=true;joystickSeq++;sensorStop("Inclinacao alta: sinais desligados. Reposicione o robo.");stopAll();return;
 }
 if(tilt<=12){gaitLeanAt=0;return;}
 if(!gaitLeanAt)gaitLeanAt=now;
 if((uint32_t)(now-gaitLeanAt)<120)return;
 uint8_t mask=suspendedPaws();
 gaitTiltLatched=true;joystickSeq++;sensorStop("Marcha pausada por inclinacao. Nivele o corpo e libere a marcha.");
 for(int l=0;l<4;l++)if(mask&(1U<<l))pose(l*2+1,supportPosition(l));
 logPrintf("Protecao: apoio comandado para mascara 0x%X; contato nao medido",mask);
}

// A aquisição é independente do navegador. Derivada filtrada do giroscópio.
float live31[16]={},lastG31[3]={},labYaw31=0;
bool deriv31=false,yawOK31=false;
struct Sample31 {uint32_t t;float v[16];};
Sample31 history31[16];
unsigned head31=0;
uint32_t sample31=0;
// v33. Detecção visual independente da marcha e das proteções.
// Quatro picos alternados no mesmo eixo. Bloqueia durante atividade dos servos.
namespace Shake33 {
struct Axis {uint32_t peak;int sign,count;float smooth;};
Axis axis[6]={};
float base[3]={};
uint32_t last=0,trigger=0,blocked=0;
bool ready=false,sick=false;
bool active(uint32_t now){
 if(sick&&now-trigger>=5000)sick=false;
 return sick;
}
void sample(uint32_t now,const float *v){
 bool moving=motionMode||training||autoRunning||autoRecovering||manual28||playing28||calibrating||navTask;
 for(int i=0;i<8;i++)if(cycling[i]||(enabled[i]&&pos[i]!=target[i]))moving=true;
 if(moving)blocked=now;
 if(!ready||now-last>100||moving||now-blocked<500||active(now)){
  for(int i=0;i<3;i++)base[i]=v[i];
  for(auto &a:axis)a={};
  ready=true;last=now;return;
 }
 float dt=float(now-last);last=now;
 for(int i=0;i<6;i++){
  auto &a=axis[i];float x=v[i];
  if(i<3){base[i]+=dt/(300.f+dt)*(x-base[i]);x-=base[i];}
  a.smooth+=dt/(22.f+dt)*(x-a.smooth);
  float threshold=i<3?0.28f:85.f;
  int sign=a.smooth>threshold?1:a.smooth<-threshold?-1:0;
  if(a.count&&now-a.peak>520){a.count=0;a.sign=0;}
  if(!sign||sign==a.sign||(a.count&&now-a.peak<95))continue;
  a.sign=sign;a.peak=now;
  if(++a.count>=4){
   trigger=now;sick=true;
   logPrintf("MPU: balanco repetido, enjoo por 5 s | eixo %d",i);
   return;
  }
 }
}
}
void measure31(float ax,float ay,float az,float gx,float gy,float gz,float dt){
 float g[]={gx-extra.biasX,gy-extra.biasY,gz-biasZ};
 live31[0]=ax;live31[1]=ay;live31[2]=az;
 deriv31=dt>=0.005f&&dt<0.1f&&!calibrating;
 for(int i=0;i<3;i++){
  live31[3+i]=g[i];
  live31[6+i]=deriv31?0.7f*live31[6+i]+0.3f*(g[i]-lastG31[i])/dt:0;
  lastG31[i]=g[i];
 }
 yawOK31=yawCalibrated&&extra.calibrated&&!calibrating&&fabs(cosf(rawPitch/57.29578f))>0.5f;
 if(calibrating)labYaw31=0;
 if(yawOK31)labYaw31+=yawRate*dt;
 live31[9]=roll;live31[10]=pitch;live31[11]=labYaw31;
 live31[12]=accelMagnitude;live31[13]=imuTemperature;
}
float sensor31(int i){
 if(i==14)return rangeFresh?distanceMM/10.f:NAN;
 if(i==15)return batteryEnabled&&batteryValid?batteryVoltage:NAN;
 if(!imuFresh||(i>=6&&i<=8&&!deriv31)||(i==11&&!yawOK31))return NAN;
 return live31[i];
}
void record31(uint32_t now){
 if(now-sample31<40)return;
 sample31=now;auto &row=history31[head31++%16];row.t=now;
 for(int i=0;i<16;i++)row.v[i]=sensor31(i);
}
void appendLab31(String &s){
 if(!server.hasArg("lab31"))return;
 uint32_t last=strtoul(server.arg("lab31").c_str(),nullptr,10);
 s+=",\"lab31\":[";
 bool comma=false;
 for(unsigned n=min(head31,16u);n;n--){
  auto &row=history31[(head31-n)%16];
  if(last&&int32_t(row.t-last)<=0)continue;
  if(comma)s+=',';comma=true;
  s+='[';s+=String(row.t);
  for(float v:row.v){s+=',';if(isfinite(v))s+=String(v,3);else s+="null";}
  s+=']';
 }
 s+=']';
}
void updateSensors(uint32_t now) {
 imuFresh=imuFound && imuAt && (uint32_t)(now-imuAt)<250;
 rangeFresh=tofFound && rangeAt && (uint32_t)(now-rangeAt)<500 && distanceMM>=0;
 if(imuFound&&(uint32_t)(now-sensorTick)>=20) {
  sensorTick=now;uint8_t b[14];
  if(readI2C(imuAddr,0x3B,b,14)) {
   float ax=(int16_t)((b[0]<<8)|b[1])/16384.0f,ay=(int16_t)((b[2]<<8)|b[3])/16384.0f,az=(int16_t)((b[4]<<8)|b[5])/16384.0f;
   float gx=(int16_t)((b[8]<<8)|b[9])/131.0f,gy=(int16_t)((b[10]<<8)|b[11])/131.0f;
   float gz=(int16_t)((b[12]<<8)|b[13])/131.0f;
   float norm=sqrtf(ax*ax+ay*ay+az*az);accelMagnitude=norm;
   int16_t temperatureRaw=(int16_t)((b[6]<<8)|b[7]);
   imuTemperature=imuIdentity==0x70?temperatureRaw/333.87f+21.0f:temperatureRaw/340.0f+36.53f;
   for(int n=0;n<extra.orientation;n++){float t=ax;ax=-ay;ay=t;t=gx;gx=-gy;gy=t;}
   float r=atan2f(ay,az)*57.29578f,p=atan2f(-ax,sqrtf(ay*ay+az*az))*57.29578f;
   float sampleDT=imuFresh?constrain((now-imuAt)/1000.0f,0.001f,0.1f):0;
   if(!imuFresh){rawRoll=r;rawPitch=p;}else {
    float dt=sampleDT;
    rawRoll=0.96f*(rawRoll+(gx-extra.biasX)*dt)+0.04f*r;
    rawPitch=0.96f*(rawPitch+(gy-extra.biasY)*dt)+0.04f*p;
   }
   if(imuAt)imuMaxGap=max(imuMaxGap,now-imuAt);imuSamplesTotal++;
   imuAt=now;imuFresh=true;roll=rawRoll-extra.rollZero;pitch=rawPitch-extra.pitchZero;
   angularRate=sqrtf((gx-extra.biasX)*(gx-extra.biasX)+(gy-extra.biasY)*(gy-extra.biasY));
   // Giro relativo: derivada de yaw a partir dos tres giros, com compensacao de inclinacao.
   // Nao e bussola: integra por tentativa e pode acumular deriva.
   float rollRad=rawRoll/57.29578f,pitchRad=rawPitch/57.29578f;
   yawRate=0;
   if(yawCalibrated&&extra.calibrated&&!calibrating&&fabs(cosf(pitchRad))>0.5f) {
    yawRate=((gy-extra.biasY)*sinf(rollRad)+(gz-biasZ)*cosf(rollRad))/cosf(pitchRad);
    yawAngle+=yawRate*sampleDT; if(fabsf(yawRate)>.6f)mapH-=yawRate*sampleDT;
    filteredYawRate+=0.18f*(yawRate-filteredYawRate);
    updateHeading();
   }
   measure31(ax,ay,az,gx,gy,gz,sampleDT);
   Shake33::sample(now,live31);
   if(calibrating) {
    if(norm<0.9f||norm>1.1f||fabs(gx)>10||fabs(gy)>10||fabs(gz)>10||(training?fabs(r-extra.rollZero)>10:fabs(r)>30)||(training?fabs(p-extra.pitchZero)>10:fabs(p)>30)) {
     calCount=0;for(int j=0;j<5;j++)calSum[j]=0;
    }else {
     calSum[0]+=r;calSum[1]+=p;calSum[2]+=gx;calSum[3]+=gy;calSum[4]+=gz;calCount++;
     if(calCount>=100) {
      if(calibrateLevel){extra.rollZero=calSum[0]/calCount;extra.pitchZero=calSum[1]/calCount;invalidatePosture();}
      extra.biasX=calSum[2]/calCount;extra.biasY=calSum[3]/calCount;biasZ=calSum[4]/calCount;yawCalibrated=true;yawRate=yawAngle=0;extra.calibrated=1;
      rawRoll=r;rawPitch=p;roll=rawRoll-extra.rollZero;pitch=rawPitch-extra.pitchZero;calibrating=false;markDirty();
      sensorMessage="Nivel e giros dos tres eixos calibrados. Salvamento automatico.";
     }
    }
   }
  } else {imuReadFailures++;if(imuReadFailures%100==1)logPrintf("MPU falha I2C total=%lu idade=%lu ms",(unsigned long)imuReadFailures,(unsigned long)(now-imuAt));}
 }
 if(calibrating && (uint32_t)(now-calAt)>10000){calibrating=false;sensorMessage="Calibracao falhou: mantenha nivelado, imovel e confira o MPU.";}
 pollTof29(now);record31(now);
 protectGaitTilt(now);
 // Protecoes so monitoram sensores inicializados; estado indisponivel e explicito na UI.
 bool moving=motionMode!=0||playing28;
 for(int i=0;i<8;i++)moving=moving||cycling[i]||(enabled[i]&&pos[i]!=target[i]);
 if(extra.guard&&moving&&!calibrating) {
  if(imuFound&&extra.calibrated) {
   if(!imuFresh){sensorStop("MPU sem leitura atual: movimento interrompido.");return;}
   if(fabs(roll)>(training?20:30)||fabs(pitch)>(training?20:30)) {
    if(!tiltAt)tiltAt=now;
    if((uint32_t)(now-tiltAt)>200){sensorStop("Inclinacao excessiva persistente: movimento interrompido.");return;}
   }else tiltAt=0;
  }
 }else tiltAt=0;
}
// Busca adaptativa por coordenadas: combina melhorias ao longo do treino.
// Nao altera velocidade ou soma de pausas. Dois ensaios finais confirmam a escolha.
float commandedStride(const GaitShape &g) {
 float sum=0;
 for(int l=0;l<4;l++) {
  int trim=(l==0||l==2)?g.trim:-g.trim;
  float scale=diagonalPattern()?motionOptions.strideScale/100.0f:1.0f;
  if(diagonalPattern()&&g.order)scale*=1.0f+((l<2)==(g.order==1)?0.10f:-0.10f);
  sum+=constrain(g.amp*g.stride[l]*(100+trim)*scale/10000.0f,1.0f,100.0f)*(1+g.swing/100.0f);
 }
 return sum/4;
}
void prepareTrial(uint32_t now) {
 trialShape=(trial==0||trial==29)?baseShape:bestReady?bestShape:baseShape;
 int d=searchStep,side=constrain(d/2,4,12);
 if(trial==1||trial==2)trialShape.trim=constrain(trialShape.trim+(trial==1?side:-side),-30,30);
 if(trial==3||trial==4)trialShape.amp=constrain(trialShape.amp+(trial==3?d:-d),5,100);
 if(trial==5||trial==6)trialShape.height=constrain(trialShape.height+(trial==5?d:-d),5,100);
 if(trial>=7&&trial<=14){int leg=(trial-7)/2;trialShape.stride[leg]=constrain(trialShape.stride[leg]+(trial%2?d:-d),50,150);}
 if(trial>=15&&trial<=22){int leg=(trial-15)/2;trialShape.lift[leg]=constrain(trialShape.lift[leg]+(trial%2?d:-d),50,150);}
 if(trial==23||trial==24)trialShape.swing=constrain(trialShape.swing+(trial==23?d:-d),60,140);
 if(trial==25||trial==26)trialShape.order=(baseShape.order+(trial==25?1:2))%3;
 if(trial==27||trial==28)trialShape.liftShare=constrain(trialShape.liftShare+(trial==27?10:-10),20,80);
 // Prazo generoso mesmo com velocidade 1, cursos amplos e dois ciclos completos.
 int travel=0;for(int i=0;i<8;i++)travel=max(travel,int(cfg.servo[i].high-cfg.servo[i].low));
 trialLimit=max(uint32_t(90000),uint32_t(travel/max(1,baseSpeed)+2)*20UL*16UL*3UL+60000UL);
 trainCycles=0;scoreSum=0;scoreCount=0;dragReports=0;noAdvance=false;excessTurn=false;
 trialPeakYaw=trialTurn=0;
 trialAt=now;scoreAt=now;trainStage=1;startMotion(1);
 logPrintf("Treino v43 INICIO %d/%d %s vel=%d pausa=%d amp=%d alturaPedida=%d equilibrio=%d arco=%d ordem=%d tempoElevacao=%d",trial+1,TRIALS,trialName(trial),baseSpeed,basePause,trialShape.amp,trialShape.height,trialShape.trim,trialShape.swing,trialShape.order,trialShape.liftShare);
 logPrintf("Treino escalas passo[%d,%d,%d,%d] elevacao[%d,%d,%d,%d] efetiva[%d,%d,%d,%d]",trialShape.stride[0],trialShape.stride[1],trialShape.stride[2],trialShape.stride[3],trialShape.lift[0],trialShape.lift[1],trialShape.lift[2],trialShape.lift[3],legHeight(0),legHeight(1),legHeight(2),legHeight(3));
 trainingMessage=trial>=SEARCH_TRIALS?"Confirmando referencia e melhor marcha; velocidade permanece fixa.":"Ajustando patas e direcao; informe arrasto ou falta de avanco.";
}
float trialScore() {
 if(!scoreCount)return 1000000;
 float score=scoreSum/scoreCount;
 // Penaliza giro persistente e acumulado, incluindo as curvas iniciais.
 score+=1.5f*deadband(trialPeakYaw,3.0f)+2.0f*deadband(fabs(yawAngle),2.0f);
 score+=2.0f*deadband(trialTurn/max(1,trainCycles),4.0f);
 // Curso comandado e apenas um substituto imperfeito de avanco medido.
 // Impede vantagem gratuita de passos cada vez menores; nao comprova deslocamento.
 float extent=commandedStride(trialShape)/max(1.0f,commandedStride(baseShape));
 score+=40.0f*max(0.0f,1.0f-extent);
 return score+dragReports*40.0f;
}
void finishTraining() {
 bool referenceValid=scores[0]>=0&&scores[29]>=0;
 bool confirmed=bestReady&&scores[30]>=0;
 float reference=referenceValid?min(scores[0],scores[29]):-1;
 float candidate=confirmed?max(bestScore,scores[30]):bestScore;
 bool improved=confirmed&&referenceValid&&candidate<reference-max(0.5f,reference*0.03f);
 training=false;trainingPaused=false;extra.guard=restoreGuard;haltMotion();
 if(bestReady){bestScore=candidate;if(saveGaitCandidate()){trainCheckpoint={};if(storageOK)nvRemove("train-job23");}}
 trainingMessage=improved?"Candidato melhor no MPU, salvo para teste. Confirme avanco antes de aplicar.":"Busca concluida sem melhora confirmada. Candidato disponivel; marcha aplicada preservada.";
 logPrintf("Aprendizado: %s",trainingMessage);markDirty();
}
void finishTrial(uint32_t now) {
 float score=trialScore();
 scores[trial]=noAdvance?-2:excessTurn?-3:score;
 feedback[trial]=noAdvance?2:excessTurn?3:dragReports?1:0;
 logPrintf("Treino v43 %d/%d | vel %d | equilibrio %d | giro %.1f | pico %.1f | acumulado %.1f | nota %.2f\n",trial+1,TRIALS,baseSpeed,trialShape.trim,yawAngle,trialPeakYaw,trialTurn,scores[trial]);
 if(trial<SEARCH_TRIALS&&!noAdvance&&!excessTurn&&(!bestReady||score<bestScore)) {
  bestReady=true;bestScore=score;bestShape=trialShape;
 }
 saveGaitCandidate();trial++;
 if(trial>=TRIALS){finishTraining();return;}
 if(trial==30&&!bestReady){finishTraining();return;}
 saveTrainingCheckpoint();startMotion(GAIT_STAND);trainStage=0;trialAt=now;trainingMessage="Retornando a altura de apoio entre tentativas.";
}
void updateTraining(uint32_t now) {
 if(!training)return;
 if(!imuFresh){sensorStop("Treino pausado: MPU sem leitura atual.");return;}
 if(trainStage==-2) {
  if((uint32_t)(now-trialAt)>60000){sensorStop("Preparacao pausada: postura levantada demorou demais.");return;}
  if(motionMode==0){trainStage=-1;trialAt=now;trainingMessage="Aguarde: corpo nivelado e imovel para calibrar o MPU.";}
  return;
 }
 if(trainStage==-1) {
  if((uint32_t)(now-trialAt)<1000)return;
  calibrateLevel=false;calibrating=true;calAt=now;calCount=0;for(int i=0;i<5;i++)calSum[i]=0;
  trainStage=-3;  trainingMessage="Calibrando giros: mantenha parado; referencia de nivel sera preservada.";return;
 }
 if(trainStage==-3) {
  if(calibrating)return;
  if(calCount<100||!extra.calibrated||!yawCalibrated){sensorStop("Treino pausado: nao foi possivel calibrar. Nivele o corpo e tente novamente.");return;}
  prepareTrial(now);return;
 }
 if(!extra.calibrated||!yawCalibrated){sensorStop("Treino pausado: MPU sem calibracao dos tres eixos.");return;}
 // Piso irregular: exige inclinacao persistente, sem ignorar uma queda real.
 if(fabs(roll)>20||fabs(pitch)>20) {
  if(!tiltAt)tiltAt=now;
  if((uint32_t)(now-tiltAt)>200){sensorStop("Treino pausado: inclinacao persistente acima de 20 graus.");return;}
 }else tiltAt=0;
 if(trainStage==0) {
  if((uint32_t)(now-trialAt)>60000){cancelTraining("Treino pausado: postura levantada excedeu o tempo.");return;}
  if(motionMode==0)prepareTrial(now);
  return;
 }
 if((uint32_t)(now-scoreAt)>=20) {
  float dt=constrain((now-scoreAt)/1000.0f,0.001f,0.1f);scoreAt=now;
  trialPeakYaw=max(trialPeakYaw,float(fabs(yawAngle)));
  trialTurn+=fabs(deadband(filteredYawRate,1.0f))*dt;
  // Giro pesa mais que balanco. Banda morta e filtro evitam premiar ruido do piso.
  float angleError=deadband(fabs(yawAngle),2.0f);
  float turnError=deadband(fabs(filteredYawRate),1.0f);
  scoreSum+=fabs(roll)*0.3f+fabs(pitch)*0.3f+angularRate*0.025f+angleError*2.0f+angleError*angleError*0.18f+turnError*0.8f;
  scoreCount++;
 }
 if(fabs(yawAngle)>45){excessTurn=true;finishTrial(now);return;}
 if((uint32_t)(now-trialAt)>trialLimit){cancelTraining("Treino pausado: ciclo completo excedeu o tempo.");return;}
 // Fecha somente em fronteira de ciclo, sem avaliar metade de uma sequencia.
 if((uint32_t)(now-trialAt)<12000||trainCycles<2||motionPhase!=0||locomotionPreparing>=0)return;
 if(scoreCount<300){cancelTraining("Treino pausado: amostragem insuficiente.");return;}
 finishTrial(now);
}
void resetBatteryReading(){batteryValid=false;batteryVoltage=0;batterySamples=0;batterySum=0;batteryAt=0;}
void initBattery() {
 if(!batteryEnabled)return;
 pinMode(BATTERY_PIN,INPUT);analogReadResolution(12);analogSetPinAttenuation(BATTERY_PIN,ADC_11db);
 resetBatteryReading();batterySampleAt=millis();
}
int badAdc40=-1;
uint32_t adcFaults40=0;
void updateBattery(uint32_t now) {
 if(!batteryEnabled)return;
 if(batteryAt&&(uint32_t)(now-batteryAt)>2000)batteryValid=false;
 if((uint32_t)(now-batterySampleAt)<50)return;
 batterySampleAt=now;
 uint32_t mv=analogReadMilliVolts(BATTERY_PIN);
 if(mv<100||mv>=3000){badAdc40=mv;adcFaults40++;resetBatteryReading();return;}
 batterySum+=mv;batterySamples++;
 if(batterySamples<16)return;
 float voltage=(batterySum/16.0f)*BATTERY_RATIO*batteryFactor/1000.0f;
 batterySamples=0;batterySum=0;
 // A faixa de exibição inclui tensões fora da faixa de operação 2S.
 batteryValid=isfinite(voltage)&&voltage>=0.4f&&voltage<=10.0f;
 if(batteryValid){batteryVoltage=voltage;batteryAt=now;}else batteryVoltage=0;
}
void updateCandidateTest(uint32_t now) {
 if(gaitCandidateActive&&motionMode==1&&candidateCycles>=2&&(uint32_t)(now-candidateTestAt)>=10000&&validCandidate(gaitCandidate))gaitCandidateTested=true;
}
void updateRGB(uint32_t now) {
 static uint32_t at=0;if((uint32_t)(now-at)<80)return;at=now;
 uint8_t r=0,g=0,b=0;
 bool any=false;for(int i=0;i<8;i++)any=any||enabled[i];
 if(extra.led) {
  if(alertMessage[0]){r=(now/300)%2?255:30;}
  else if(happy28&&now-happy28<1440){g=((now-happy28)/180)%2?0:255;}
  else if(calibrating){r=220;g=120;}
  else if(training||autoRunning){r=120;b=255;}
  else if(motionMode==16){r=255;b=100;}
  else if(motionMode||soundId>=0){g=150;b=255;}
  else if(!any){r=160;g=60;}
  else if(WiFi.softAPgetStationNum()>0){g=200;}
  else {b=(now/700)%2?150:25;}
 }
 rgb.setPixelColor(0,r*extra.brightness/100,g*extra.brightness/100,b*extra.brightness/100);rgb.show();
}
void appendProfileJSON(String &s,const PostureProfile &v) {
 s+="{\"magic\":"+String(v.magic)+",\"signature\":"+String(v.signature)+",\"ceiling\":"+String(v.testedLift)+",\"score\":"+String(isfinite(v.score)?v.score:0,3);
 const char* keys[]={"stand","hip","lift"};
 for(int n=0;n<3;n++){s+=",\""+String(keys[n])+"\":[";for(int l=0;l<4;l++){if(l)s+=',';s+=String(n==0?v.stand[l]:n==1?v.hip[l]:v.lift[l]);}s+=']';}
 for(int n=0;n<2;n++){s+=n?",\"braceR\":[":",\"braceV\":[";for(int l=0;l<4;l++){if(l)s+=',';s+='[';for(int k=0;k<4;k++){if(k)s+=',';s+=String(n?v.braceR[l][k]:v.braceV[l][k]);}s+=']';}s+=']';}s+='}';
}
String sensorsJSON() {
 String s=",\"sensors\":{\"imu\":";s+=imuFresh?"true":"false";
 s+=",\"model\":\""+String(imuModel())+"\",\"identity\":"+String(imuIdentity)+",\"temperature\":"+String(imuTemperature,1)+",\"accelMagnitude\":"+String(accelMagnitude,3);
 s+=",\"tof\":";s+=tofFound?"true":"false";s+=",\"rangeValid\":";s+=rangeFresh?"true":"false";
 s+=",\"roll\":"+String(roll,1)+",\"pitch\":"+String(pitch,1)+",\"distance\":"+String(distanceMM)+",\"rangeStatus\":"+String(rangeStatus);
 s+=",\"calibrated\":"+String(extra.calibrated)+",\"calibrating\":";s+=calibrating?"true":"false";
 s+=",\"orientation\":"+String(extra.orientation)+",\"guard\":"+String(extra.guard)+",\"led\":"+String(extra.led)+",\"brightness\":"+String(extra.brightness);
 s+=",\"bodySupport\":"+String(bodySupport)+",\"gaitTiltLatched\":";s+=gaitTiltLatched?"true":"false";
 s+=",\"height\":"+String(extra.height)+",\"pause\":"+String(extra.pause);
 s+=",\"message\":\""+String(sensorMessage)+"\",\"alert\":\""+String(alertMessage)+"\",\"training\":";s+=training?"true":"false";
 s+=",\"trial\":"+String(trial)+",\"bestReady\":";s+=bestReady?"true":"false";
 s+=",\"bestScore\":"+String(bestScore,2)+",\"trainingMessage\":\""+String(trainingMessage)+"\",\"scores\":[";
 for(int j=0;j<TRIALS;j++){if(j)s+=",";s+=String(scores[j],2);}s+="]";
 s+=",\"useLearned\":";s+=useLearned?"true":"false";
 s+=",\"hasLearned\":";s+=hasLearnedGait()?"true":"false";
 s+=",\"learnedScore\":"+String(learned.score,2);
 s+=",\"squatDepth\":"+String(squatDepth)+",\"walkTrim\":"+String(walkTrim);
 s+=",\"yawValid\":";s+=(imuFresh&&extra.calibrated&&yawCalibrated)?"true":"false";
 s+=",\"yawAngle\":"+String(yawAngle,1)+",\"yawRate\":"+String(yawRate,1);
 s+=",\"activeTrim\":"+String(activeShape().trim)+",\"headingTrim\":"+String(headingTrim,1);
 s+=",\"headingEnabled\":";s+=headingEnabled?"true":"false";
 s+=",\"headingSign\":"+String(headingSign)+",\"trainSpeed\":"+String(baseSpeed);
 s+=",\"stage\":"+String(trainStage)+",\"trials\":"+String(TRIALS)+",\"dragReported\":";s+=dragReports?"true":"false";
 s+=",\"noAdvance\":";s+=noAdvance?"true":"false";
 s+=",\"labels\":[";for(int j=0;j<TRIALS;j++){if(j)s+=",";s+="\""+String(trialName(j))+"\"";}s+="]";
 {
  uint32_t t=millis();
  auto age=[t](uint32_t at)->long{return at?long(min(uint32_t(86400000),uint32_t(t-at))):-1L;};
  char line[280];
  snprintf(line,sizeof(line),",\"ap41\":{\"id\":\"0x%02X\",\"flip\":%d,\"paused\":%d,\"c\":[%u,%u,%u,%u],\"p\":%u,\"d\":[%u,%u,%u,%u],\"g\":%u,\"total\":%lu,\"age\":[%ld,%ld,%ld,%ld],\"msg\":",
   id41,flip41,int(paused41),color41[0],color41[1],color41[2],color41[3],prox41,dir41[0],dir41[1],dir41[2],dir41[3],gesture41,(unsigned long)events41,age(atColor41),age(atProx41),age(atDir41),age(atGesture41));
  s+=line;appendJSONText(s,diag41);
  snprintf(line,sizeof(line),",\"th\":%d,\"peak\":%d,\"packets\":%d,\"mode\":%u,\"flags\":%u,\"reject\":%d,\"dx\":%d,\"dy\":%d,\"span\":%d}",threshold42,peak42,packets42,mode42&1,flags42,rejected43,dx43,dy43,span43);
  s+=line;
 }
 s+=",\"apds40\":"+String(int(apds40))+",\"touch40\":"+String(touchBits40);
 s+=",\"cut39\":"+String(cut39)+",\"low39\":"+String(int(low39))+",\"roam39\":"+String(roam39)+",\"status39\":";
 appendJSONText(s,status39);
 s+=",\"batteryEnabled\":";s+=batteryEnabled?"true":"false";
 s+=",\"batteryValid\":";s+=batteryValid?"true":"false";
 s+=",\"batteryVoltage\":"+String(batteryValid?batteryVoltage:0,2)+",\"batteryFactor\":"+String(batteryFactor,5);
 GaitShape active=activeShape();s+=",\"activeGait\":{\"amplitude\":"+String(active.amp)+",\"heightRequested\":"+String(active.height)+",\"trim\":"+String(active.trim)+",\"swing\":"+String(active.swing)+",\"order\":"+String(active.order)+",\"liftShare\":"+String(active.liftShare)+",\"effectiveLift\":[";
 for(int l=0;l<4;l++){if(l)s+=',';s+=String(legHeight(l));}s+="]}";
 s+=",\"learnedParams\":["+String(learned.shape.amp)+","+String(learned.shape.height)+","+String(learned.shape.trim)+","+String(learned.shape.swing)+","+String(learned.shape.order)+","+String(learned.shape.liftShare)+"]";
 s+=",\"legStride\":[";for(int l=0;l<4;l++){if(l)s+=",";s+=String(learned.shape.stride[l]);}s+="]";
 s+=",\"legLift\":[";for(int l=0;l<4;l++){if(l)s+=",";s+=String(learned.shape.lift[l]);}s+="]";
 s+=",\"trainingPaused\":";s+=trainingPaused?"true":"false";
 s+=",\"gaitCandidateReady\":";s+=validCandidate(gaitCandidate)?"true":"false";
 s+=",\"gaitCandidateActive\":";s+=gaitCandidateActive?"true":"false";
 s+=",\"gaitCandidateTested\":";s+=gaitCandidateTested?"true":"false";
 s+=",\"candidateScore\":"+String(isfinite(gaitCandidate.score)?gaitCandidate.score:0,2);
 s+=",\"autoRunning\":";s+=autoRunning?"true":"false";
 s+=",\"autoPaused\":";s+=autoPaused?"true":"false";
 s+=",\"autoReady\":";s+=(validPosture(autoCandidate)&&autoCandidate.signature==postureContext())?"true":"false";
 s+=",\"postureAvailable\":";s+=(validPosture(posture)&&posture.signature==postureContext())?"true":"false";
 s+=",\"postureBackup\":";s+=(validPosture(postureBackup)&&postureBackup.signature==postureContext())?"true":"false";
 s+=",\"usePosture\":";s+=postureUsable()?"true":"false";
 s+=",\"autoTestLift\":"+String(autoRunning?autoBest.testedLift:autoCandidate.testedLift);
 s+=",\"autoMessage\":";appendJSONText(s,autoMessage);
 s+=",\"autoFailure\":";appendJSONText(s,autoLastFailure);
 s+=",\"autoRecovering\":";s+=autoRecovering?"true":"false";
 s+=",\"autoBlocked\":";s+=autoBlocked?"true":"false";
 s+=",\"autoGoal\":"+String(autoGoal)+",\"autoStep\":"+String(autoStep)+",\"autoRepeat\":"+String(autoRepeat)+",\"autoTrialId\":"+String(autoTrialId);
 s+=",\"checkpointPending\":";s+=(autoCheckpointPending||autoCandidatePending||gaitCandidatePending)?"true":"false";
 s+=",\"checkpointSaved\":"+String(autoCheckpointSaved);
 s+=",\"angularRate\":"+String(angularRate,3)+",\"imuAgeMs\":"+String(millis()-imuAt);
 s+=",\"imuSamples\":"+String(imuSamplesTotal)+",\"imuFailures\":"+String(imuReadFailures)+",\"imuGapMax\":"+String(imuMaxGap);
 s+=",\"imuOffsets\":["+String(extra.rollZero,4)+","+String(extra.pitchZero,4)+","+String(extra.biasX,4)+","+String(extra.biasY,4)+","+String(biasZ,4)+"]";
 s+=",\"orientationRaw\":["+String(rawRoll,3)+","+String(rawPitch,3)+"]";
 s+=",\"activeProfile\":";appendProfileJSON(s,posture);
 s+=",\"searchProfile\":";appendProfileJSON(s,autoRunning?autoBest:autoCheckpoint.magic?autoCheckpoint.best:autoCandidate);
 s+=",\"candidateProfile\":";appendProfileJSON(s,autoCandidate);
 s+=",\"autoRound\":"+String(autoRunning?autoRound:autoCheckpoint.magic?autoCheckpoint.round:validPosture(autoCandidate)?3:0)+",\"autoLeg\":"+String(autoRunning?autoLeg:autoCheckpoint.leg);
 s+=",\"autoProgress\":"+String(autoRunning?autoCompleted:autoCheckpoint.magic?autoCheckpoint.completed:autoCompleted);
 s+=",\"postureValues\":[";
 for(int l=0;l<4;l++){if(l)s+=",";s+="["+String(supportPosition(l))+","+String(hipPosition(l))+"]";}s+="]";
 s+=",\"autoValues\":[";
 const PostureProfile &preview=autoRunning?autoBest:autoCandidate.magic?autoCandidate:autoCheckpoint.best;
 for(int l=0;l<4;l++){if(l)s+=",";s+="["+String(preview.stand[l])+","+String(preview.hip[l])+"]";}s+="]}";return s;
}

bool sensorCommand(const String &op) {
 if(diagnosticCommand(op))return true;
 if(autoCommand(op))return true;
 if(autoRunning||autoRecovering){respond(409,"Pause o ajuste automatico antes de outro movimento.");return true;}
 if(op=="learn_pause"){pauseTraining("Pausado. Reposicione e retome; tentativa atual sera repetida.");respond(200,"Progresso preservado.");return true;}
 if(op=="learn_try"||op=="learn_apply") {
  if(training||calibrating){respond(409,"Pause o treino primeiro.");return true;}
  if(!validCandidate(gaitCandidate)){respond(409,"Sem candidato compativel. Inicie novo treino.");return true;}
  if(op=="learn_try") {
   if(motionMode||explore>=0||!servosSettled()){respond(409,"Pare os movimentos e encerre a exploracao primeiro.");return true;}
   if(gaitTiltLatched||!imuFresh||!extra.calibrated||fabs(roll)>8||fabs(pitch)>8){respond(409,"Nivele o corpo e confira o MPU.");return true;}
   if(!prepareAutoServos()){stopAll();respond(409,"Confira limites e PWM.");return true;}
   startMotion(1);gaitCandidateActive=true;gaitCandidateTested=false;candidateCycles=0;candidateTestAt=millis();motionFrame();
   respond(200,"Teste do candidato iniciado. Observe avanco e patinacao; depois pare para aplicar.");return true;
  }
  if(motionMode||!servosSettled()||!gaitCandidateTested){respond(409,"Teste por pelo menos dois ciclos e 10 s, depois pare. Confirme visualmente o avanco.");return true;}
  LearnedGait v={GAIT_MAGIC,gaitCandidate.shape,gaitCandidate.score,learned.sessions+1};
  if(!storageOK||nvPutUInt("learn-post23",locomotionKey())!=sizeof(uint32_t)||nvPutBytes("learned23",&v,sizeof(v))!=sizeof(v)){respond(500,"Falha ao salvar; marcha anterior preservada.");return true;}
  learned=v;learnedPostureKey=locomotionKey();useLearned=true;markDirty();respond(200,"Marcha aplicada apos sua confirmacao de avanco.");return true;
 }
 if(op=="learn_stop"){pauseTraining("Teste pausado pelo usuario; progresso preservado.");respond(200,"Teste pausado.");return true;}
 if(op=="clear_alert"){if(gaitTiltLatched&&(!imuFresh||fabs(roll)>8||fabs(pitch)>8)){respond(409,"Nivele o corpo abaixo de 8 graus e confira o MPU.");return true;}gaitTiltLatched=false;gaitLeanAt=0;alertMessage="";respond(200,"Aviso limpo; novo movimento verifica os sensores novamente.");return true;}
 if(op=="learn_feedback") {
  int v,t;if(!integerArg("delta",v)||(v!=1&&v!=2)||!integerArg("trial",t)){respond(400,"Avaliacao invalida.");return true;}
  if(t!=trial){respond(409,"A tentativa mudou. Avalie a tentativa atual.");return true;}
  if(!training||trainStage!=1){respond(409,"Avalie durante uma tentativa em movimento.");return true;}
  if(v==1)dragReports=1;else noAdvance=true;
  respond(200,v==1?"Patas arrastando: penalidade nesta tentativa.":"Sem avanco: esta tentativa nao sera escolhida.");return true;
 }
 if(training){respond(409,"Pare o teste antes de mudar configuracoes ou iniciar outro movimento.");return true;}
 if(calibrating){respond(409,"Aguarde a calibracao do MPU ou clique em Parar.");return true;}
 if(op=="walk_pattern"||op=="diag_stride"||op=="diag_lift"||op=="turn_scale"||op=="gesture_scale") {
  int v;
  if(!integerArg("delta",v)||(op=="walk_pattern"?(v<0||v>1):(v<5||v>100))){respond(400,"Valor fora da faixa.");return true;}
  if(controlBusy()){respond(409,"Pare os movimentos e aguarde os servos antes de ajustar.");return true;}
  if(op=="walk_pattern"){respond(400,"A v25 usa somente marcha diagonal.");return true;}
  else if(op=="diag_stride")motionOptions.strideScale=v;
  else if(op=="diag_lift")motionOptions.liftScale=v;
  else if(op=="turn_scale")motionOptions.turnScale=v;
  else motionOptions.gestureScale=v;
  gaitCandidateTested=false;
  if(!hasLearnedGait())useLearned=false;
  if(op=="walk_pattern"||op=="diag_stride"||op=="diag_lift")trainingPaused=trainCheckpoint.magic==TRAIN_MAGIC&&trainCheckpoint.signature==trainingContext();
  markDirty();logPrintf("Movimentos v24 padrao=%s passo=%d%% elevacao=%d%% giro=%d%% gestos=%d%% velocidade=%d",patternName(),motionOptions.strideScale,motionOptions.liftScale,motionOptions.turnScale,motionOptions.gestureScale,speedStep);
  respond(200,"Opcao aplicada; salvamento automatico. Velocidade preservada.");return true;
 }
 if(op=="heading_on"||op=="heading_sign") {
  int v;if(!integerArg("delta",v)||(op=="heading_on"?(v!=0&&v!=1):(v!=1&&v!= -1))){respond(400,"Opcao invalida.");return true;}
  if(motionMode){respond(409,"Pare o robo antes de ajustar a correcao.");return true;}
  if(op=="heading_on")headingEnabled=v;else headingSign=v;
  markDirty();respond(200,"Correcao de direcao configurada.");return true;
 }
 if(op=="battery_on") {
  int v;if(!integerArg("delta",v)||(v!=0&&v!=1)){respond(400,"Opcao invalida.");return true;}
  batteryEnabled=v;resetBatteryReading();if(batteryEnabled)initBattery();markDirty();respond(200,"Leitura da bateria configurada.");return true;
 }
 if(op=="battery_cal") {
  int mv;if(!integerArg("delta",mv)||mv<4000||mv>9000||!batteryValid){respond(409,"Informe 4000..9000 mV medidos no multimetro e aguarde uma leitura valida.");return true;}
  float factor=batteryFactor*(mv/1000.0f)/batteryVoltage;
  if(!isfinite(factor)||factor<0.8f||factor>1.2f){respond(409,"Diferenca excessiva: confira resistores e ligacoes.");return true;}
  batteryFactor=factor;resetBatteryReading();markDirty();respond(200,"Correcao da leitura salva.");return true;
 }
 if(op=="squat_depth"||op=="walk_trim") {
  int v;if(!integerArg("delta",v)||(op=="squat_depth"?(v<10||v>80):(v< -30||v>30))){respond(400,"Ajuste fora da faixa.");return true;}
  if(motionMode||explore>=0){respond(409,"Pare o movimento para ajustar.");return true;}
  for(int i=0;i<8;i++)if(cycling[i]||pos[i]!=target[i]){respond(409,"Aguarde todos os servos pararem.");return true;}
  if(op=="squat_depth")squatDepth=v;else walkTrim=v;
  markDirty();respond(200,"Ajuste salvo automaticamente.");return true;
 }
 if(op=="gait_mode") {
  int v;if(!integerArg("delta",v)||(v!=0&&v!=1)){respond(400,"Modo invalido.");return true;}
  if(motionMode){respond(409,"Pare o robo para trocar a marcha.");return true;}
  if(v&&!hasLearnedGait()){respond(409,"Teste e aplique um candidato de marcha primeiro.");return true;}
  useLearned=v;markDirty();respond(200,v?"Marcha aprendida selecionada.":"Marcha padrao selecionada.");return true;
 }
 if(op=="imu_cal") {
  if(!imuFresh){respond(409,"MPU ausente ou sem leitura. Confira ligacoes e reinicie.");return true;}
  if(motionMode||explore>=0){respond(409,"Pare o robo antes de calibrar o MPU.");return true;}
  for(int i=0;i<8;i++)if(cycling[i]||pos[i]!=target[i]){respond(409,"Aguarde todos os servos pararem.");return true;}
  calibrateLevel=true;calibrating=true;calAt=millis();calCount=0;for(int i=0;i<5;i++)calSum[i]=0;
  sensorMessage="Mantenha o robo nivelado e imovel por 2 segundos.";respond(200,sensorMessage);return true;
 }
 if(op=="learn_start"||op=="learn_resume") {
  if(!postureUsable()){respond(409,"Conclua e aplique o Ajuste automatico antes de aprender a marcha.");return true;}
  dumpConfiguration("inicio ou retomada do aprendizado");
  if(gaitTiltLatched){respond(409,"Nivele o corpo e libere a marcha apos inclinacao.");return true;}
  if(!storageOK){respond(500,"Memoria indisponivel: nao e possivel preservar a marcha.");return true;}
  if(!imuFresh||!extra.calibrated||!yawCalibrated){respond(409,"Calibre o nivel do MPU antes de iniciar.");return true;}
  if(fabs(roll)>8||fabs(pitch)>8){respond(409,"Nivele o robo antes de iniciar ou retomar.");return true;}
  if(explore>=0){respond(409,"Encerre a exploracao primeiro.");return true;}
  if(op=="learn_resume"&&(trainCheckpoint.magic!=TRAIN_MAGIC||trainCheckpoint.signature!=trainingContext())){respond(409,"Sem treino compativel. Mantenha configuracoes e velocidade ou inicie outro.");return true;}
  for(int i=0;i<8;i++)if(!validCalibration(cfg.servo[i])||cfg.servo[i].zero<=cfg.servo[i].low||cfg.servo[i].zero>=cfg.servo[i].high){respond(409,"Calibre os limites e o zero dos oito servos primeiro.");return true;}
  // Primeiro preserva as preferencias padrao; depois prepara valores temporarios.
  if(!saveSettings()){respond(500,"Falha ao preservar configuracoes. Treino nao iniciado.");return true;}
  restoreGuard=extra.guard;
  joystickSeq++;haltMotion();explore=-1;
  for(int i=0;i<8;i++)if(!enableServo(i)){stopAll();respond(500,"Falha PWM.");return true;}
  baseShape=hasLearnedGait()?learned.shape:defaultShape(amplitude,extra.height,walkTrim);baseShape.trim=walkTrim;
  trialShape=baseShape;bestShape=baseShape;
  baseSpeed=speedStep;basePause=extra.pause;
  searchStep=8+4*int(learned.sessions%4);
  bestReady=false;bestScore=0;trial=0;for(int i=0;i<TRIALS;i++){scores[i]=-1;feedback[i]=0;}
  if(op=="learn_resume") {
   baseShape=trainCheckpoint.base;bestShape=trainCheckpoint.best;bestReady=trainCheckpoint.hasBest!=0;bestScore=trainCheckpoint.bestScore;
   trial=trainCheckpoint.nextTrial;searchStep=trainCheckpoint.step;
   for(int i=0;i<TRIALS;i++){scores[i]=trainCheckpoint.scores[i];feedback[i]=trainCheckpoint.feedback[i];}
  }
  trainingPaused=false;training=true;extra.guard=1;trainStage=-2;trialAt=millis();alertMessage="";startMotion(GAIT_STAND);
  saveTrainingCheckpoint();trainingMessage="Preparando apoio e giros. Limites, nivel e velocidade escolhida preservados.";
  respond(200,"Preparacao automatica iniciada. Mantenha o corpo nivelado; depois ele andara sozinho.");return true;
 }
 if(op=="body_support"||op=="height"||op=="pause"||op=="orientation"||op=="guard"||op=="led"||op=="brightness") {
  int v;if(!integerArg("delta",v)){respond(400,"Valor invalido.");return true;}
  if(motionMode||explore>=0){respond(409,"Pare o robo antes de ajustar.");return true;}
  for(int i=0;i<8;i++)if(cycling[i]||pos[i]!=target[i]){respond(409,"Pare os ciclos e aguarde a posicao.");return true;}
  bool valid=(op=="body_support"&&v>=10&&v<=100)||(op=="height"&&v>=5&&v<=100)||(op=="pause"&&v>=80&&v<=500)||(op=="orientation"&&v>=0&&v<4)||((op=="guard"||op=="led")&&(v==0||v==1))||(op=="brightness"&&v>=0&&v<=100);
  if(!valid){respond(400,"Valor fora da faixa.");return true;}
  if(op=="body_support"){bodySupport=v;invalidatePosture();learned={};useLearned=false;bestReady=false;}
  if(op=="height"){extra.height=v;invalidatePosture();}if(op=="pause")extra.pause=v;
  if(op=="orientation"){invalidatePosture();extra.orientation=v;extra.calibrated=0;extra.rollZero=extra.pitchZero=extra.biasX=extra.biasY=0;biasZ=0;yawCalibrated=false;yawRate=yawAngle=0;imuAt=0;sensorMessage="Orientacao alterada: calibre novamente.";}
  if(op=="guard")extra.guard=v;if(op=="led")extra.led=v;if(op=="brightness")extra.brightness=v;
  markDirty();respond(200,"Opcao aplicada; salvamento automatico.");return true;
 }
 return false;
}

void appendDiagnostics(String &s) {
 uint32_t after=0;
 String cursor=server.arg("log_after");bool valid=cursor.length()>0&&cursor.length()<=10;
 for(unsigned int i=0;i<cursor.length();i++)if(cursor[i]<'0'||cursor[i]>'9')valid=false;
 if(valid&&server.arg("log_boot")==logBootId)after=strtoul(cursor.c_str(),nullptr,10);
 if(after>logSeq)after=0;
 int firstIndex=(logHead+LOG_CAPACITY-logCount)%LOG_CAPACITY;
 uint32_t first=logCount?logRing[firstIndex].id:logSeq+1;
 uint32_t lost=after<first-1?first-1-after:0,next=after;
 s+=',';appendJSONKey(s,"diag");s+='{';appendJSONKey(s,"boot");appendJSONText(s,logBootId);
 s+=',';appendJSONKey(s,"version");s+="43";s+=',';appendJSONKey(s,"build");appendJSONText(s,__DATE__ " " __TIME__);
 s+=',';appendJSONKey(s,"controller");s+=isController()?"true":"false";
 s+=',';appendJSONKey(s,"controllerPresent");s+=controlId[0]?"true":"false";
 s+=',';appendJSONKey(s,"controllerAgeMs");s+=String(millis()-lastContact);
 s+=',';appendJSONKey(s,"httpStates");s+=String(httpStates);s+=',';appendJSONKey(s,"httpCommands");s+=String(httpCommands);
 s+=',';appendJSONKey(s,"httpMaxMs");s+=String(httpMaxMs);s+=',';appendJSONKey(s,"loopMaxMs");s+=String(loopMaxMs);s+=',';appendJSONKey(s,"httpIdleClosed");s+=String(httpIdleClosed);
 s+=',';appendJSONKey(s,"nvsError");appendJSONText(s,esp_err_to_name(nvsLastError));
 s+=',';appendJSONKey(s,"nvsErrorCode");s+=String(int(nvsLastError));s+=',';appendJSONKey(s,"nvsKey");appendJSONText(s,nvsLastKey);
 s+=',';appendJSONKey(s,"nvsFree");s+=String(nvsFree);s+=',';appendJSONKey(s,"nvsAvailable");s+=String(nvsAvailable);s+=',';appendJSONKey(s,"nvsUsed");s+=String(nvsUsed);s+=',';appendJSONKey(s,"nvsTotal");s+=String(nvsTotal);
 s+=',';appendJSONKey(s,"nvsWrites");s+=String(nvsWrites);s+=',';appendJSONKey(s,"nvsSkipped");s+=String(nvsSkipped);
 s+=',';appendJSONKey(s,"nvsSavedAt");s+=String(nvsSavedAt);s+=',';appendJSONKey(s,"nvsWriteMaxMs");s+=String(nvsWriteMaxMs);
 s+=',';appendJSONKey(s,"resetCode");s+=String(lastResetReason);s+=',';appendJSONKey(s,"reset");appendJSONText(s,resetReasonLabel(lastResetReason));
 s+=',';appendJSONKey(s,"heap");s+=String(ESP.getFreeHeap());s+=',';appendJSONKey(s,"minHeap");s+=String(ESP.getMinFreeHeap());
 s+=',';appendJSONKey(s,"uptime");s+=String(millis()/1000);s+=',';appendJSONKey(s,"lost");s+=String(lost);s+=',';appendJSONKey(s,"entries");s+='[';
 int sent=0;
 for(int i=0;i<logCount&&sent<16;i++) {
  LogEntry &e=logRing[(firstIndex+i)%LOG_CAPACITY];if(e.id<=after)continue;
  if(sent++)s+=',';
  s+='{';appendJSONKey(s,"id");s+=String(e.id);s+=',';appendJSONKey(s,"at");s+=String(e.at);s+=',';appendJSONKey(s,"text");appendJSONText(s,e.text);s+='}';next=e.id;
 }
 s+=']';s+=',';appendJSONKey(s,"next");s+=String(next);s+='}';
}
bool parseRoute27(String data){
 if(!data.length()||data.length()>1100)return false;
 const char *p=data.c_str();char *end;navCount=0;float total=0,x=mapX,y=mapY;
 while(*p){
  if(navCount>=64)return false;
  long a=strtol(p,&end,10);if(end==p||*end!=','||a< -5000||a>5000)return false;p=end+1;
  long b=strtol(p,&end,10);if(end==p||(*end&&*end!=';')||b< -5000||b>5000)return false;
  p=*end?end+1:end;
  float len=hypotf(a-x,b-y);
  if(len<1)continue;
  total+=len;if(total>1000)return false;
  navX[navCount]=x=a;navY[navCount++]=y=b;
 }
 return navCount&&total>=3;
}
bool navCommand(String op){
 if(op=="stop"||op=="halt"||op=="zero_all"||op=="learn_stop"||op=="learn_pause"||op=="auto_pause"){
  navFinish("Interrompido");return false;
 }
 if(op=="diag_visibility"){
  if(isController()&&server.arg("delta")=="0")navFinish("Página oculta");
  return false;
 }
 if(navTask==RECORD27&&op=="nav_end"){
  navRecord(0,0,true);navFinish(navRecorded?"Gravado em RAM":"Gravação curta demais");respond(200,navMsg);return true;
 }
 if(navTask){
  if(navTask==RECORD27&&op=="joy"&&server.arg("teach")=="1"){navPing=millis();return false;}
  respond(409,"Finalize ou pare a tarefa do mapa.");return true;
 }
 if(op=="joy"&&server.arg("teach")=="1"){respond(409,"Inicie a gravação.");return true;}
 if(!op.startsWith("nav_"))return false;
 if(controlBusy()){respond(409,"Pare o KANI e aguarde os servos.");return true;}
 if(op=="nav_home"||op=="nav_align"){
  navReset();navAligned=op=="nav_align"&&navRecorded;navMsg="Origem definida";respond(200,navMsg);return true;
 }
 if(op=="nav_save"){
  int mm;if(!tapeKey||navKey()!=tapeKey||!integerArg("delta",mm)||mm<50||mm>1500){respond(409,"Faça os 5 ciclos e informe de 5 a 150 cm.");return true;}
  navSave(0,mm/50.f);tapeKey=0;respond(200,navMsg);return true;
 }
 int task=op=="nav_draw"?DRAW27:op=="nav_rec"?RECORD27:op=="nav_play"?PLAY27:op=="nav_wall"?WALL27:op=="nav_tape"?TAPE27:op=="nav_left"?LEFT27:op=="nav_right"?RIGHT27:0;
 if(!task||!navIMU()||gaitTiltLatched||fabs(roll)>10||fabs(pitch)>10){respond(409,"Calibre o MPU, nivele e libere a marcha.");return true;}
 if(task==DRAW27){
  int epoch;if(!integerArg("id",epoch)||epoch!=int(navEpoch)||!navCm()||!parseRoute27(server.arg("delta"))){respond(409,"Calibre o avanço e desenhe até 64 pontos e 10 m.");return true;}
 }
 if(task==PLAY27&&(!navAligned||!navRecorded||recordKey!=navKey()||fabsf(wrap27(mapH))>6)){respond(409,"Restaure a marcha gravada, reposicione e alinhe a origem.");return true;}
 if(task==WALL27&&(!rangeFresh||distanceMM<240||distanceMM>300)){respond(409,"Aponte para uma parede a 24–30 cm.");return true;}
 if(!prepareAutoServos()){stopAll();respond(409,"Confira os limites e PWM.");return true;}
 haltMotion();joystickSeq++;alertMessage="";navAligned=false;tapeKey=0;
 if(task==RECORD27){navReset();eventN=0;recordKey=navKey();navRecorded=false;}
 navTask=task;navPing=navStart=navProgress=wallWait=millis();navHalf=eventI=navPoint=wallN=wallStart=0;
 navInitialH=navLastH=mapH;navBest=1e6;navTurning=false;wallSample=rangeAt;
 for(int i=0;i<8;i++)navMin[i]=navMax[i]=pos[i];
 navMsg=task==RECORD27?"Gravando":task==PLAY27?"Reproduzindo":task==DRAW27?"Seguindo desenho":"Calibrando";
 if(task>=TAPE27){navGoal=task==TAPE27?10:4;startMotion(task==TAPE27?1:task==LEFT27?3:4);}
 logPrintf("Mapa inicio %d perfil %08lX amplitude %d altura %d vel %d",task,(unsigned long)navKey(),amplitude,extra.height,speedStep);
 respond(200,navMsg);return true;
}
void navState(String &s){
 if(isController()&&server.arg("map")=="1")navPing=millis();
 int i=navSlot();
 s+=",\"nav\":{\"task\":"+String(navTask)+",\"x\":"+String(mapX,2)+",\"y\":"+String(mapY,2)+",\"h\":"+String(wrap27(mapH),1);
 int near36=nearest36();
 s+=",\"estimate\":"+String(near36<0?2:near36!=i?1:0);
 s+=",\"epoch\":"+String(navEpoch)+",\"cm\":"+String(navCm(),2)+",\"left\":"+String(i<0?0.f:navStore.slot[i].left,1)+",\"right\":"+String(i<0?0.f:navStore.slot[i].right,1);
 s+=",\"count\":"+String(eventN)+",\"ready\":"+String(int(navRecorded&&recordKey==navKey()))+",\"aligned\":"+String(int(navAligned))+",\"half\":"+String(navHalf)+",\"point\":"+String(navPoint)+",\"msg\":";
 appendJSONText(s,navMsg);s+=",\"profiles\":[";
 bool first=true;
 for(int k=0;k<6;k++){
  auto &p=navStore.slot[k];if(!p.key||!p.cm)continue;
  if(!first)s+=',';first=false;
  s+="["+String(p.amp)+","+String(p.height)+","+String(p.speed)+","+String(p.cm,2)+","+String(int(k==i))+"]";
 }
 s+="]}";
}

// ST7789 240x280. SCL=14, SDA/MOSI=18, RES=21, DC=39, CS=40.
// SPI sem MISO. Sem leitura de identificação do painel.
// Olhos adaptados do NOVA_Eyes_Web, rasterizados por faixas de 12 linhas.
int menu40=-1;
const char *const titles40[]={"CARINHO","TCHAU ESQ","TCHAU DIR","PATINHA ESQ","PATINHA DIR","REVERENCIA","DANCAR","SOM FELIZ","DORMIR","SAIR"};
// APDS input state declared with battery globals
// Keys 41,42,47
namespace Face32 {
constexpr int CS=40, DC=39, RST=21, ROWS=12;
int cfg=1,preview=0,step=0,applied=-1,y=0,w=240,h=280;
bool started=false,failed=false;
uint32_t due=0,frameAt=0,previewAt=0,hello=0,active=0,woke=0;
uint16_t pixels[280*ROWS];
void cmd(uint8_t op,uint8_t *data=nullptr,int n=0){
 digitalWrite(DC,LOW);SPI.write(op);digitalWrite(DC,HIGH);
 if(n)SPI.writeBytes(data,n);
}
void beginTx(){
 SPI.beginTransaction(SPISettings(24000000,MSBFIRST,SPI_MODE0));digitalWrite(CS,LOW);
}
void endTx(){digitalWrite(CS,HIGH);SPI.endTransaction();}
void addr(uint8_t op,int a,int b){
 uint8_t d[4]={uint8_t(a>>8),uint8_t(a),uint8_t(b>>8),uint8_t(b)};
 cmd(op,d,4);
}
void blit(int yy,int n){
 int x0=w==280?20:0,y0=h==280?20:0;
 beginTx();addr(0x2A,x0,x0+w-1);addr(0x2B,y0+yy,y0+yy+n-1);
 cmd(0x2C);SPI.writeBytes((uint8_t*)pixels,n*w*2);endTx();
}
int mood=0,dx=0,dy=0,eh=0,ew=0,look=0;
int tint35[3]={0,0,0},pulse35=0,drift35=0;
bool startled35(){
 return gaitTiltLatched||(imuFresh&&extra.calibrated&&(fabs(roll)>20||fabs(pitch)>20));
}
// O editor e os demais sons em andamento têm prioridade. Não enfileirar reações atrasadas.
void react35(int m){
 if(soundId<0&&(m==9||m==11))playSound(m==9?10:11);
}
void autoAudio35(uint32_t now){
 if(low39)return;
 static bool alarm=false,nausea=false;
 static uint32_t lastDanger=0;
 bool fear=startled35(),ill=Shake33::active(now);
 if(fear){
  if(!alarm&&!preview&&!custom42)react35(9);
  alarm=true;lastDanger=now;
 }else if(now-lastDanger>=2000)alarm=false;
 if(ill&&!nausea&&!fear&&!preview)react35(11);
 nausea=ill;
}
int8_t spiralX33[112],spiralY33[112];
void spiral33(float t){
 // Girar uma espiral de duas voltas por olho, sem um framebuffer adicional.
 float c=cosf(t),s=sinf(t);
 for(int i=0;i<112;i++){
  float radius=2.f+0.24f*i;
  spiralX33[i]=int(radius*c);spiralY33[i]=int(radius*s);
  float tmp=c*0.9937122f-s*0.1119645f;
  s=s*0.9937122f+c*0.1119645f;c=tmp;
 }
}
void span(int l,int r,uint16_t c,int line){
 l=max(l,0);r=min(w-1,r);
 if(l<=r)std::fill(pixels+line*w+l,pixels+line*w+r+1,c);
}
int half(int rad,int offset){return int(sqrtf(float(max(0,rad*rad-offset*offset))));}
// Rodapé independente do rosto. Bits 0 e 1 selecionam distância e bateria.
int hud=3,prevCm=-2,prevCv=-2,prevHud=-1;
uint32_t hudAt=0;
uint16_t rgb34(int r,int g,int b){
 unsigned c=((r&248)<<8)|((g&252)<<3)|(b>>3);
 return (c>>8)|(c<<8);
}
const uint8_t font34[][5]={
 {62,65,65,65,62},{0,66,127,64,0},{98,81,73,73,70},{34,65,73,73,54},
 {24,20,18,127,16},{39,69,69,69,57},{60,74,73,73,48},{1,113,9,5,3},
 {54,73,73,73,54},{6,73,73,41,30},{8,8,8,8,8},{0,64,48,0,0},
 {56,68,68,68,40},{124,4,56,4,120},{7,24,96,24,7}
};
void label34(int x,const char *p,uint16_t ink34,int band){
 while(*p){
  char c=*p++;
  if(c==' '){x+=6;continue;}
  int idx=c=='-'?10:c==','?11:c=='c'?12:c=='m'?13:c=='V'?14:c-'0';
  if(idx<0||idx>14)continue;
  for(int j=0;j<5;j++)for(int i=0;i<7;i++)if(font34[idx][j]&(1<<i)){
   int yy=2*i-band; if(yy<0||yy>=ROWS)continue;span(x+2*j,x+2*j+1,ink34,yy);
   span(x+2*j,x+2*j+1,ink34,yy+1);
  }
  x+=12;
 }
}
void footer34(uint32_t now){
 static bool wasLow=false;
 if(wasLow!=low39){prevHud=-1;wasLow=low39;}
 if(prevHud==hud&&now-hudAt<300)return;
 hudAt=now;
 int cm=rangeFresh&&distanceMM>=0?((filtered29>0?filtered29:distanceMM)+5)/10:-1;
 int cv=batteryEnabled&&batteryValid?int(batteryVoltage*100+.5f):-1;
 if(prevHud==hud&&(!(hud&1)||cm==prevCm)&&(!(hud&2)||cv==prevCv))return;
 prevCm=cm;prevCv=cv;prevHud=hud;
 for(int band=0;band<14;band+=ROWS){
 memset(pixels,0,w*ROWS*2);
 char txt[20];
 if(hud&1){
  if(cm<0)strcpy(txt,"-- cm");else snprintf(txt,sizeof(txt),"%d cm",cm);
  label34(20,txt,rgb34(113,217,255),band);
 }
 if(hud&2){
  if(cv<0)strcpy(txt,"-- V");else snprintf(txt,sizeof(txt),"%d,%02d V",cv/100,cv%100);
  int tx=w-12-int(strlen(txt))*12;
  auto color=low39?rgb34(255,85,45):rgb34(133,235,187);
  label34(tx,txt,color,band);
  int fill=cv<0?0:constrain((cv-640)*16/200,0,16);
  for(int j=band;j<min(band+ROWS,14);j++)for(int k=0;k<24;k++){
   bool edge=k<22&&j>=1&&j<=12&&(j==1||j==12||k==0||k==21);
   if(edge||(k>=22&&j>=5&&j<=8)||(k>=3&&k<3+fill&&j>=4&&j<=9))
    pixels[(j-band)*w+tx-29+k]=color;
  }
 }
 blit(h-26+band,min(ROWS,14-band));
 }
}
int pupil34=21,lid34=0,irisY34=0,open34=45,bob34=0;
bool wasWalking34=false,double34=false;
uint32_t stop34=0;
int approach34(int a,int b,int speed){return a+constrain(b-a,-speed,speed);}
void lens34(int line,int side,int v,int x){
 // Contorno elíptico em ponto fixo, íris com halo inferior e dois reflexos.
 int hh=eh;
 if(mood==15&&side>0&&millis()%1100<420)hh=5;
 if(mood==12&&side>0)hh=max(3,eh*4/5);
 if(abs(v)>hh)return;
 int edge=int(ew*16*sqrtf(max(0.f,1.f-float(v*v)/(hh*hh))));
 int width=(edge+15)/16;
 int sy=v-irisY34+(mood==11?side*drift35:0),sy2=sy*sy;
 int base=constrain(136+v*2,40,230);
 int px=look*3/4-side*3;
 if(mood==11)px=side*drift35;
 if(mood==7)px+=side*4;
 int p2=pupil34*pupil34;
 for(int u=-width;u<=width;u++){
  int screen=x+u;
  if(screen<0||screen>=w)continue;
  int alpha=min(16,edge-abs(u)*16+8);
  if(lid34>0&&eh>12)alpha=min(alpha,16*(hh-lid34-v)+u*u/6);
  if(mood==14)alpha=min(alpha,16*(v+hh/2+side*u/2));
  if(mood==10&&hh>8)alpha=min(alpha,16*(v+hh/2)-u*u/9);
  if(alpha<=0)continue;
  int r=30+base/3,g=base+23,b=255;
  int sx=u-px,d=sx*sx+sy2;
  if(d<1156){
   int a=constrain((1156-d)/4,0,60);
   int glow=constrain(96+3*sy+(d-p2)/12,0,230);
   r=3+a/9;g=24+a*glow/60;b=58+a*(85+glow/2)/60;
   if(mood==6||mood==16){
    // Um coração pulsante com dois arcos e uma ponta arredondada.
    int ax=abs(sx),q=sy+7;
    int rad=(mood==16?16:12)+pulse35;
    if((q<0&&(ax-11)*(ax-11)+q*q<=rad*rad)||(q>=0&&q<=29&&ax*29<=(11+rad)*(29-q))){
     r=255;g=60+max(0,18-sy)*3;b=139+max(0,18-sy)*2;
     if((ax-11)*(ax-11)+(q+5)*(q+5)<18){g=202;b=228;}
     pixels[line*w+screen]=rgb34(r*alpha/16,g*alpha/16,b*alpha/16);continue;
    }
   }
   if(d<p2){r=2;g=7+max(0,sy)/2;b=23+max(0,sy);}
   int d1=(sx+9)*(sx+9)+(sy+11)*(sy+11);
   int d2=(sx-8)*(sx-8)+(sy-7)*(sy-7);
   if(d1<52||d2<12){r=247;g=255;b=255;}
   else if(d1<72){r=74;g=168;b=214;}
  }
  // O brilho da córnea conserva o branco mesmo nas íris coloridas.
  if(r<240&&mood!=1&&mood!=3&&mood!=4&&mood!=5&&mood!=12&&mood!=13){
   int l=(g+2*b)/3,shine=max(0,l-170);
   switch(mood){
    case 2:r=l/3;g=l;b=min(255,l+40);break;
    case 6:r=l;g=l/5+shine;b=2*l/3;break;
    case 7:r=l*tint35[0]/256;g=l*tint35[1]/256;b=l*tint35[2]/256;break;
    case 8:r=l;g=l*3/4+shine/2;b=shine;break;
    case 9:r=l;g=l/7+shine;b=l/5+shine/2;break;
    case 10:if(low39){r=l;g=l/3;b=l/9;break;}r=l/6;g=l/3;b=l*2/3;break;
    case 14:r=min(255,2*l);g=l/10;b=l/14;break;
    case 11:r=l/2+shine;g=l;b=l/6;break;
   }
  }
  if(hh<9&&mood!=10){r=64;g=193;b=255;}
  pixels[line*w+screen]=rgb34(r*alpha/16,g*alpha/16,b*alpha/16);
 }
}

void eye(int line,int side,int v){
 if(abs(v)>eh)return;
 int x=w/2+dx+side*(w==240?56:61);
 lens34(line,side,v,x);
 if(mood==11&&eh>=36){
  int sy=v+side*drift35;
  for(int i=0;i<112;i++){
   int d=abs(sy-spiralY33[i]);if(d>3)continue;
   int px=x+side*(spiralX33[i]+drift35),a=d==3?1:3;
   span(px-a,px+a,rgb34(7,25,23),line);
  }
  if(abs(sy+11)<=5){
   int a=half(5,sy+11),px=x+side*drift35-9;span(px-a,px+a,0xffff,line);
  }
  if(abs(sy-7)<=3){
   int a=half(3,sy-7),px=x+side*drift35+8;span(px-a,px+a,0xffff,line);
  }
 }
}
// Duas amostras próximas distintas. Uma presença contínua só renova o repouso uma vez.
uint32_t sample37=0,nearAt37=0,alert37=0;
int hits37=0;
bool latched37=false;
void presence37(uint32_t now){
 if(rangeFresh&&distanceMM>0&&distanceMM<=15&&(!nearHand42||now-nearHand42>800)){
  if(rangeAt!=sample37){
   sample37=rangeAt;
   if(now-nearAt37>550)hits37=0;
   nearAt37=now;
   if(!latched37&&++hits37>=2){
    latched37=true;alert37=now;
    if(now-active>=60000){woke=now;logLine("Olhos acordaram por proximidade");}
    active=now;
   }
  }
 }else{
  hits37=0;
  if(now-nearAt37>=1500)latched37=false;
 }
}
void expression(uint32_t now){
 presence37(now);
 if(motionMode||playing28||manual28||autoRunning||training||soundId>=0)active=now;
 if(preview&&now-previewAt>=faceFor42)preview=0;
 bool danger=startled35();
 int m=1;
 if(low39)m=10;
 else if(preview)m=preview;
 else if(danger&&(!custom42||gaitTiltLatched))m=9;
 else if(Shake33::active(now)){m=11;active=now;}
 else if(hello&&now-hello<2000)m=2;
 else if(motionMode==16)m=6;
 else if(motionMode==5||motionMode==17||motionMode==22)m=7;
 else if(rangeFresh&&distanceMM>0&&distanceMM<=15&&(!nearHand42||now-nearHand42>800)&&latched37&&now-active<60000)m=8;
 else if(motionMode==3||motionMode==10)m=4;
 else if(motionMode==4||motionMode==11)m=5;
 else if(motionMode==2)m=12;
 else if(motionMode==1)m=(speedStep*(joystickActive?joystickPower:100)>=5500)?13:3;
 else if(happy28&&now-happy28<2000)m=2;
 else if(now-active>=60000)m=10;
 bool walk=(motionMode>=1&&motionMode<=4)||motionMode==10||motionMode==11;
 if(wasWalking34&&!walk){double34=true;stop34=now;}
 if(walk||now-stop34>=450||preview)double34=false;
 wasWalking34=walk;
 mood=m;
 float t=(now%60000)*.001f;
 int gaze[]={0,15,-9,0,-16,9};
 int goal=m==4?-20:m==5?20:m==1?gaze[(now/1900)%6]:0;
 if(m==12)goal=(now/1100)%2?12:-12;
 // Corrigir só os giros automáticos com painel montado a 270 graus.
 if(cfg==4&&!preview&&((motionMode==3&&m==4)||(motionMode==4&&m==5)))goal=-goal;
 look+=constrain(goal-look,-5,5);
 dx=look/4;dy=int(2*sinf(t*2));
 int bounce=(walk&&!preview&&locomotionPreparing<0)?((motionPhase%4<2)?-3:2):0;
 bob34=approach34(bob34,bounce,1);dy+=bob34;
 int aperture=m==3||m==8||m==9?50:m==13?48:m==12||m==2||m==11?38:m==10?20:45;
 int pupil=m==3?25:m==13?24:m==12?18:m==8?13:m==9?10:m==6||m==16||m==11?0:m==10?17:22;
 int lift=m==2?-12:m==13?-6:m==3?-3:m==12?3:m==10?-6:0;
 open34=approach34(open34,aperture,3);
 pupil34=approach34(pupil34,pupil*115/100,3);
 irisY34=approach34(irisY34,lift,2);
 lid34=approach34(lid34,m==2?35:m==13?25:m==3?10:0,5);
 ew=m==8||m==9?47:53;eh=open34*115/100;
 pulse35=int(2*sinf(t*7));drift35=int(4*sinf(t*5));
 if(m==7){
  for(int k=0;k<3;k++)tint35[k]=int(147+108*sinf(t*4+k*2.0943951f));
  dx=int(8*sinf(t*9));dy=int(9*cosf(t*9));
 }
 if(m==9||m==14)dx=int(2*sinf(t*42));
 if(m==15){dy+=int(5*sinf(t*10));dx+=int(6*sinf(t*6));}
 int phase=now%3370;
 if(m==11){
  look=0;eh=44;dx=int(5*sinf(t*5));dy=int(5*cosf(t*4));
  spiral33((now%1000)*0.0062831853f);
 }
 else if(m==10){eh=max(4,eh-4+int(5*sinf(t*1.6f)));look=0;dy+=4;}
 else if(now-woke<600&&!preview)eh=3+(eh-3)*(now-woke)/600;
 else if(double34&&m==1){
  int t34=int(now-stop34)%225;
  eh=max(3,eh*min(90,abs(t34-90))/90);
 }
 else if(phase<260)eh=max(3,eh*abs(phase-130)/130);

}
// Painel central em faixas de 12 linhas. Nenhum segredo é enviado à página.
int card37=0,progress37=0;
char key37[17]={};
const uint8_t upper37[][5]={
 {126,9,9,9,126},{127,73,73,73,54},{62,65,65,65,34},{127,65,65,34,28},
 {127,73,73,73,65},{127,9,9,9,1},{62,65,73,73,122},{127,8,8,8,127},
 {0,65,127,65,0},{32,64,65,63,1},{127,8,20,34,65},{127,64,64,64,64},
 {127,2,12,2,127},{127,4,8,16,127},{62,65,65,65,62},{127,9,9,9,6},
 {62,65,81,33,94},{127,9,25,41,70},{38,73,73,73,50},{1,1,127,1,1},
 {63,64,64,64,63},{31,32,64,32,31},{63,64,56,64,63},{99,20,8,20,99},
 {3,4,120,4,3},{97,81,73,69,67},{99,19,8,100,99},
 {32,84,84,84,120},{127,72,68,68,56},{56,68,68,68,40},
 {56,68,68,72,127},{56,84,84,84,24},{8,126,9,1,2}
};
void text37(const char *s,int yy,int z,uint16_t color,int band){
 int x=(w-(int(strlen(s))*6-1)*z)/2;
 for(;*s;s++,x+=6*z){
  char c=*s;
  const uint8_t *g=c>='A'&&c<='Z'?upper37[c-'A']:c>='0'&&c<='9'?font34[c-'0']:
    c=='%'?upper37[26]:c=='-'?font34[10]:c>='a'&&c<='f'?upper37[27+c-'a']:nullptr;
  if(!g)continue;
  for(int j=0;j<5;j++)for(int i=0;i<7;i++)if(g[j]&(1<<i)){
   int row=yy+i*z-band;
   for(int k=0;k<z;k++)if(row+k>=0&&row+k<ROWS)span(x+z*j,x+z*j+z-1,color,row+k);
  }
 }
}
bool showVersion38=true;
int previous38=-1;
void top38(){
 if(previous38==int(showVersion38))return;
 char tag[20];snprintf(tag,sizeof tag,"V%d",KANI_VERSION);
 for(int b=0;b<14;b+=ROWS){
  memset(pixels,0,w*ROWS*2);
  if(showVersion38)text37(tag,0,2,rgb34(148,196,226),b);
  blit(12+b,min(ROWS,14-b));
 }
 previous38=int(showVersion38);
}
void draw37(int band,int p,int pct,uint32_t now){
 static const char *const titles[]={"","WI-FI","GITHUB","BAIXANDO","GRAVANDO","REINICIANDO","VALIDANDO","ATUALIZADO","SEM ALTERACOES","NOVA VERSAO","FALHA OTA","KANI-ROBOT","VERIFICANDO","BATERIA BAIXA"};
 const uint16_t color=p==10||p==13?rgb34(255,139,89):p==7||p==8?rgb34(77,255,173):rgb34(92,210,255);
 bool bar=p==3||p==4||p==5;
 int offset=bar?(pct-50)/6:int(6*sinf(now*.004f));
 for(int j=0;j<ROWS;j++){
  int r=band+j,v=r-29;
  for(int dir=-1;dir<=1;dir+=2){
   int x=w/2+dir*36;
   if(abs(v)<=24){int a=half(24,v);span(x-a,x+a,rgb34(12,58,92),j);}
   if(abs(v)<=22){int a=half(22,v);span(x-a,x+a,color,j);}
   if(p==7||p==8){
    if(v>=-4&&v<22){int a=half(20,v-16);span(x-a,x+a,0,j);}
   }else{
    if(abs(v)<14){int a=half(14,v);span(x+offset-a,x+offset+a,rgb34(4,14,35),j);}
    if(abs(v+6)<=4){int a=half(4,v+6);span(x+offset-5-a,x+offset-5+a,0xffff,j);}
   }
  }
  if(bar&&r>=126&&r<135){
   span(20,w-21,rgb34(20,47,68),j);
   span(20,19+(w-40)*pct/100,color,j);
  }
 }
 text37(titles[p],64,2,color,band);
 char value[24];
 if(p==11)snprintf(value,sizeof value,"%s",key37);
 else if(bar)snprintf(value,sizeof value,"%d%%",pct);
 else if(p==10)strcpy(value,"VEJA O LOG");
 else if(p==13)strcpy(value,"CARREGUE");
 else snprintf(value,sizeof value,"V%d",KANI_VERSION);
 text37(value,94,bar?3:2,0xffff,band);
 if(p==11)text37("SENHA LOCAL",121,2,rgb34(255,193,100),band);
}
void tick(uint32_t now){
 if(cfg!=applied){
  applied=cfg;
  if(!cfg){if(started){digitalWrite(CS,HIGH);digitalWrite(RST,LOW);}step=0;return;}
  if(!started){
   pinMode(CS,OUTPUT);digitalWrite(CS,HIGH);pinMode(DC,OUTPUT);pinMode(RST,OUTPUT);
#if ESP_ARDUINO_VERSION_MAJOR >= 3
   if(!SPI.begin(14,-1,18,-1)){failed=true;logLine("ST7789: falha SPI");return;}
#else
   SPI.begin(14,-1,18,-1);
#endif
   started=true;failed=false;
  }
  digitalWrite(RST,LOW);step=1;due=now+20;
 }
 if(!cfg||!started||(step<5&&int32_t(now-due)<0))return;
 if(step==1){digitalWrite(RST,HIGH);step++;due=now+150;return;}
 if(step==2){beginTx();cmd(0x11);endTx();step++;due=now+150;return;}
 if(step==3){
  uint8_t dir[]={0xc0,0xa0,0,0x60},fmt=0x55;
  w=cfg%2?240:280;h=520-w;
  beginTx();cmd(0x3a,&fmt,1);cmd(0x36,&dir[cfg-1],1);cmd(0x21);cmd(0x13);endTx();
  y=0;step++;due=now+20;return;
 }
 if(step==4){
  memset(pixels,0,sizeof(pixels));blit(y,min(ROWS,h-y));y+=ROWS;
  if(y>=h){
   beginTx();cmd(0x29);endTx();step++;active=woke=now;prevHud=-1;previous38=-1;
   logPrintf("ST7789 SPI iniciado %dx%d rotacao %d",w,h,cfg-1);
  }
  return;
 }
 if(step==7){top38();footer34(now);step=5;return;}
 if(step==5){
  if(now-frameAt<((mood==10&&!card37&&!preview&&!motionMode)?240U:55U))return;
  frameAt=now;y=h/2-72;
  if(card37)step=8;
  else{expression(now);step=6;}
 }
 memset(pixels,0,w*ROWS*2);
 for(int i=0;i<ROWS;i++){
  if(step!=8&&menu40<0){int v=y+i-h/2-dy;eye(i,-1,v);eye(i,1,v);}
 }
 if(step!=8&&menu40>=0){
  int b=y-h/2+72;
  text37("KANI   MENU",9,2,rgb34(122,193,255),b);
  text37(titles40[menu40],53,3,rgb34(78,245,193),b);
  text37("ESQ   OK   DIR",108,2,rgb34(241,244,250),b);
 }
 if(step==8&&card37)draw37(y-h/2+72,card37,progress37,now);
 blit(y,ROWS);y+=ROWS;if(y>=h/2+72)step=7;
}
}

// Leituras recebidas sem alvo são tratadas como distância livre só nas cenas.
// Falhas I2C, ausência de amostras e erro do hardware interrompem a cena.
bool free32(){
 return tofFound&&!rangeFresh&&bad29>0&&uint32_t(millis()-seen29)<500&&
   (rangeStatus==1||rangeStatus==2||rangeStatus==4||rangeStatus==250||rangeStatus==251||rangeStatus==255);
}
void state() {
  touchController();httpStates++;
  String s; s.reserve(server.hasArg("lab31")?14500:11500); s="{\"dirty\":"; s += dirty?"true":"false";
  s += ",\"selected\":"+String(selectedMask)+",\"inverted\":"+String(invertedMask)+",\"focus\":"+String(focusServo);
  s += ",\"motion\":"+String(motionMode)+",\"amplitude\":"+String(amplitude)+",\"uptime\":"+String(millis()/1000);
  s += ",\"motionName\":";appendJSONText(s,MOTIONS[constrain(motionMode,0,MOTION_LAST)]);
  s += ",\"motionPhase\":"+String(motionPhase)+",\"motionPreparing\":"+String(locomotionPreparing)+",\"suspendedMask\":"+String(suspendedPaws());
  s += ",\"motionOptions\":{\"pattern\":"+String(motionOptions.pattern)+",\"strideScale\":"+String(motionOptions.strideScale)+",\"liftScale\":"+String(motionOptions.liftScale)+",\"turnScale\":"+String(motionOptions.turnScale)+",\"gestureScale\":"+String(motionOptions.gestureScale)+"}";
  s += ",\"soundEnabled\":"; s+=soundEnabled?"true":"false";
  s += ",\"buzzerOK\":"; s+=buzzerOK?"true":"false";
  s += ",\"joyDirection\":"+String(joystickDirection);
  s += ",\"joyX\":"+String(joystickX)+",\"joyY\":"+String(joystickY)+",\"joyPower\":"+String(joystickActive?joystickPower:0);
  s += ",\"joySeq\":"+String(joystickSeq);
  s += ",\"speed\":"+String(speedStep);
  s += ",\"explore\":"+String(explore)+",\"storage\":";
  s += storageOK?"true":"false"; s+=",\"servos\":[";
  for(int i=0;i<8;i++) {
    if(i) s+=",";
    s+="{\"pin\":"+String(PINS[i])+",\"pos\":"+String(pos[i])+",\"target\":"+String(target[i]);
    s+=",\"low\":"+String(cfg.servo[i].low)+",\"zero\":"+String(cfg.servo[i].zero)+",\"high\":"+String(cfg.servo[i].high);
    s+=",\"cycling\":"; s+=cycling[i]?"true":"false";
    s+=",\"on\":"; s+=enabled[i]?"true":"false"; s+="}";
  }
  s+="]";
  if(isController()&&server.arg("editor")=="1")ping28=millis();
  s+=",\"edit28\":{\"epoch\":"+String(epoch28)+",\"step\":"+String(playing28?index28+1:0)+",\"total\":"+String(size28)+",\"round\":"+String(round28+1)+",\"moving\":"+String(int(manual28))+"}";
  s+=",\"showVersion38\":"+String(int(Face32::showVersion38));
  s+=",\"hud34\":"+String(Face32::hud);
  s+=",\"face32\":"+String(Face32::cfg)+",\"spiFail32\":"+String(int(Face32::failed))+",\"block32\":"+String(playing28&&blockCount31?pc31+1:0)+",\"free32\":"+String(int(free32()));
  appendLab31(s);tofJson29(s);navState(s);s+=sensorsJSON();appendDiagnostics(s);s+="}"; closeHTTPHeaders();server.send(200,"application/json",s);
}
// Lease exclusiva do joystick: consultas da pagina nao prolongam movimento.
void updateJoystick(uint32_t now) {
 if(joystickActive&&(uint32_t)(now-joystickAt)>1000){navFinish("Joystick sem comunicação");joystickSeq++;haltMotion();}
}
// Editor de poses. Entradas normalizadas e verificadas antes de ativar o PWM.
bool number28(const char *&p,int lo,int hi,char sep,int &out){
 if(!*p)return false;
 char *end; long n=strtol(p,&end,10);
 if(end==p||n<lo||n>hi||*end!=sep)return false;
 p=end+(sep?1:0);out=int(n);return true;
}
bool decode29(String data,int count){
 memset(length29,0,sizeof(length29));
 if(data.length()==0)return true;
 if(data.length()>5200)return false;
 const char *p=data.c_str();int total=0;
 for(int i=0;i<count;i++){
  int len=0;
  if(!number28(p,0,128,',',len)||total+len>256)return false;
  length29[i]=len;offset29[i]=total;
  for(int j=0;j<len;j++){
   int hz,ms,gap;
   if(!number28(p,40,5000,',',hz)||!number28(p,10,30000,',',ms)||!number28(p,0,30000,',',gap))return false;
   bank29[total++]={uint16_t(hz),uint16_t(ms),uint16_t(gap)};
  }
 }
 return *p==0;
}
bool special29(String op){
 if(op=="sound_stop"){clearWiFiChimes();stopSound();respond(200,"Som parado.");return true;}
 if(op!="test29"&&op!="optics29"&&op!="clean29")return false;
 if(controlBusy()){respond(409,"Pare o KANI primeiro.");return true;}
 if(op=="test29"){
  if(!soundEnabled||!buzzerOK){respond(409,"Ative Sons e confira o buzzer.");return true;}
  stopSound();
  if(!decode29(server.arg("delta"),1)||!length29[0]){respond(400,"Som inválido.");return true;}
  cue29(0);respond(200,"Tocando.");return true;
 }
 if(op=="clean29"){clearTof29();respond(200,"Contadores zerados.");return true;}
 String data=server.arg("delta");const char *p=data.c_str();
 auto old=optics29;auto &o=optics29;
 if(!number28(p,0,2,',',o.profile)||!number28(p,30,400,',',o.limit)||!number28(p,5,100,',',o.signal)||!number28(p,12,18,',',o.pre)||!number28(p,8,14,0,o.finalPulse)||!validOptics29()){
  optics29=old;respond(400,"Perfil inválido.");return true;
 }
 if(!startTof29()){
  optics29=old;startTof29();respond(409,"VL53L0X indisponível ou ajuste recusado. Perfil anterior preservado.");return true;
 }
 bool saved=storageOK&&nvPutBytes("vl29",&o,sizeof(o))==sizeof(o);
 respond(200,saved?"Perfil aplicado e salvo.":"Perfil aplicado apenas em RAM. Confira a NVS.");return true;
}


bool validMode31(int v){return v>=-2&&v<=MOTION_LAST&&v!=GAIT_STAND;}
bool parseRules31(String data,int count){
 blockCount31=0;
 memset(actions31,0,sizeof(actions31));
 if(!data.length())return true;
 if(data.length()>3000)return false;
 const char *p=data.c_str();
 for(int i=0;i<count;i++)if(!number28(p,-2,25,',',actions31[i])||!validMode31(actions31[i]))return false;
 int at=0;
 while(*p){
  if(blockCount31>=40)return false;
  auto &b=blocks31[blockCount31++];int n,m;
  if(!number28(p,0,2,',',b.kind)||!number28(p,0,15,',',b.sensor)
    ||!number28(p,0,3,',',b.op)||!number28(p,-100000000,100000000,',',b.limit)
    ||!number28(p,0,30000,',',b.timeout)||!number28(p,1,40,',',n)||!number28(p,0,40,',',m))return false;
  b.start=at;b.split=at+n;b.end=at=n+at+m;
  if(at>count||(b.kind==2&&!b.timeout)||(b.kind==1)!=(m>0))return false;
 }
 return !blockCount31||at==count;
}
void freeze31(){
 motionMode=0;phaseWaiting=false;locomotionPreparing=-1;segmentTravel=segmentProgress=0;
 headingTrim=headingGoal=0;
 for(int i=0;i<8;i++)target[i]=pos[i];
}
void act31(int mode,uint32_t now){
 freeze31();
 if(mode==-2){haltMotion();logLine("Editor: parada programada");return;}
 wait28=since31=now;
 if(mode==-1){stage31=REST31;return;}
 if(mode){stage31=ACTION31;beginNative31(mode);cue29(index28);return;}
 stage31=POSE31;
 if(!custom42)cue29(index28);
 auto &f=frames28[index28];
 ticks28=max(1,(int(f.ms)*5+rate28-1)/rate28);
 for(int i=0;i<8;i++){
  from28[i]=pos[i];target[i]=semanticPosition(i,f.axis[i]);
  ticks28=max(ticks28,(abs(target[i]-pos[i])+speedStep-1)/speedStep);
 }
 tick28=0;
}
void next28(uint32_t now){act31(actions31[index28],now);}
void enter31(uint32_t now){
 freeze31();
 if(pc31>=blockCount31){
  playing28=false;logLine("Cena concluida");return;
 }
 index28=blocks31[pc31].start;
 entered31=now;stage31=WATCH31;
}
void run28(uint32_t now){
 if(!playing28)return;
 if(blockCount31){
  auto &b=blocks31[pc31];
  bool first=stage31==WATCH31;
  static uint32_t sceneLog31=0;
  if(first||now-sceneLog31>=200){
   sceneLog31=now;
   logPrintf("Cena %d | modo %d fase %d | frente %.1f cm | roll %.1f pitch %.1f",pc31+1,motionMode,motionPhase,sensor31(14),sensor31(9),sensor31(10));
  }
  if(first||b.kind==2){
   float v=b.kind?sensor31(b.sensor):0;
   bool clear32=b.kind&&b.sensor==14&&free32();
   if(clear32)v=100001.f;
   if(b.kind&&b.sensor==14&&rangeStatus==3&&tofFound&&uint32_t(now-seen29)<500)v=0;
   if(!isfinite(v)){sensorStop("Sensor da cena sem leitura. Cena interrompida.");return;}
   float x=b.limit/1000.f;
   bool yes=!b.kind||(b.op==0?v<x:b.op==1?v<=x:b.op==2?v>x:v>=x);
   bool expired=now-entered31>=uint32_t(b.timeout);
   if(b.kind==1&&!yes&&!expired)return;
   if(b.kind==2){
    if(!yes){
     if(clear32)logPrintf("WHILE %d fim: sem alvo",pc31+1);else logPrintf("WHILE %d fim: %.3f",pc31+1,v);
     stopSound();pc31++;enter31(now);return;
    }
    if(expired){sensorStop("Tempo limite do WHILE. Cena interrompida.");return;}
   }
   if(first){
    index28=yes?b.start:b.split;branchEnd31=yes?b.split:b.end;
    if(clear32)logPrintf("Cena bloco %d sem alvo, assumido livre | status %d",pc31+1,rangeStatus);
    else logPrintf("Cena bloco %d tipo %d leitura %.3f etapa %d",pc31+1,b.kind,v,index28+1);
    next28(now);return;
   }
  }
 }
 auto &f=frames28[index28];
 if(stage31==ACTION31){
  // Gestos finitos terminam naturalmente. Os repetitivos usam duração programada.
  if(blockCount31&&blocks31[pc31].kind==2&&blocks31[pc31].split==blocks31[pc31].start+1&&
     ((motionMode>=1&&motionMode<=4)||motionMode==10||motionMode==11))return;
  bool timed=motionMode<=4||motionMode==10||motionMode==11||motionMode==20||motionMode==22||motionMode>=24;
  if(motionMode&&(!timed||now-since31<uint32_t(f.ms)*100/rate28))return;
  freeze31();stage31=REST31;wait28=now;
 }
 if(stage31==POSE31&&tick28<ticks28){
  tick28++;
  for(int i=0;i<8;i++){
   pos[i]=from28[i]+(target[i]-from28[i])*tick28/ticks28;
   pulse(i,pos[i]);
  }
  wait28=now;return;
 }
 if(now-wait28<uint32_t(f.pause)*100/rate28)return;
 if(blockCount31){
  if(++index28==branchEnd31){
   auto &b=blocks31[pc31];
   if(b.kind==2)index28=b.start;
   else{pc31++;enter31(now);return;}
  }
  next28(now);return;
 }
 if(++index28==size28){
  index28=0;
  if(repeats28&&++round28>=repeats28){playing28=false;logLine("Editor concluido");return;}
  if(!repeats28)round28++;
 }
 next28(now);
}
bool command28(const String &op){
 if(op=="halt"||op=="stop"||op=="zero_all")return false;
 if(op=="diag_visibility"){
  if(isController()&&server.arg("delta")=="0"&&(playing28||manual28))haltMotion();
  return false;
 }
 if(playing28){respond(409,"Pare o editor antes de outro comando.");return true;}
 bool manual=op=="axis28";
 if(!manual&&op!="play28"){
  if(manual28){respond(409,"Aguarde a posição ou use Parar.");return true;}
  return false;
 }
 int stamp;
 if(!integerArg("id",stamp)||stamp!=epoch28||motionMode||training||autoRunning||autoRecovering||navTask||calibrating||explore>=0||gaitTiltLatched||(!manual&&manual28)){
  respond(409,"Pare as outras tarefas e atualize o painel.");return true;
 }
 if(extra.guard&&imuFound&&extra.calibrated&&(!imuFresh||fabs(roll)>30||fabs(pitch)>30)){
  respond(409,"Confira inclinação e MPU.");return true;
 }
 for(int i=0;i<8;i++)if(cycling[i]||(!manual28&&enabled[i]&&target[i]!=pos[i])||!validCalibration(cfg.servo[i])||cfg.servo[i].low>=cfg.servo[i].zero||cfg.servo[i].high<=cfg.servo[i].zero){
  respond(409,"Aguarde os servos e confira os limites.");return true;
 }
 String data=server.arg("delta");const char *p=data.c_str();
 int mask=255,count=1,loops=1,rate=100;
 bool ok=data.length()<=2600;
 if(manual)ok=ok&&number28(p,1,255,',',mask);
 else ok=ok&&number28(p,1,40,',',count)&&number28(p,0,999,',',loops)&&number28(p,25,300,',',rate);
 for(int j=0;ok&&j<count;j++){
  auto &f=frames28[j];
  int ms=0,pause=0,val=0;
  if(!manual)ok=number28(p,100,30000,',',ms)&&number28(p,0,30000,',',pause);
  f.ms=ms;f.pause=pause;
  for(int i=0;ok&&i<8;i++){
   ok=number28(p,-100,100,(j==count-1&&i==7)?0:',',val);
   f.axis[i]=val;
  }
 }
 if(!manual&&ok){
  ok=parseRules31(server.arg("rules31"),count);

 }
 if(!manual&&ok){stopSound();ok=decode29(server.arg("fx"),count);}
 if(!ok){respond(400,"Sequência inválida.");return true;}
 for(int i=0;i<8;i++)if((mask&(1<<i))&&!enableServo(i)){stopAll();respond(500,"Falha no PWM.");return true;}
 navAligned=false;alertMessage="";joystickSeq++;ping28=millis();
 if(manual){
  for(int i=0;i<8;i++)if(mask&(1<<i))pose(i,frames28[0].axis[i]);
  manual28=true;respond(200,"Posição enviada.");return true;
 }
 size28=count;repeats28=loops;rate28=rate;round28=index28=0;playing28=true;
 pc31=0;if(blockCount31)enter31(millis());else next28(millis());respond(200,playing28?"Reproduzindo sequência.":(alertMessage[0]?alertMessage:"Parada programada."));return true;
}

// v43: only the visible controller refreshes navPing. No reverse or blind travel.
uint32_t began39,stage39,sample39,advance39;
int samples39,nearest39,left39,bumps39;
float base39,goal39;
bool side39;
bool level39(){return navIMU()&&!gaitTiltLatched&&fabsf(roll)<15&&fabsf(pitch)<15;}
bool range39(uint32_t now){return tofFound&&rangeFresh&&!rangeStatus&&distanceMM>0&&now-rangeAt<450;}
// A numeric return over the user limit is different from a missing echo.
bool far40(uint32_t now){return tofFound&&rangeStatus==251&&raw29>600&&raw29<8190&&now-seen29<450;}
bool pack39(uint32_t now){return batteryEnabled&&batteryValid&&now-batteryAt<2000&&batteryVoltage>=5&&batteryVoltage<=8.65f;}
void end39(const char *why){
 haltMotion();status39=why;joystickSeq++;
 logPrintf("Explorador: %s | rumo %.1f | frente %d mm status=%d bruto=%d ultima=%d idade=%lu ms",why,mapH,distanceMM,rangeStatus,raw29,lastMM40,(unsigned long)(millis()-lastRange40));
}
void state39(int next,const char *label,uint32_t now){
 haltMotion();roam39=next;status39=label;stage39=now;
 waiting43=held43=false;samples39=0;sample39=rangeAt;nearest39=3000;
 logPrintf("Explorador %d %s | rumo %.1f frente %d mm",next,label,mapH,distanceMM);
 if(next==1||next==4||next==6||next==8)beginNative31(GAIT_STAND);
}
void start39(){
 uint32_t now=millis();
 if(controlBusy()||joystickActive||!level39()){respond(409,"Pare, nivele e calibre o MPU.");return;}
 if(!range39(now)&&!far40(now)){respond(409,"Aguarde uma distância frontal válida.");return;}
 if(batteryEnabled&&(!pack39(now)||batteryVoltage*100<=cut39)){respond(409,"Confira a bateria 2S.");return;}
 if(!prepareAutoServos()){stopAll();respond(409,"Confira a calibração e o PWM.");return;}
 bumps39=0;navPing=began39=now;state39(1,"Observando à frente",now);
 respond(200,"Explorando. Supervisione e mantenha a página aberta.");
}
void drive39(int x,int y,uint32_t now){
 // navDrive switches gait through haltMotion. Keep the explorer session on internal transitions only.
 int phase=roam39;const char *label=status39;
 navDrive(x,y,now);
 if(motionMode){roam39=phase;status39=label;}
}
void scout39(uint32_t now){
 if(!roam39)return;
 if(!controlId[0]||now-navPing>2300){end39("Sem comunicação com a página");return;}
 if(now-began39>=60000){end39("Exploração concluída");return;}
 if(!level39()){end39("Confira a inclinação e o MPU");return;}

 if(batteryEnabled&&(!pack39(now)||batteryVoltage*100<=cut39)){end39("Confira a bateria");return;}
 if(!range39(now)&&!far40(now)){
  // An uncertain measurement never counts as free space or a side sample.
  if(!waiting43){
   waiting43=true;grace43=now;
   logPrintf("Explorador: conferir status=%d bruto=%d ultima=%d idade=%lu ms fase=%d",
    rangeStatus,raw29,lastMM40,(unsigned long)(now-lastRange40),roam39);
  }
  if(rangeStatus==5){end39("Falha interna do sensor de distância");return;}
  if(!tofFound||rangeStatus==252||rangeStatus==253||now-seen29>=450){
   end39("Sensor sem comunicação ou dados vencidos");return;
  }
  if(rangeStatus==3){end39("Objeto possivelmente muito próximo");return;}
  if(now-grace43>=1500){end39("Distância inconclusiva persistente");return;}
  if(!held43&&roam39==2&&lastRange40&&now-lastRange40<450&&!closing40&&
     (lastMM40>=800||(lastMM40>=400&&now-lastRange40<185))&&
     (rangeStatus==2||rangeStatus==4)&&raw29>=8190){
   status39="Retorno fraco · cautela";drive39(0,25,now);return;
  }
  if(!held43){
   int phase=roam39;
   if(motionMode)haltMotion();
   roam39=phase;held43=true;status39="Conferindo distância";
   samples39=0;nearest39=3000;
  }
  return;
 }
 if(waiting43){
  waiting43=false;
  if(held43){
   held43=false;
   if(roam39==1||roam39==4||roam39==6||roam39==8)beginNative31(GAIT_STAND);
   status39="Distância recuperada";
  }
 }
 int front40=far40(now)?raw29:distanceMM;
 uint32_t reading40=far40(now)?seen29:rangeAt;
 if(roam39==2)status39=far40(now)?"Além do limite · cautela":"Avançando";
 if(front40<100){end39("Objeto muito próximo para girar");return;}
 int phase=roam39;
 if(phase==2){
  if(front40<=300){
   if(now-stage39>6000)bumps39=0;
   if(++bumps39>3){end39("Passagem bloqueada");return;}
   base39=mapH;goal39=base39-32;state39(3,"Virando à esquerda",now);
  }else{
   if(!far40(now)&&now-advance39>5500&&abs(front40-left39)<30){
    if(++bumps39>3){end39("Sem progresso aparente");return;}
    base39=mapH;goal39=base39-32;state39(3,"Conferindo possível bloqueio",now);
   }else{
    if(far40(now)||abs(front40-left39)>=30){advance39=now;left39=front40;}
    drive39(0,far40(now)?35:60,now);
   }
  }
  return;
 }
 if(now-stage39>9500){end39("Tempo esgotado no giro ou apoio");return;}
 if(phase==3||phase==5||phase==7){
  float err=wrap27(goal39-mapH);
  if(fabsf(err)<=7){
   state39(phase+1,phase==3?"Medindo à esquerda":phase==5?"Medindo à direita":"Conferindo a saída",now);
  }else{drive39(err<0?-65:65,0,now);}
  return;
 }
 if(motionMode||now-stage39<300){sample39=reading40;return;}
 if(sample39==reading40)return;
 sample39=reading40;nearest39=min(nearest39,int(front40));
 if(++samples39<3)return;
 if(phase==4){
  left39=nearest39;goal39=base39+32;state39(5,"Virando à direita",now);return;
 }
 if(phase==6){
  side39=left39>nearest39;
  logPrintf("Explorador esquerda %d direita %d mm",left39,nearest39);
  bool boxed=max(left39,nearest39)<380;
  goal39=base39+(side39?-1:1)*(boxed?85:32);
  state39(7,boxed?"Tentando sair do bloqueio":side39?"Escolhi esquerda":"Escolhi direita",now);return;
 }
 if(nearest39<=350){
  if(phase==8){end39("Sem saída confirmada");return;}
  bumps39++;base39=mapH;goal39=base39-32;state39(3,"Procurando passagem",now);return;
 }
 advance39=now;left39=front40;state39(2,"Avançando",now);
}

// Battery decisions use independent averaged samples, not loop iterations.
void energy39(uint32_t now){
 static uint32_t last=0;
 static int count=0,previous=0;
 bool valid=pack39(now);
 if(parking39&&(!motionMode||!valid||!level39()||now-parked39>=2500)){
  logLine(motionMode?"Bateria: agachamento interrompido":"Bateria: agachamento concluído");
  stopAll();
 }
 if(!valid||previous!=cut39||now-last>2000){count=0;previous=cut39;}
 if(!valid||batteryAt==last)return;
 last=batteryAt;
 int cv=int(batteryVoltage*100+.5f);
 if(low39?cv<cut39+30:cv>cut39){count=0;return;}
 if(++count<3)return;
 count=0;low39=!low39;
 logPrintf("Bateria 2S %.2f V limite %.2f V baixa=%d",batteryVoltage,cut39*.01,low39);
 if(!low39){if(parking39)stopAll();status39="Bateria recuperada · parado";return;}
 bool rest=level39()&&explore<0&&!autoRunning&&!autoRecovering&&!training;
 for(int i=0;i<8;i++)rest=rest&&enabled[i]&&!cycling[i]&&validCalibration(cfg.servo[i]);
 navFinish("Bateria baixa");pauseAuto("Bateria baixa");pauseTraining("Bateria baixa");
 calibrating=false;clearWiFiChimes();joystickSeq++;haltMotion();explore=-1;
 status39="Exploração parada por bateria baixa";
 if(rest){beginNative31(6);parking39=true;parked39=now;}
 else stopAll();
 playSound(11);
}

void command() {
  httpCommands++;
  String op=server.arg("op");
  if(!acceptCommandClient(op))return;
  if(op=="cut39"){
   int v;
   if(!integerArg("delta",v)||v<640||v>760){respond(400,"Escolha entre 6,40 e 7,60 V.");return;}
   if(controlBusy()||low39){respond(409,"Pare e confira a bateria primeiro.");return;}
   if(!storageOK||nvPutInt("cut39",v)!=4){respond(500,"Falha ao salvar o limite na NVS.");return;}
   cut39=v;respond(200,"Limite da bateria salvo.");return;
  }
  if(low39&&op=="diag_visibility"){respond(200,"Bateria baixa.");return;}
  if(low39&&op!="stop"&&op!="halt"&&op!="diag_visibility"&&op!="hud34"&&op!="version38"){
   respond(409,"Bateria baixa. Confira a alimentação antes de retomar.");return;
  }
  if(low39&&op=="halt"){stopAll();respond(200,"Bateria baixa. Sinais interrompidos.");return;}
  if(roam39&&op!="stop"&&op!="halt"&&op!="zero_all"){
   if(op=="diag_visibility"){if(isController()&&server.arg("delta")=="0")end39("Página oculta");respond(200,status39);return;}
   if(op=="motion"||op=="joy")end39("Controle manual");
   else {respond(409,"Pare a exploração primeiro.");return;}
  }
  if(op=="roam39"){start39();return;}
  if(op=="threshold42"){
   int v;
   if(!integerArg("delta",v)||v<3||v>100){respond(400,"Use 3 a 100.");return;}
   if(controlBusy()||!apds40){respond(409,"Pare o KANI e confira o APDS.");return;}
   if(!storageOK||nvPutInt("apTh42",v)!=4){respond(500,"Falha na NVS.");return;}
   threshold42=v;peak42=0;
   apds40=setupReg41(0xa0,v)&&setupReg41(0xa1,v/2);
   respond(apds40?200:500,apds40?"Limiar salvo.":diag41);return;
  }
  if(op=="flip41"){
   int v;
   if(!integerArg("delta",v)||v<0||v>7){respond(400,"Orientação inválida.");return;}
   if(controlBusy()||joystickActive){respond(409,"Pare o KANI para mudar os gestos.");return;}
   if(v!=flip41&&(!storageOK||nvPutInt("flip41",v)!=4)){respond(500,"Falha ao salvar orientação.");return;}
   flip41=v;respond(200,"Orientação salva.");return;
  }
  if(op=="version38"){
   int v;
   if(!integerArg("delta",v)||v<0||v>1){respond(400,"Escolha inválida.");return;}
   Face32::showVersion38=v;
   bool saved=storageOK&&nvPutInt("top38",v)==4;
   respond(200,saved?"Preferência salva.":"Aplicado só em RAM. Confira a NVS.");return;
  }
  if(op=="hud34"){
   int v;
   if(!integerArg("delta",v)||v<0||v>3){respond(400,"Rodapé inválido.");return;}
   Face32::hud=v;
   bool saved=storageOK&&nvPutInt("hud34",v)==4;
   respond(200,saved?"Rodapé salvo.":"Rodapé aplicado só em RAM. Confira a NVS.");return;
  }
  if(op=="face32"||op=="look32"){
   int v;
   if(!integerArg("delta",v)||v<0||v>(op=="face32"?4:13)){respond(400,"Opção inválida.");return;}
   if(op=="face32"){
    Face32::cfg=v;Face32::preview=0;Face32::applied=-1;
    bool saved=storageOK&&nvPutInt("face32",v)==4;
    respond(200,saved?"Display configurado.":"Aplicado só em RAM. Verifique a NVS.");
   }else{
    if(!Face32::cfg){respond(409,"Ative o display.");return;}
    faceFor42=4000;Face32::preview=v;Face32::previewAt=millis();Face32::react35(v);respond(200,v?"Teste por 4 s.":"Olhos automáticos.");
   }
   return;
  }
  if(special29(op))return;
  if(navCommand(op))return;
  if(command28(op))return;
  if(op=="zero_all") {
    joystickSeq++;pauseAuto("Pausado: todos em zero.");cancelTraining("Treino interrompido: todos em zero.");calibrating=false;haltMotion();explore=-1;
    for(int i=0;i<8;i++)if(!enableServo(i)){stopAll();respond(500,"Falha PWM.");return;}
    startMotion(9);respond(200,"Todos em zero.");return;
  }
  if(op=="stop") {clearWiFiChimes();joystickSeq++;pauseAuto("Pausado pelo usuario; progresso preservado.");cancelTraining("Teste interrompido pelo usuario.");calibrating=false;stopAll();respond(200,"Sinais interrompidos. A energia dos servos continua ligada.");return;}
  if(op=="halt") {clearWiFiChimes();joystickSeq++;pauseAuto("Pausado pelo usuario; progresso preservado.");cancelTraining("Teste interrompido pelo usuario.");calibrating=false;haltMotion();respond(200,"Movimentos parados. Posicao mantida.");return;}
  if(op=="horn") {
    if(!buzzerOK){respond(409,"Buzzer indisponivel.");return;}
    if(!soundEnabled){respond(409,"Ative Sons na aba Configuracao para usar a buzina.");return;}
    playSound(6);respond(200,"Bi-bi!");return;
  }
  bool joy=op=="joy";int joyMode=0,joyInputX=0,joyInputY=0,joyInputPower=0;
  if(joy) {
    int v;String sequence=server.arg("seq");
    if(!integerArg("delta",v)||(v!=0&&v!=1&&v!=2&&v!=3&&v!=4&&v!=10&&v!=11)||!sequence.length()||sequence.length()>9){respond(400,"Joystick invalido.");return;}
    for(unsigned int k=0;k<sequence.length();k++)if(sequence[k]<'0'||sequence[k]>'9'){respond(400,"Sequencia invalida.");return;}
    uint32_t seq=(uint32_t)sequence.toInt();
    if(seq<=joystickSeq){respond(409,"Comando antigo de joystick descartado.");return;}
    if(server.hasArg("x")||server.hasArg("y")) {
     if(!integerArg("x",joyInputX)||!integerArg("y",joyInputY)||abs(joyInputX)>100||abs(joyInputY)>100){respond(400,"Eixos invalidos (-100..100).");return;}
    } else {
     joyInputY=v==1?100:v==2?-100:0;joyInputX=v==10||v==3?-100:v==11||v==4?100:0;
    }
    if(abs(joyInputX)<8)joyInputX=0;if(abs(joyInputY)<8)joyInputY=0;
    joyInputPower=constrain(int(lroundf(sqrtf(float(joyInputX*joyInputX+joyInputY*joyInputY)))),0,100);
    joyMode=joyInputY>0?1:joyInputY<0?2:joyInputX<0?3:joyInputX>0?4:0;
    joystickSeq=seq;v=joyMode;
    if(v==0){navRecord(0,0,false);if(joystickActive||(!training&&!calibrating&&motionMode))haltMotion();respond(200,"Joystick parado.");return;}
    op="motion";
  }
  if(op=="sound_stop"){clearWiFiChimes();stopSound();respond(200,"Som parado.");return;}
  if(op=="sound_enabled") {
    int v;if(!integerArg("delta",v)||(v!=0&&v!=1)){respond(400,"Opcao invalida.");return;}
    soundEnabled=v==1;if(!soundEnabled){clearWiFiChimes();stopSound();}markDirty();respond(200,"Preferencia de som salva automaticamente.");return;
  }
  if(op=="sound") {
    int v;if(!integerArg("delta",v)||v<0||v>=6){respond(400,"Som invalido.");return;}
    if(!soundEnabled||!buzzerOK){respond(409,"Ative o som e confira o buzzer no Serial.");return;}
    playSound(v);respond(200,"Tocando.");return;
  }
  if(sensorCommand(op))return;
  if(op=="amplitude") {
    int v;if(!integerArg("delta",v)||v<5||v>100){respond(400,"Amplitude invalida.");return;}
    if(motionMode){respond(409,"Pare o movimento antes de mudar a amplitude.");return;}
    amplitude=v;markDirty();respond(200,"Amplitude salva automaticamente.");return;
  }
  if(op=="motion") {
    int v;if(!integerArg("delta",v)||v<1||v>MOTION_LAST||v==GAIT_STAND){respond(400,"Movimento invalido.");return;}
    if(gaitTiltLatched){respond(409,"Nivele o corpo e libere a marcha apos inclinacao.");return;}
    if(joy)v=joyMode;
    int requested=v;
    if(explore!=-1){respond(409,"Encerre a exploracao primeiro.");return;}
    for(int j=0;j<8;j++)if(cfg.servo[j].zero<=cfg.servo[j].low||cfg.servo[j].zero>=cfg.servo[j].high){respond(409,String("Confira sinal e limites de ")+NAMES[j]);return;}
    if(extra.guard&&imuFound&&extra.calibrated&&(!imuFresh||fabs(roll)>30||fabs(pitch)>30)){respond(409,"MPU sem leitura ou inclinacao excessiva.");return;}
    for(int j=0;j<8;j++)if(!enableServo(j)){stopAll();respond(500,"Falha ao reativar os servos.");return;}
    alertMessage="";
    if(!(joy&&joystickActive&&motionMode==v))startMotion(v);
    joystickActive=joy;joystickDirection=joy?requested:0;if(joy){joystickAt=millis();if(abs(joystickX)>=8&&abs(joyInputX)<8){yawAngle=filteredYawRate=headingTrim=headingGoal=0;}joystickX=joyInputX;joystickY=joyInputY;joystickPower=joyInputPower;navRecord(joystickX,joystickY,false);}
    respond(200,String("Iniciado: ")+MOTIONS[requested]);return;
  }
  if(motionMode && op!="speed" && op!="save") {respond(409,"Pare o movimento antes de calibrar ou iniciar ciclos.");return;}
  if(op=="speed") {
    int value;
    if(!integerArg("delta",value)||value<1||value>100) {respond(400,"Velocidade invalida (1..100).");return;}
    speedStep=value;markDirty();
    respond(200,"Velocidade aplicada. Salvamento automatico.");return;
  }
  if(op=="save") {bool ok=saveSettings();respond(ok?200:500,ok?"Configuracoes salvas.":"Falha ao salvar.");return;}
  if(op=="group_stop") {stopCycles();respond(200,"Ciclo parado.");return;}
  if(op=="group_start") {
    if(explore!=-1) {respond(409,"Encerre a exploracao primeiro.");return;}
    if(!selectedMask) {respond(400,"Selecione pelo menos uma articulacao.");return;}
    for(int j=0;j<8;j++) if(selectedMask&(1<<j)) {
      if(cfg.servo[j].low==cfg.servo[j].high) {respond(409,String("Verifique o sinal e os limites de ")+NAMES[j]);return;}
    }
    for(int j=0;j<8;j++)if((selectedMask&(1<<j))&&!enableServo(j)){stopAll();respond(500,"Falha ao reativar os servos.");return;}
    stopCycles();
    for(int j=0;j<8;j++) if(selectedMask&(1<<j)) {cycling[j]=true;target[j]=endpoint(j,true);}
    respond(200,"Ciclo iniciado nas articulacoes selecionadas.");return;
  }
  int i;
  if(!integerArg("id",i)||i<0||i>7) {respond(400,"Servo invalido.");return;}
  Calibration &c=cfg.servo[i];
  if(op=="select" || op=="invert" || op=="focus") {
    int value=0;
    if(op!="focus" && (!integerArg("delta",value)||(value!=0&&value!=1))) {respond(400,"Opcao invalida.");return;}
    if(op=="focus") focusServo=i;
    if(op=="select") {
      selectedMask=value?(selectedMask|(1<<i)):(selectedMask&~(1<<i));
      if(!value && cycling[i]) {cycling[i]=false;target[i]=pos[i];}
    }
    if(op=="invert") {
      if(cycling[i] || pos[i]!=target[i]) {respond(409,"Pare o movimento antes de inverter o sentido.");return;}
      invertedMask=value?(invertedMask|(1<<i)):(invertedMask&~(1<<i));
    }
    if(op=="invert"){invalidatePosture();bestReady=false;learned={};useLearned=false;}
    markDirty();respond(200,"Opcao aplicada. Salvamento automatico.");return;
  }
  if(op=="goto_first") op=firstIsLow(i)?"goto_min":"goto_max";
  if(op=="goto_second") op=firstIsLow(i)?"goto_max":"goto_min";
  if(op=="mark_first") op=firstIsLow(i)?"min":"max";
  if(op=="mark_second") op=firstIsLow(i)?"max":"min";
  if(op=="cycle_stop") {
    cycling[i]=false;target[i]=pos[i];
    respond(200,"Movimento parado. Servo mantem a posicao.");return;
  }
  if(op=="off") {disableServo(i);if(explore==i) explore=-1;respond(200,"Sinal desligado.");return;}
  if(op=="on") {
    if(explore!=-1) {respond(409,"Encerre a exploracao primeiro.");return;}
    bool ok=enableServo(i);if(ok)target[i]=c.zero;
    respond(ok?200:500,ok?"Servo ativo no zero.":"Falha no PWM."); return;
  }
  if(!enabled[i]) {
    bool movement=op=="step"||op=="zero"||op=="goto_min"||op=="goto_max"||op=="cycle_start"||op=="explore";
    if(!movement){respond(409,"Envie um movimento antes de marcar a posicao.");return;}
    if(explore!=-1&&explore!=i){respond(409,"Finalize a exploracao da outra articulacao.");return;}
    if(!enableServo(i)){respond(500,"Falha ao reativar o servo.");return;}
  }
  if(op=="explore") {
    if(explore!=-1 && explore!=i) {respond(409,"Finalize o outro servo primeiro.");return;}
    if(explore==i) {
      if(pos[i]<c.low||pos[i]>c.high||target[i]!=pos[i]) {respond(409,"Marque um limite ou retorne para dentro da faixa antes de encerrar.");return;}
      explore=-1;
    } else {
      // Apenas o servo selecionado pode receber novos movimentos neste modo.
      for(int j=0;j<8;j++) {cycling[j]=false;target[j]=pos[j];}
      explore=i;
    }
    respond(200,explore==i?"Exploracao ativa: pequenos passos, sem procurar batentes!":"Limites ativos.");return;
  }
  if(explore!=-1 && explore!=i) {respond(409,"Outro servo esta em exploracao.");return;}
  if(op=="goto_min" || op=="goto_max" || op=="cycle_start") {
    if(explore!=-1) {respond(409,"Encerre a exploracao antes deste movimento.");return;}
    if(op=="cycle_start" && c.low==c.high) {respond(409,"Minimo e maximo precisam ser diferentes.");return;}
    cycling[i]=(op=="cycle_start");
    target[i]=(op=="goto_max")?c.high:c.low;
    respond(200,cycling[i]?"Ciclo minimo -> maximo -> minimo iniciado.":"Movendo ao limite configurado.");return;
  }
  if(cycling[i] && op!="zero") {respond(409,"Pare o ciclo antes de calibrar este servo.");return;}
  if(op=="step") {
    int delta;
    if(!integerArg("delta",delta)||(delta!=5&&delta!=-5&&delta!=10&&delta!=-10&&delta!=50&&delta!=-50&&delta!=100&&delta!=-100)) {respond(400,"Passo invalido.");return;}
    // Nao acumular cliques enquanto um movimento ainda esta em andamento.
    if(pos[i]!=target[i]) {respond(409,"Aguarde o movimento terminar.");return;}
    int lo=explore==i?HARD_MIN:c.low, hi=explore==i?HARD_MAX:c.high;
    int next=constrain(pos[i]+delta,lo,hi);
    if(next==pos[i]) {respond(409,"Limite atingido. Nenhum movimento enviado.");return;}
    target[i]=next;respond(200,"Movendo.");return;
  }
  if(op=="zero") {cycling[i]=false;target[i]=c.zero;respond(200,"Indo ao zero.");return;}
  if(pos[i]!=target[i]) {respond(409,"Aguarde o movimento terminar.");return;}
  if(op=="markzero") {
    if(pos[i]<c.low||pos[i]>c.high) {respond(409,"O zero precisa ficar dentro dos limites.");return;}
    c.zero=pos[i];invalidatePosture();bestReady=false;learned={};useLearned=false;markDirty();
  } else if(op=="min"||op=="max") {
    if(explore!=i) {respond(409,"Ative a exploracao para marcar limites.");return;}
    if(op=="min") {
      if(pos[i]>c.zero) {respond(409,"Esta extremidade deve ficar do outro lado do zero. Confira Inverter sentido.");return;}
      c.low=pos[i];
    } else {
      if(pos[i]<c.zero) {respond(409,"Esta extremidade deve ficar do outro lado do zero. Confira Inverter sentido.");return;}
      c.high=pos[i];
    }
    markDirty();
  } else {respond(400,"Comando desconhecido.");return;}
  invalidatePosture();bestReady=false;learned={};useLearned=false;markDirty();respond(200,"Posicao marcada. Salvamento automatico.");
}

const char PAGE[] PROGMEM = R"KANIHTML(
<!DOCTYPE html>
<html lang="pt-BR"><meta charset="utf-8"/><meta content="width=device-width,initial-scale=1" name="viewport"/><title>KANI · Calibração</title>
<style>body{font:16px system-ui;background:#101823;color:#edf2fa;max-width:1400px;margin:auto;padding:16px}h1{font-size:26px}p{line-height:1.5;color:#c4d0df}section{background:#1c2939;border-radius:14px;padding:16px;margin:16px 0}button,select{font:inherit;border:0;border-radius:8px;padding:11px;margin:4px;background:#30475f;color:white;cursor:pointer}button:disabled{opacity:.4;cursor:default}.stop{background:#ba293d;font-weight:bold}.top{position:sticky;top:0;background:#101823;padding:10px 0;z-index:2}.stopActions{display:flex;gap:8px}.top .stopActions button{flex:1;min-width:0;font-size:14px;padding:9px 6px;margin:0}#msg{min-height:24px;padding:8px;color:#ffe29b}.ok{background:#196b60}.big{font-size:23px;color:#71e0cf}.hint,small{font-size:13px;color:#bac8da}table{width:100%;border-collapse:collapse;font-size:14px}td,th{padding:10px 8px;text-align:center;border-bottom:1px solid #344459}td.name{text-align:left;min-width:210px}input[type=checkbox]{width:22px;height:22px;accent-color:#38c9b1}input[type=range]{width:100%;height:32px}.active{background:#203e43}.wrap{overflow-x:auto}.grid{display:flex;flex-wrap:wrap}label{cursor:pointer}#joyPad{width:min(72vw,280px);height:min(72vw,280px);margin:24px auto;position:relative;border-radius:50%;background:radial-gradient(circle,#34516a,#162638);border:2px solid #62869e;touch-action:none;user-select:none;cursor:grab}#joyKnob{position:absolute;width:70px;height:70px;left:calc(50% - 35px);top:calc(50% - 35px);border-radius:50%;background:#63dac6;box-shadow:0 4px 18px #0007;pointer-events:none}#joyPad span{position:absolute;pointer-events:none;font-size:13px}#joyText{text-align:center}.horn{display:block;margin:12px auto;background:#a66c16;font-size:22px;min-width:180px}.joykeys{justify-content:center}details{background:#1c2939;border-radius:12px;margin:12px 0;padding:14px}summary{cursor:pointer;font-weight:600;padding:8px}details>div,details>section{margin-top:14px}nav{display:flex;gap:8px}nav button{flex:1;margin:4px 0}#movement button{min-height:48px}#joyBattery{text-align:center}nav{flex-wrap:wrap}nav button{min-width:96px;padding:10px 6px}.map27{max-width:850px;margin:12px auto}.map27 canvas{width:100%;display:block;border-radius:12px;touch-action:none;background:#101923}.map27 p{margin:8px 0;font-size:14px}.map27 output,#info27{display:block;color:#70e5d2;padding:8px 0;font-variant-numeric:tabular-nums}.map27 button{min-height:42px}#teachDock #joyPad{width:min(52vw,210px);height:min(52vw,210px);margin:12px auto}#tape27{width:90px}#teachDock{touch-action:none}@media(max-width:580px){nav{gap:3px}nav button{min-width:30%;font-size:14px}.map27{padding:10px}}#tab28{flex:1.55;min-width:145px}
#lab28{max-width:920px;margin:auto}
#pads28{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:6px}
#pads28 article{border-radius:12px;background:#162434;border:1px solid #395266;padding:9px;min-width:0}
#pads28 h3{font-size:14px;text-align:center;margin:2px 0 6px}
.axes28{display:flex;align-items:center;gap:5px;justify-content:center}
.h28,.v29{display:flex;align-items:center;flex-direction:column;gap:2px}
.h28{flex:1;min-width:0}.v29{flex:none;width:48px}
#pads28 output{color:#7df3a8;font:bold 18px monospace}
#pads28 input{display:block;accent-color:#56b8ff;touch-action:none;margin:0;cursor:pointer;min-width:0}
#pads28 .v29 input{writing-mode:vertical-lr;direction:rtl;width:34px;height:112px}
#pads28 small{font-size:12px;color:#bcd5f4}
#lab28 .fields28{display:flex;align-items:end;gap:8px;flex-wrap:wrap;margin:10px 0}
#lab28 input:not([type=range]),#lab28 select,#transfer28{background:#101923;color:#fff;padding:9px;border:1px solid #52657a;border-radius:8px;font:inherit;box-sizing:border-box;max-width:100%}
#lab28 input[type=number]{width:98px;display:block}
#lab28 button{font-size:14px;min-height:40px;margin:3px}
#lab28 #transfer28{width:100%;font:13px monospace}#status28,#notice28{color:#81e7cd}
#steps28 article{border-left:3px solid #519bc8;background:#13202f;padding:9px;margin:9px 0;border-radius:6px}
#steps28 article.live28{border-color:#68eb9b;background:#213b40}
#steps28 code{display:block;overflow-wrap:anywhere;color:#9addff;margin:6px 0}
@media(max-width:510px){#lab28 section{padding:8px}#pads28 article{padding:5px 2px}#pads28 h3{font-size:12px}#pads28 .v29{width:40px}#pads28 small{font-size:10px}#pads28 output{font-size:15px}.axes28{gap:0}}
nav button#tab29{min-width:116px}#sounds29{max-width:880px;margin:auto}#sounds29 input,#sounds29 select,#configurationPanel #profile29,#configurationPanel #limit29,#signal29,#pre29,#final29{padding:9px;font:inherit;color:#eaf4ff;background:#111e2d;border:1px solid #526680;border-radius:8px;max-width:100%;box-sizing:border-box}#sounds29 input[type=number],#limit29,#signal29{width:105px;display:block}#sounds29 .fields28,#configurationPanel .fields28{display:flex;flex-wrap:wrap;gap:10px;align-items:end;margin:12px 0}.scroll29{overflow-x:auto;max-width:100%}.scroll29 article,#steps28 article{display:flex;align-items:center;gap:5px;white-space:nowrap;min-width:max-content;margin:3px 0;padding:4px;background:#13202f;border-radius:5px}.scroll29 b{min-width:28px;text-align:center;color:#81e7cd}.scroll29 code,#steps28 code{margin:0 5px;overflow-wrap:normal;font-size:13px;font-variant-numeric:tabular-nums}.scroll29 code:first-of-type{min-width:140px}#steps28 code:last-of-type{min-width:325px}#lab28 .scroll29 select{width:128px;padding:5px;font-size:13px}.scroll29 button,#lab28 .scroll29 button{margin:0;min-height:34px;min-width:34px;font-size:18px;padding:4px}.scroll29 button:last-child{color:#ff959d}#steps28 article.live28{background:#184d42}#feedback29{color:#81e7cd}#lab28 #saved28{max-width:100%}</style>
<div id="warn39" role="alert" style="color:#ffb269"></div><h1>KANI · Seu pequeno robô <small>v43</small></h1>
<div class="top"><div class="stopActions"><button class="stop" onclick="send('stop')">parar sinal</button><button class="ok" onclick="send('halt')">parar movimentos</button><button onclick="send('zero_all')">todos em zero</button></div><div id="connection" role="status">Conectando…</div><div id="msg" role="status">Conectando…</div><small id="controllerInfo"></small><button hidden="" id="releaseGait" onclick="send('clear_alert')">Liberar marcha após inclinação</button></div>
<nav><button id="tabJoy" onclick="showTab(3)">Joystick</button><button id="tabMove" onclick="showTab(true)">Movimentos</button><button id="tabDraw" onclick="showTab(4)">Desenhar</button><button id="tabTeach" onclick="showTab(5)">Aprender</button><button id="tab28" onclick="showTab(6)">Editor de Movimentos</button><button id="tab29" onclick="showTab(7)">Editor de Sons</button><button id="tabScene31" onclick="showTab(9)">Editor de Cenas</button><button id="tab31" onclick="showTab(8)">Laboratório de Sensores</button><button id="tabCal" onclick="showTab(false)">Configuração</button></nav><div hidden id="scene31"><section><h2>Editor de Cenas</h2>
<style>#scene31 .fields28{display:flex;flex-wrap:wrap;gap:10px;align-items:end}#scene31 input,#scene31 select{display:block;padding:9px;max-width:100%;background:#101c2d;color:white;border:1px solid #526680;border-radius:7px}#scene31 input[type=number]{width:112px}#scene31 article{background:#13202f;border-left:3px solid #5ac7b4;padding:8px;margin:8px 0}#scene31 article.running32{background:#124933;border-color:#66ff99;color:#acffbf;box-shadow:inset 0 0 0 1px #50d983}#scene31 [hidden]{display:none}</style>
<p id="live31"></p>
<div class="fields28">
<label>Bloco<select id="kind31" onchange="type31()"><option value="0">Executar</option><option value="1">IF · Se</option><option value="2">WHILE · Enquanto</option></select></label>
<label id="sensorField31">Sensor<select id="metric31"></select></label>
<label id="opField31">Comparação<select id="op31"><option>&lt;</option><option>≤</option><option>&gt;</option><option>≥</option></select></label>
<label id="valueField31">Valor<input id="value31" type="number" step="any" value="50"></label>
<label id="timeField31">Limite (ms)<input id="timeout31" type="number" min="0" max="30000" value="8000"></label>
<label>Executar<select id="yes31"></select></label><label id="noField31">Senão<select id="no31"></select></label></div>
<p id="explain31"></p><button class="ok" onclick="appendScene31()">+ Adicionar bloco</button>

<button onclick="refresh29()">Atualizar lista</button>
<div id="blocks31"></div>
<button class="ok" onclick="runScene31()">▶ Executar cena</button><button class="stop" onclick="send('halt')">■ Parar</button><button onclick="resetScene31()">Nova cena</button>
<p id="info31" role="status"></p>
<div class="fields28"><input id="sceneName31" maxlength="48" placeholder="Nome da cena"><button onclick="saveScene31()">Salvar no KANI</button>
<select id="saved31" aria-label="Cenas salvas"></select><button onclick="loadScene31()">Carregar</button><button onclick="remove29('c')">Excluir</button>
<button onclick="exportScene31()">Exportar JSON</button><label>Importar JSON<input type="file" accept=".json" onchange="loadScene31(this)"></label></div>
<p class="hint">Cada bloco guarda uma cópia dos movimentos. Até 40 etapas somando os dois caminhos e 256 notas. Sem alvo válido, a cena presume caminho livre. Isso pode ocultar um obstáculo. Abaixo do alcance mínimo, considera 0 cm. Falha do sensor, perda de contato ou limite do WHILE interrompem a cena. Mantenha esta aba aberta. Teste em piso plano, longe de bordas. O feixe frontal não identifica escadas.</p></section></div>
<div id="sensorLab31" hidden><section>
<style>
#sensorLab31 canvas{width:100%;height:220px;background:#0a1522;border-radius:10px}
#sensorLab31 table{width:100%;min-width:0;font-size:14px;font-variant-numeric:tabular-nums}
#sensorLab31 td,#sensorLab31 th{text-align:right;padding:6px}
#sensorLab31 td:first-child,#sensorLab31 th:first-child{text-align:left}
#sensorLab31 input{width:auto}#builder31 [hidden]{display:none}
#builder31 select{max-width:220px}#builder31{padding:10px;background:#142436;border-radius:10px}
</style>
<h2>Laboratório de Sensores</h2>
<section><h3>APDS-9960 · Luz e gestos</h3><p id="info41"></p>
<div id="opt41" style="display:grid;grid-template-columns:repeat(auto-fit,minmax(140px,1fr));gap:8px"></div>
<p id="stats42"></p><label>Limiar de entrada (3 a 100) <input id="threshold42" type="number" min="3" max="100" value="15"></label>
<button onclick="send('threshold42',Number($('threshold42').value))">Salvar limiar</button>
<p id="fifo41"></p><p id="last41"></p>
<small>Valores brutos. Passe a mão diante do sensor com o KANI parado. Os quatro canais mostram a última amostra física de gesto. A orientação em Configuração afeta o gesto reconhecido.</small></section>
<button class="ok" id="freeze31" onclick="freeze31Change()">Congelar</button>
<button onclick="clearLab31()">Zerar histórico</button><button onclick="csv31()">Exportar CSV</button>
<p id="labStatus31"></p><canvas id="chart31" width="940" height="380"></canvas>
<p class="hint">Últimos 10 s · escala vertical comum. Marque os canais que deseja comparar. Mínimo e máximo desde o início da coleta. O CSV inclui todos os canais das últimas 6.000 amostras recebidas.</p>
<div style="overflow:auto"><table><thead><tr><th>Canal</th><th>Atual</th><th>Mín.</th><th>Máx.</th></tr></thead><tbody id="channels31"></tbody></table></div>
<p class="hint">Eixos conforme a orientação configurada. Aceleração inclui gravidade. Aceleração angular estimada pela variação do giroscópio. Yaw relativo após calibração, sujeito a deriva. Temperatura interna do MPU. — indica leitura indisponível. Congelar afeta só este painel.</p>
</section></div>
<div hidden id="sounds29"><section><h2>Editor de Sons</h2><label>Originais do KANI <select id="factoryS31"></select></label>
<button onclick="displaySound29(factoryS31[+$('factoryS31').value])">Abrir original</button>
<button class="stop" onclick="if(confirm('Limpar as notas do editor? Os arquivos salvos serão mantidos.')){notes29=[];editing29=-1;$('soundName29').value='';soundList29()}">Novo som</button>
<div class="fields28">
<label>Nota <select id="pitch29" onchange="pitch29Change()"></select></label>
<label>Oitava <input id="oct29" type="number" min="2" max="7" value="4" onchange="pitch29Change()"></label>
<label>Hz <input id="hz29" type="number" min="40" max="5000" value="440" oninput="$('pitch29').value=''"></label>
<label>Duração (ms) <input id="ms29" type="number" min="10" max="10000" value="200"></label>
<label>Pausa (ms) <input id="gap29" type="number" min="0" max="10000" value="0"></label>
</div>
<button onclick="hear29([tone29()])">▷ Testar</button><button class="ok" onclick="add29()">+ Adicionar</button><button id="update29" disabled onclick="add29(true)">Atualizar nota</button>
<div class="scroll29" id="tones29"></div>
<div class="fields28"><label>Andamento (%) <input id="tempo29" type="number" min="50" max="200" value="100"></label>
<button class="ok" onclick="hear29(notes29)">▶ Reproduzir</button><button class="stop" onclick="send('sound_stop')">■ Parar som</button></div>
<p id="feedback29" role="status"></p>
<input id="soundName29" maxlength="48" placeholder="Nome do som"><button onclick="saveSound29()">Salvar no KANI</button>
<div><select id="bank29" aria-label="Sons no KANI"></select><button onclick="loadSound29()">Carregar</button><button onclick="rename29('s')">Renomear</button><button onclick="remove29('s')">Excluir</button></div>
<button onclick="exportSound29()">Exportar JSON</button><label>Importar JSON <input type="file" accept=".json,application/json" onchange="importSound29(this)"></label>
<p class="hint">Até 128 notas. O buzzer do GPIO12 toca uma nota por vez. Vincule os sons salvos às etapas no Editor de Movimentos. Para renomear, selecione o som e digite o novo nome.</p>
<p id="spaceS29"></p><button onclick="refresh29()">Atualizar lista</button></section></div>
<div id="lab28" hidden><section><div id="pads28"><article><h3>Frente esquerda</h3><div class="axes28"><div class="h28"><output id="num28_0">0</output><input type="range" aria-label="Frente esquerda • Rotação" min="-100" max="100" step="1" value="0" disabled id="axis28_0" oninput="axis28(0,this.value)"><small>← Trás · Frente →</small></div><div class="v29"><small>↑ Cima</small><input type="range" aria-label="Frente esquerda • Elevação" min="-100" max="100" step="1" value="0" disabled id="axis28_1" oninput="axis28(1,this.value)"><small>↓ Baixo</small><output id="num28_1">0</output></div></div></article><article><h3>Frente direita</h3><div class="axes28"><div class="v29"><small>↑ Cima</small><input type="range" aria-label="Frente direita • Elevação" min="-100" max="100" step="1" value="0" disabled id="axis28_3" oninput="axis28(3,this.value)"><small>↓ Baixo</small><output id="num28_3">0</output></div><div class="h28"><output id="num28_2">0</output><input type="range" aria-label="Frente direita • Rotação" min="-100" max="100" step="1" value="0" disabled id="axis28_2" oninput="axis28(2,this.value)"><small>← Trás · Frente →</small></div></div></article><article><h3>Traseira esquerda</h3><div class="axes28"><div class="h28"><output id="num28_4">0</output><input type="range" aria-label="Traseira esquerda • Rotação" min="-100" max="100" step="1" value="0" disabled id="axis28_4" oninput="axis28(4,this.value)"><small>← Trás · Frente →</small></div><div class="v29"><small>↑ Cima</small><input type="range" aria-label="Traseira esquerda • Elevação" min="-100" max="100" step="1" value="0" disabled id="axis28_5" oninput="axis28(5,this.value)"><small>↓ Baixo</small><output id="num28_5">0</output></div></div></article><article><h3>Traseira direita</h3><div class="axes28"><div class="v29"><small>↑ Cima</small><input type="range" aria-label="Traseira direita • Elevação" min="-100" max="100" step="1" value="0" disabled id="axis28_7" oninput="axis28(7,this.value)"><small>↓ Baixo</small><output id="num28_7">0</output></div><div class="h28"><output id="num28_6">0</output><input type="range" aria-label="Traseira direita • Rotação" min="-100" max="100" step="1" value="0" disabled id="axis28_6" oninput="axis28(6,this.value)"><small>← Trás · Frente →</small></div></div></article></div>
<p class="hint">Posições comandadas em % do curso calibrado. Zero no centro de cada servo. Arraste e solte para manter. Frente e cima são positivas.</p>
<div class="grid"><button onclick="copy28()">Copiar posições</button><button onclick="savePose28()">Salvar pose</button><button onclick="send('zero_all')">Todos em zero</button></div>
</section><section><h2>Editor de movimentos</h2><div class="fields28"><label>Originais do KANI <select id="factoryM31"></select></label>
<button onclick="apply28(clone31(factoryM31[+$('factoryM31').value]))">Abrir original</button>
<button onclick="new31()">Novo movimento</button></div>
<p class="hint">Originais na memória do firmware. Abra um modelo para editar e exportar. Salve uma cópia no KANI para criar um botão em Movimentos.</p>
<details id="builder31"><summary>+ Ação do KANI</summary>
<label>Ação <select id="do31"></select></label>
<button onclick="add31()">Adicionar ação</button><button hidden id="update31" onclick="add31(true)">Aplicar à etapa</button>
<p class="hint">Use Duração e Pausa abaixo. A duração controla poses e ações repetitivas. Gestos de uma vez terminam naturalmente. Para combinar estes movimentos com sensores, use Editor de Cenas.</p></details>

<div class="fields28"><label>Duração (ms)<input id="ms28" type="number" min="100" max="30000" value="700"></label><label>Pausa (ms)<input id="pause28" type="number" min="0" max="30000" value="150"></label><button class="ok" onclick="add28()">+ Adicionar posição</button></div>
<p class="hint">Até 40 etapas. Os servos chegam juntos. A velocidade geral pode aumentar a duração. Para editar uma pose, teste a etapa, ajuste os controles e use Atualizar.</p>
<div class="scroll29" id="steps28"></div>
<div class="fields28"><label>Ciclos<input id="loops28" type="number" min="1" max="999" value="1"></label><label><input id="forever28" type="checkbox"> Contínuo</label><label>Velocidade (%)<input id="rate28" type="number" min="25" max="300" value="100"></label></div>
<button class="ok" onclick="play28()">▶ Reproduzir</button><button class="stop" onclick="send('halt')">■ Parar</button>
<p id="status28" role="status"></p><p id="notice28" role="status"></p>
<div class="fields28"><input id="name28" maxlength="48" placeholder="Nome do movimento"><button onclick="save28()">Salvar no KANI</button></div>
<select id="saved28" aria-label="Movimentos salvos"></select><button onclick="load28()">Carregar</button><button onclick="rename29('m')">Renomear</button><button onclick="remove29('m')">Excluir</button>
<p id="spaceM29"></p>
<button onclick="export28()">Exportar JSON</button><button onclick="import28()">Importar texto</button><label> Abrir JSON <input type="file" accept=".json,application/json" onchange="file28(this)"></label>
<textarea rows="4" id="transfer28" placeholder="Posições ou sequência em JSON"></textarea></section></div>
<div hidden id="drawPanel"><section class="map27"><h2>Desenhar</h2>
<p>Arraste a partir da seta ou toque para criar trechos. Cada quadrado mede 10 cm na escala inicial.</p>
<canvas id="mapDraw" width="900" height="600"></canvas>
<output id="drawInfo"></output>
<div class="grid"><button class="ok" id="go27" onclick="go27()">Executar</button><button class="stop" onclick="send('halt')">Parar</button><button onclick="undo27()">Desfazer</button><button onclick="clear27()">Limpar desenho</button><button onclick="send('nav_home')">Zerar mapa</button></div>
<p>Azul · plano &nbsp; Vermelho · trilha estimada. A seta usa o MPU e os ciclos das patas. A patinação altera a distância. Supervisione em piso livre, sem detecção de obstáculos.</p></section></div>
<div hidden id="teachPanel"><section class="map27"><h2>Aprender percurso</h2>
<canvas id="mapTeach" width="900" height="450"></canvas><output id="teachInfo"></output>
<div class="grid"><button id="rec27" onclick="send('nav_rec')">● Gravar</button><button id="end27" onclick="finish27()">Finalizar</button><button class="stop" onclick="send('halt')">Parar</button></div>
<div id="teachDock"></div>
<div class="grid"><button id="align27" onclick="send('nav_align')">Alinhar origem</button><button class="ok" id="play27" onclick="send('nav_play')">▶ Reproduzir</button></div>
<p>Grave com um joystick e finalize. Recoloque o KANI na mesma posição e direção antes de alinhar a origem. Azul · ensinado &nbsp; Vermelho · reprodução estimada. Até 3 min ou 639 comandos diferentes. Uma gravação em RAM até desligar ou gravar outra. Mantenha a marcha original e o caminho livre.</p></section></div><div hidden="" id="configurationPanel"><details><summary>Display e olhos · ST7789</summary><section>
<div class="fields28"><label>Orientação <select id="display32" onchange="send('face32',this.value)"><option value="0">Desligado</option><option value="1">Vertical 0°</option><option value="2">Horizontal 90°</option><option value="3">Vertical 180°</option><option value="4">Horizontal 270°</option></select></label>
<label>Expressão <select id="look32"><option value="0">Automático</option><option value="1">Neutro</option><option value="2">Feliz</option><option value="3">Curioso · devagar</option><option value="13">Empolgado · rápido</option><option value="12">Desconfiado · ré</option><option value="4">Esquerda</option><option value="5">Direita</option><option value="6">Carinho</option><option value="7">Dança</option><option value="8">Surpreso</option><option value="9">Assustado</option><option value="10">Sonolento</option><option value="11">Enjoado</option></select></label>
<button onclick="send('look32',$('look32').value)">Testar · 4 s</button></div>
<p id="displayStatus32"></p><p>Assustado e Enjoado têm melodias próprias. Ative Sons e aguarde o buzzer ficar livre para ouvir. Os originais estão no Editor de Sons.</p>
<div class="fields28"><label><input id="dist34" type="checkbox" onchange="saveHud34()"> Exibir distância frontal</label>
<label><input id="volt34" type="checkbox" onchange="saveHud34()"> Exibir tensão da bateria</label>
<label><input id="version38" type="checkbox" onchange="saveVersion38(this.checked)"> Exibir versão no topo</label></div>
<small>Sem leitura válida aparecem traços. Para medir tensão, ative o divisor na configuração da bateria.</small><p>Enjoo · Com o KANI parado, balance o corpo de um lado para o outro. Os olhos ficam verdes com espirais por 5 segundos. O teste manual dura 4 segundos.</p><p>BLK ligado ao 3,3 V mantém a iluminação mesmo com a imagem desligada.</p></section></details><details id="storage30" ontoggle="if(this.open)maintenance30('info')">
<summary>Armazenamento</summary>
<section>
<strong id="fs30">Aguardando diagnóstico</strong>
<p id="notice30" role="status"></p>
<button onclick="maintenance30('info')">Atualizar diagnóstico</button>
<button hidden id="remount30" onclick="maintenance30('mount')">Tentar montar novamente</button>
<button hidden class="ok" id="check30" onclick="maintenance30('test')">Testar gravação e leitura</button>
<div id="recovery30" hidden>
<h3>Recuperar o armazenamento dos editores</h3>
<p>Com o KANI parado, tente montar novamente. Se continuar indisponível, salve uma cópia bruta da partição. O arquivo BIN serve para recuperação técnica e não pode ser importado pelos editores.</p>
<button onclick="maintenance30('backup')">Baixar cópia bruta (.bin)</button>
<p style="color:#ffcb81">Inicializar apaga todo o conteúdo de spiffs (<span id="size30"></span>), inclusive arquivos antigos. A NVS de calibrações e os dados do navegador ficam preservados. Mantenha a alimentação ligada.</p>
<button class="stop" onclick="maintenance30('format')">Inicializar LittleFS…</button>
</div>
<p id="summary30"></p>
<details><summary>Partições · endereço e tamanho</summary><pre style="overflow:auto" id="parts30"></pre></details>
</section></details>
<details><summary>Sensor frontal · VL53L0X</summary><section>
<div class="fields28"><label>Perfil <select id="profile29" onchange="preset29()"><option value="0">Rápido · 33 ms</option><option value="1">Equilibrado · 100 ms</option><option value="2">Longo alcance · 200 ms</option></select></label>
<label>Máximo (cm) <input id="limit29" type="number" min="30" max="400"></label></div>
<details><summary>Ajustes avançados</summary><div class="fields28">
<label>Sinal mínimo (MCPS) <input id="signal29" type="number" min="0.05" max="1" step="0.01"></label>
<label>VCSEL inicial <select id="pre29"><option>12</option><option>14</option><option>16</option><option>18</option></select></label>
<label>VCSEL final <select id="final29"><option>8</option><option>10</option><option>12</option><option>14</option></select></label></div></details>
<button class="ok" onclick="applyTof29()">Aplicar e salvar</button><button onclick="send('clean29')">Zerar estatísticas</button>
<p id="diag29"></p><p class="hint">A distância máxima só descarta medidas acima do limite. A mediana das três últimas leituras válidas suaviza a exibição. A marcha continua sem leitura. Apenas o teste de parede precisa do sensor.</p></section></details>
<details><summary>Marcha, velocidade e gestos</summary><section><h2>Velocidade geral</h2><label for="speed">Velocidade geral · <strong id="speedLabel"></strong></label>
<input id="speed" max="100" min="1" onblur="if(!busy){speedEditing=false;draw()}" onchange="applySpeed(this.value)" oninput="speedEditing=true;labelSpeed(this.value)" step="1" type="range" value="5"/>
</section><label>Amplitude: <strong id="ampLabel">25%</strong></label><input id="amp" max="100" min="5" onchange="applyAmplitude(this.value)" oninput="ampEditing=true;$('ampLabel').textContent=this.value+'%'" type="range" value="25"/><section><h2>Marcha diagonal</h2>

<p id="patternInfo"></p>
<label>Escala do passo diagonal: <output id="diagStrideLabel"></output><input id="diagStride" max="100" min="5" onchange="send('diag_stride',this.value).finally(()=&gt;delete this.dataset.edit)" oninput="this.dataset.edit='1';$('diagStrideLabel').textContent=this.value+'%'" type="range" value="60"/></label>
<label>Escala da elevação diagonal: <output id="diagLiftLabel"></output><input id="diagLift" max="100" min="5" onchange="send('diag_lift',this.value).finally(()=&gt;delete this.dataset.edit)" oninput="this.dataset.edit='1';$('diagLiftLabel').textContent=this.value+'%'" type="range" value="45"/></label>
<label>Escala do giro: <output id="turnScaleLabel"></output><input id="turnScale" max="100" min="5" onchange="send('turn_scale',this.value).finally(()=&gt;delete this.dataset.edit)" oninput="this.dataset.edit='1';$('turnScaleLabel').textContent=this.value+'%'" type="range" value="60"/></label>


</section><label>Escala dos gestos: <output id="gestureScaleLabel"></output><input id="gestureScale" max="100" min="5" onchange="send('gesture_scale',this.value).finally(()=&gt;delete this.dataset.edit)" oninput="this.dataset.edit='1';$('gestureScaleLabel').textContent=this.value+'%'" type="range" value="60"/></label><label>Profundidade ao agachar: <output id="squatDepthLabel"></output><input id="squatDepth" max="80" min="10" onchange="send('squat_depth',this.value).finally(()=&gt;delete this.dataset.edit)" oninput="this.dataset.edit='1';$('squatDepthLabel').textContent=this.value+'%'" type="range" value="50"/></label></details><details><summary>Som e acessórios</summary><label><input id="soundEnabled" onchange="send('sound_enabled',this.checked?1:0)" type="checkbox"/> Sons ativados (inclui boas-vindas ao conectar no Wi-Fi)</label><span id="buzzerStatus"></span></details><details><summary>Calibração manual dos oito servos</summary><div id="calibration"><section><h2>Ciclo de calibração</h2>
<button class="ok" id="cycle" onclick="groupCycle()">Iniciar ciclo</button><span id="selectionCount"></span>
<p class="hint">Marque as articulações na tabela. A seleção é salva; o ciclo começa somente ao clicar no botão. Desmarcar uma articulação interrompe seu ciclo. Marcar outra durante o ciclo a inclui na próxima partida.</p>
<p id="saved"></p><button onclick="send('save')">Salvar agora</button>
<div class="wrap"><table><thead><tr><th>Ciclo</th><th>Articulação / GPIO</th><th>Frente / Cima</th><th>Zero</th><th>Trás / Baixo</th><th>Atual</th><th>Movimentos</th><th>Inverter sentido</th><th>Sinal</th></tr></thead><tbody id="rows"></tbody></table></div>
<p class="hint">Atual é a posição comandada, sem sensor de posição. Os graus são relativos ao zero. Se Frente/Trás ou Cima/Baixo estiverem trocados fisicamente, marque Inverter sentido: isso troca os nomes dos extremos sem mover o servo. Os valores calibrados são preservados.</p></section>
<section><h2>Ajustar articulação</h2><select aria-label="Articulação" id="sel" onchange="send('focus',undefined,this.value)"></select><p class="big" id="position"></p><p id="limits"></p>
<div class="grid"><button onclick="send('step',-100)">−9°</button><button onclick="send('step',-50)">−4,5°</button><button onclick="send('step',-10)">−0,9°</button><button onclick="send('step',-5)">−0,45°</button><button onclick="send('step',5)">+0,45°</button><button onclick="send('step',10)">+0,9°</button><button onclick="send('step',50)">+4,5°</button><button onclick="send('step',100)">+9°</button></div>
<button onclick="send('zero')">Ir ao zero</button><button onclick="send('markzero')">Definir posição como zero</button><button onclick="send('off')">Desligar sinal</button><button onclick="resume()">Retomar no zero</button>
<p class="hint">Para redefinir uma extremidade, ative Explorar limites, ajuste a posição e use Marcar Frente/Trás ou Cima/Baixo. A exploração permite o curso nominal completo de 180°. Recue antes de contato ou esforço.</p>
<button id="explore" onclick="exploration()">Explorar limites</button><button id="markFirst" onclick="send('mark_first')">Marcar Frente aqui</button><button id="markSecond" onclick="send('mark_second')">Marcar Trás aqui</button></section>
<section><p class="hint">Centros, extremos, sentidos, seleção do ciclo, articulação escolhida e velocidade são salvos automaticamente. Espere aparecer “Configurações salvas” antes de desligar. Ao ligar, os servos vão ao zero e os ciclos ficam parados.</p><p class="hint">Após 5 s sem comunicação, os ciclos param mantendo a posição; o sinal da articulação em exploração é desligado. Parar sinais não corta os 5 V e o robô pode ceder. Um novo comando de movimento reativa automaticamente os servos necessários, sem botão de desbloqueio. A posição física após desligar sinais é desconhecida; pode haver deslocamento ao reativar. Fonte externa de 5 V para servos, com GND comum ao ESP32. Use uma página de controle por vez.</p></section>
</div></details><details id="panel36" ontoggle="if(this.open)ota36('status')"><summary>Atualização OTA · GitHub</summary><section>
<h3>stevanmachado/Kani · v43</h3>
<p>Apoie o KANI e use parar sinal. Durante a consulta o Wi-Fi pode mudar de canal. Se necessário reconecte ao KANI-ROBOT.</p>
<label>Rede 2,4 GHz <input id="ssid36" maxlength="32" autocomplete="off"></label>
<label>Senha da rede <input id="pw36" type="password" maxlength="63" autocomplete="new-password"></label>
<label><input id="beta36" type="checkbox"> Beta (desmarcado usa estável)</label>
<label><input id="auto36" type="checkbox"> Consultar a cada 6 h com sinais parados</label>
<label><input id="install37" type="checkbox" onchange="if(this.checked){$('auto36').checked=true;$('beta36').checked=false}"> Instalar automaticamente no canal estável</label>
<p>Com instalação automática o KANI inicia com sinais desligados e consulta após 20 s, se estiver livre. Para revelar a senha local por 10 s, segure BOOT por 2 s após ligar.</p>
<p>Deixe os dois campos vazios para manter a rede. Salvar aplica também as opções acima. A senha fica no ESP32.</p>
<div class="grid"><button onclick="ota36('save')">Salvar</button><button onclick="ota36('forget')">Esquecer rede</button>
<button onclick="ota36('check')">Verificar atualização</button><button class="ok" id="install36" disabled onclick="ota36('install')">Instalar</button></div>
<output id="info36"></output><p>Instalação manual por padrão. Leitura da bateria 2S ativa e pelo menos 7,4 V. Mantenha a alimentação até reiniciar.</p></section></details>
<details><summary>Mapa e calibração de deslocamento</summary><section>
<div id="info27"></div><p>Calibre o MPU nivelado antes de começar. Use o mesmo piso do percurso. Aguarde o fim de cada teste. Parar cancela o teste.</p>
<button onclick="send('imu_cal')">Calibrar MPU</button><button class="stop" onclick="send('halt')">Parar</button>
<h3>Avanço por ciclo</h3><p>Com o sensor de frente para uma parede plana a 24–30 cm, meça um ciclo. Deixe espaço para as patas. Só este teste exige o VL53L0X.</p>
<button onclick="send('nav_wall')">Medir com parede</button>
<p>Para maior precisão, marque a partida, execute cinco ciclos e meça o avanço total com a trena.</p>
<button onclick="send('nav_tape')">Andar 5 ciclos</button>
<label>Total em cm <input type="number" id="tape27" min="5" max="150" step=".1"></label><button onclick="send('nav_save',Math.round(Number($('tape27').value)*10))">Salvar medida</button>
<details><summary>Comparar marchas medidas</summary><p>Altere a amplitude ou a altura em Configuração e repita a medição no mesmo piso. A estrela indica a marcha atual.</p><div id="profiles27"></div></details><h3>Giros pelo MPU</h3><p>Cada teste gira dois ciclos. O mapa guarda até seis combinações de marcha. Repita as medidas ao trocar de piso. A ré e o deslocamento lateral usam a escala do avanço como aproximação.</p>
<button onclick="send('nav_left')">↶ Medir esquerda</button><button onclick="send('nav_right')">↷ Medir direita</button>
</section></details><details><summary>Calibração automática e postura</summary><div id="autoPanel">
<section><h2>Ajuste automático · postura e apoio</h2>
<p>1. Calibre o MPU com o corpo nivelado. 2. Inicie o ajuste no chão plano. 3. Teste e aplique o candidato. 4. Só depois treine a marcha.</p>
<div class="grid"><button onclick="send('imu_cal')">Calibrar nível do MPU</button><button class="ok" id="autoStart" onclick="send('auto_start')">Iniciar novo ajuste</button><button id="autoPause" onclick="send('auto_pause')">Pausar / reposicionar</button><button id="autoResume" onclick="send('auto_resume')">Retomar ajuste</button><button id="autoRecover" onclick="send('auto_recover')">Apoiar quatro patas</button><button id="autoReject" onclick="send('auto_reject')">Apoio ruim · descartar teste</button></div>
<p id="autoStatus" role="status"></p><progress aria-label="Etapa atual do ajuste" id="autoProgress" max="4" style="width:100%" value="0"></progress><p id="autoProgressText"></p>
<p class="hint">Busca progressiva: primeiro compara 19 posturas, depois procura apoio por pata com elevação pequena. Aumenta em passos de até 10 pontos percentuais, repetindo cada altura antes de aceitar. Se falhar, procura outros apoios ou mantém uma altura menor. Por fim repete cada pata duas vezes; uma falha retorna à busca. O número de ensaios varia. 100% é o teto solicitado, não a posição inicial.</p>
<table><thead><tr><th>Pata</th><th>Apoio em uso</th><th>Rotação em uso</th><th>Perfil em busca · apoio / rotação / elevação</th></tr></thead><tbody id="autoRows"></tbody></table>
<div class="grid"><button id="autoStand" onclick="send('auto_stand')">Testar postura candidata</button><button class="ok" id="autoApply" onclick="send('auto_apply')">Aplicar ajuste candidato</button><button id="autoRestore" onclick="send('auto_restore')">Restaurar ajuste anterior</button></div>
<label><input id="postureEnabled" onchange="send('auto_use',this.checked?1:0)" type="checkbox"/> Usar ajuste aplicado na marcha</label>
<p id="postureStatus"></p><p class="hint" id="autoFailure"></p>
<p class="hint">Valores em % dos cursos calibrados, sem medida física de posição. O perfil guarda postura individual e compensações dos outros três apoios para cada pata elevada. O MPU compara inclinação e balanço; não mede contato, força ou patinação. Se observar apoio ruim, descarte o teste pelo botão. Corpo nivelado não comprova apoio estável.</p>
<p class="hint">Só no ajuste e recuperação os comandos são graduais até 8/100. A velocidade da marcha permanece na sua barra. Cada ensaio começa e termina com quatro apoios comandados. Inclinação estável não precisa ser zero: o teste compara média, oscilação e deriva; mantém parada acima de 12°. Ele não mede contato ou força. Pause antes de pegar o robô.</p><p class="hint">Ao pausar por perda de consultas ou tela bloqueada, tenta baixar a pata elevada e restaurar a base quando o MPU indicar uma inclinação permitida. Se precisar, use Apoiar quatro patas. Depois retome manualmente. O progresso fica em RAM entre ensaios; a gravação periódica e o último teste salvo aparecem no Log.</p>
<p class="hint">Mudar limites, zero, sentidos, referência do MPU ou altura de apoio/levantamento exige novo ajuste. Aplicar ou trocar a postura exige novo aprendizado compatível. Os limites manuais continuam preservados. Aumentar aderência e corrigir folgas pode ser necessário antes de aprender a andar.</p>
</section></div></details><details id="options42" ontoggle="if(this.open)load42()"><summary>Interações · toques e gestos</summary>
<section>
<label>Entrada<select id="event42" onchange="load42()">
<option>Cabeça · 1 toque</option>
<option>Cabeça · 2 toques</option>
<option>Cabeça · 3 toques</option>
<option>Esquerda · 1 toque</option>
<option>Esquerda · 2 toques</option>
<option>Esquerda · 3 toques</option>
<option>Direita · 1 toque</option>
<option>Direita · 2 toques</option>
<option>Direita · 3 toques</option>
<option>Esquerda · 2 s</option>
<option>Direita · 2 s</option>
<option>Duas laterais</option>
<option>Esq. → dir. → esq.</option>
<option>Gesto ←</option>
<option>Gesto →</option>
<option>Gesto ↑</option>
<option>Gesto ↓</option>
</select></label>
<p id="saved42" role="status"></p>
<div class="grid">
<label>Expressão<select id="face42"><option>Automática</option><option>Neutro</option><option>Feliz</option><option>Curioso</option><option>Esquerda</option><option>Direita</option><option>Carinho</option><option>Dança</option><option>Surpreso</option><option>Assustado</option><option>Sonolento</option><option>Enjoado</option><option>Desconfiado</option><option>Empolgado</option><option>Irritado</option><option>Brincalhão</option><option>Apaixonado</option></select></label>
<label>Movimento<select id="move42"></select></label>
<label>Som<select id="sound42"></select></label>
<label>Duração da expressão e limite do som (ms)<input id="time42" type="number" min="500" max="12000" step="100" value="4000"></label>
</div>
<p class="hint">O KANI guarda uma cópia. Poses simples executam uma vez e mantêm a posição final. Para atualizar a cópia, selecione o movimento novamente. A duração acima controla a expressão e o som. O som escolhido substitui os sons das etapas. Os gestos nativos completam um ciclo e a dança dura 4 s.</p>
<button class="ok" id="apply42" onclick="save42(false)">Salvar interação</button>
<button onclick="load42()">Recarregar</button><button onclick="save42(true)">Restaurar esta entrada</button>
<p>Para desativar, salve Automática, Nenhum e Silêncio. Segure ambas as laterais 3 s para dormir ou acordar. Segure a cabeça 3 s para o menu. Durante movimento, toque na cabeça para parar.</p>
</section></details>
<details><summary>Sensores, altura do corpo e aprendizado</summary><div id="sensorsPanel"><section><h2>Toques e gestos</h2><label><input type="checkbox" id="swap41" onchange="save41()"> Trocar eixos dos gestos (90°)</label>
<label><input type="checkbox" id="x41" onchange="save41()"> Inverter esquerda e direita</label>
<label><input type="checkbox" id="y41" onchange="save41()"> Inverter cima e baixo</label>
<p id="inputs40"></p><small>Segure a cabeça por 3 s para abrir o menu. Laterais selecionam, cabeça confirma. Durante um movimento, toque na cabeça para parar.</small></section><section><h2>Sensores · KANI v43</h2>
<p class="big" id="sensorReadings"></p><p id="sensorInfo"></p><p id="sensorAlert" style="color:#ffb1ab"></p>
<button onclick="send('imu_cal')">Calibrar nível do MPU</button><button onclick="send('clear_alert')">Limpar aviso</button>
<p class="hint">MPU6050 e MPU6500 são reconhecidos automaticamente. Com o corpo do robô parado e nivelado, calibre por 2 s. Para testar apenas pela USB, mantenha a fonte dos servos desligada e apoie o corpo: as leituras dos sensores não dependem dos motores. O MPU deve estar preso ao chassi, Z para cima. Leituras ausentes não são tratadas como zero. Depois de conectar sensores, reinicie o ESP.</p>
<label>Direção do eixo X do MPU:
<select id="orientation" onchange="send('orientation',this.value)"><option value="0">Frente</option><option value="1">Esquerda</option><option value="2">Trás</option><option value="3">Direita</option></select></label>
<label><input id="guard" onchange="send('guard',this.checked?1:0)" type="checkbox"/> Paradas por sensores</label>
<p id="protectionState"></p>
<p class="hint">O MPU calibrado interrompe movimentos com inclinação acima de 30° por 0,2 s. A distância frontal é apenas informativa: obstáculos e falhas do VL53L0X não bloqueiam o avanço. Os sensores não detectam bordas com segurança.</p>
<table><thead><tr><th>Ligação</th><th>MPU6050/MPU6500 e VL53L0X</th></tr></thead><tbody><tr><td>SDA</td><td>GPIO13, compartilhado</td></tr><tr><td>SCL</td><td>GPIO2, compartilhado</td></tr><tr><td>GND</td><td>Comum ao ESP32</td></tr><tr><td>Alimentação</td><td>3V3 para módulos compatíveis; I²C com pull-ups a 3V3</td></tr></tbody></table>
</section><section><h2>Marcha · ajustes e testes supervisionados</h2>
<label>Altura de apoio do corpo: <output id="bodySupportLabel"></output><input id="bodySupport" max="100" min="10" onchange="send('body_support',this.value).finally(()=&gt;delete this.dataset.edit)" oninput="this.dataset.edit='1';$('bodySupportLabel').textContent=this.value+'%'" type="range" value="60"/></label>
<p class="hint">Apoio manual começa em 60%. No ajuste automático, o valor solicitado é uma referência; a busca pode usar uma posição intermediária. Com Ajuste automático aplicado, vale o apoio individual do perfil. Alterar este valor exige novo ajuste e novo treino. Os passos esperam mais 200 ms após apoiar. Com proteção e MPU calibrado, inclinação acima de 12° por 120 ms pausa a marcha e comanda apoio das patas suspensas; com 28° ou mais, desliga os sinais. Reposicione o corpo e use “Liberar marcha após inclinação”. Isso não garante evitar quedas, e o MPU não confirma contato com o chão.</p>
<label>Levantamento solicitado / teto do ajuste: <output id="heightLabel"></output><input id="height" max="100" min="5" onchange="send('height',this.value).finally(()=&gt;delete this.dataset.edit)" oninput="this.dataset.edit='1';$('heightLabel').textContent=this.value+'%'" type="range" value="25"/></label>
<label>Pausa entre fases: <output id="pauseLabel"></output><input id="pause" max="500" min="80" onchange="send('pause',this.value).finally(()=&gt;delete this.dataset.edit)" oninput="this.dataset.edit='1';$('pauseLabel').textContent=this.value+' ms'" step="10" type="range" value="120"/></label>
<label>Equilíbrio do passo padrão: <output id="walkTrimLabel"></output><input id="walkTrim" max="30" min="-30" onchange="send('walk_trim',this.value).finally(()=&gt;delete this.dataset.edit)" oninput="this.dataset.edit='1';$('walkTrimLabel').textContent=this.value+'%'" type="range" value="0"/></label>
<p class="hint">Zero mantém passos iguais em porcentagem. Positivo aumenta o passo do lado esquerdo e reduz o direito; negativo faz o inverso. Vale para frente/trás no modo Padrão. A marcha Aprendida usa seu próprio equilíbrio salvo, encontrado durante o treino. Com perfil aplicado, cada pata respeita a elevação individual validada; a porcentagem solicitada continua registrada. Curvas, passos laterais e gestos não usam essa compensação. Ajuste em pequenos passos e compare na mesma superfície.</p>
<p>Faça primeiro o Ajuste automático. O treino usa a postura aplicada, mantém a referência de nível e recalibra apenas os giros com o corpo parado. Depois começa a andar. A velocidade escolhida permanece fixa.</p>
<button class="ok" id="learnStart" onclick="send('learn_start')">Iniciar novo aprendizado</button><button id="learnPause" onclick="send('learn_pause')">Pausar / reposicionar</button><button id="learnResume" onclick="send('learn_resume')">Retomar aprendizado</button>
<p id="candidateInfo"></p><button id="learnTry" onclick="send('learn_try')">Testar melhor candidato</button><button class="ok" id="learnApply" onclick="send('learn_apply')">Avançou bem · aplicar candidato</button>
<p><button id="reportDrag" onclick="send('learn_feedback',1)">Arrastou as patas</button><button id="reportNoAdvance" onclick="send('learn_feedback',2)">Não avançou</button></p>
<fieldset><legend>Modo de marcha</legend><label><input id="gaitStandard" name="gaitMode" onchange="send('gait_mode',0)" type="radio"/> Padrão · ajustes atuais</label><label><input id="gaitLearned" name="gaitMode" onchange="send('gait_mode',1)" type="radio"/> Aprendida · melhor resultado salvo</label><p id="savedGait"></p></fieldset>
<label><input id="headingEnabled" onchange="send('heading_on',this.checked?1:0)" type="checkbox"/> Corrigir retas com o MPU · até 5 pontos extras na marcha padrão manual</label>
<label><input id="headingReverse" onchange="send('heading_sign',this.checked?-1:1)" type="checkbox"/> Inverter sentido da correção</label>
<p id="headingInfo"></p><p class="hint">Correção relativa ao início da caminhada, até 20% por lado, sem reduzir a velocidade. Padrão e Aprendida usam somente a marcha diagonal; somente treino, candidata e Aprendida recebem correção de direção. Se a correção aumentar a curva, pare e confira os sentidos calibrados; a opção de inverter permite testar o sentido oposto. Curvas comandadas, laterais e gestos não recebem correção.</p>
<p id="learningInfo"></p><div id="learningScores"></div>
<p class="hint">31 tentativas: equilíbrio dos lados, amplitude, altura, curso de cada pata, arco e sequência. Combina melhorias e repete referência e candidata no final. A velocidade e a pausa escolhidas não são parâmetros aprendidos. Cada tentativa completa pelo menos dois ciclos e 12 s.</p>
<p class="hint">A nota mede balanço e giro, sem comprovar deslocamento. “Arrastou” penaliza e “Não avançou” descarta. O melhor candidato é preservado sem substituir a marcha aplicada. Use “Testar melhor candidato”; após pelo menos dois ciclos e 10 s, pare e aplique apenas se observar avanço melhor. Não aplique só porque a nota caiu.</p>
<p class="hint">Pause antes de pegar ou reposicionar. Os testes concluídos e o melhor candidato são gravados entre tentativas. Retomar repete a tentativa incompleta e exige os mesmos ajustes, velocidade e pausa. Falha de comunicação ou proteção pausa o treino; não reinicia sozinho. O giro do MPU é relativo, sem bússola.</p>
<p class="hint">Use chão plano e área livre, com supervisão e a página aberta. Mantenha o corpo nivelado durante a calibração automática. O treino para por perda do MPU, inclinação acima de 20° ou falta de comunicação. A distância frontal continua apenas informativa.</p>
</section><section><h2>Bateria 2S · proteção e leitura</h2>
<label>Bateria baixa (V) <input type="number" id="cut39" min="6.40" max="7.60" step="0.01" inputmode="decimal"></label>
<button id="save39" onclick="saveCut39()">Salvar limite</button><small id="limit39"></small>
<p id="batteryReading">Leitura desativada.</p>
<label><input id="batteryEnabled" onchange="send('battery_on',this.checked?1:0)" type="checkbox"/> Divisor da bateria conectado · ativar leitura</label>
<p>GPIO1: 10 kΩ entre positivo do pack após a chave e GPIO1; 3,3 kΩ entre GPIO1 e GND. Resistores de 1%, ¼ W. Capacitor cerâmico de 100 nF entre GPIO1 e GND. GND comum ao ESP. Nunca ligue a bateria diretamente ao GPIO.</p>
<label>Tensão total medida no multímetro (mV): <input id="batteryMeasured" max="9000" min="4000" placeholder="Ex.: 7800" step="1" type="number"/></label><button onclick="send('battery_cal',$('batteryMeasured').value)">Ajustar leitura pelo multímetro</button>
<p class="hint">Após três médias baixas, avisa, tenta agachar se houver apoio adequado e interrompe os sinais. A energia continua ligada. Libera após três médias 0,30 V acima do limite. A barra indica tensão, não porcentagem. A leitura total não informa o equilíbrio entre as duas células. Desativada até você conectar o divisor e marcar a opção. Ligue o divisor após a chave para desligá-lo junto com o robô.</p>
</section><section><h2>LED RGB interno · GPIO48</h2>
<label><input id="led" onchange="send('led',this.checked?1:0)" type="checkbox"/> LED ativado</label>
<label>Brilho: <output id="brightnessLabel"></output><input id="brightness" max="100" min="0" onchange="send('brightness',this.value).finally(()=&gt;delete this.dataset.edit)" oninput="this.dataset.edit='1';$('brightnessLabel').textContent=this.value+'%'" type="range" value="24"/></label>
<p class="hint">Azul: aguardando conexão · Verde: conectado · Ciano: movimento/som · Rosa: carinho · Roxo: testes · Amarelo: calibração · Vermelho piscando: aviso · Laranja: sinais desligados. Brilho e ativação ficam salvos.</p>
</section></div></details><details ontoggle="if(this.open)paintLog(true)"><summary>Diagnóstico e Log</summary><div id="logPanel"><section><h2>Log · diagnóstico</h2>
<div><button class="ok" onclick="copyLog()">Copiar log</button><button onclick="downloadLog()">Baixar .txt</button><button onclick="clearBrowserLog()">Limpar histórico deste navegador</button></div>
<p id="logHealth"></p><p id="storageDetail"></p><p id="logAction" role="status"></p>
<textarea aria-label="Log do KANI" id="logText" readonly="" spellcheck="false" style="width:100%;box-sizing:border-box;min-height:50vh;background:#101823;color:#edf2fa;font:13px monospace;padding:10px"></textarea>
<p class="hint">Atualiza com a página aberta em qualquer aba. O ESP mantém as últimas 128 linhas em RAM; o navegador guarda até 3000 linhas recebidas, inclusive entre reconexões. Sem gravações de log na flash do robô. Registros não recebidos podem se perder no reinício. Mensagens da ROM e backtrace completo de falhas não são capturados: aparece o motivo informado pelo ESP após reiniciar. A exportação inclui a última configuração completa recebida e seu horário. Linhas antigas além do limite são contadas como omitidas. O histórico depende deste navegador e pode ser apagado no modo privado ou ao limpar dados do site.</p>
</section></div></details></div><div id="joystickPanel"><section><h2>Joystick</h2>
<div id="joyDock"><div aria-label="Joystick: arraste para frente, tras ou lados" id="joyPad"><span style="top:10px;left:40%">Frente ↑</span><span style="bottom:10px;left:43%">Trás ↓</span><span style="left:8px;top:48%">←</span><span style="right:8px;top:48%">→</span><div id="joyKnob"></div></div><p id="joyText">Parado</p></div><p class="big" id="joyDistance" style="text-align:center">Distância frontal: aguardando leitura…</p><p class="hint" id="joyBattery"></p>
<div class="grid joykeys"><button class="joyKey" data-dir="1">↑ Frente</button><button class="joyKey" data-dir="2">↓ Trás</button><button class="joyKey" data-dir="10">← Girar esquerda</button><button class="joyKey" data-dir="11">Girar direita →</button></div>
<button class="horn" onclick="send('horn')">📣 Buzina</button>
</section></div><div hidden="" id="movement"><section>


<section><h2>Carinho e personalidade</h2><button class="ok" onclick="send('motion',16)">♥ Fazer carinho</button><button onclick="send('motion',12)">Tchau · mão esquerda</button><button onclick="send('motion',13)">Tchau · mão direita</button><button onclick="send('motion',18)">Dar patinha · esquerda</button><button onclick="send('motion',19)">Dar patinha · direita</button><button onclick="send('motion',14)">Reverência</button><button onclick="send('motion',15)">Espreguiçar</button><button onclick="send('motion',17)">Reboladinha</button>


</section>
<section><h2>Explorador</h2>
<button id="go39" onclick="send('roam39')">Explorar por até 1 min</button>
<p id="track39"></p><small>Supervisione em piso plano, longe de bordas. Não detecta desníveis. Deixe a página visível. Use parar movimentos para encerrar.</small></section>
<p id="motionStatus"></p><h2>Meus movimentos</h2><div class="grid" id="quick31"></div><small id="quickMsg31"></small><button onclick="refresh29()">Atualizar lista</button>


<div class="grid">
<button onclick="send('motion',1)">Andar frente</button><button onclick="send('motion',2)">Andar trás</button><button onclick="send('motion',10)">Andar esquerda</button><button onclick="send('motion',11)">Andar direita</button><button onclick="send('motion',3)">Girar esquerda</button><button onclick="send('motion',4)">Girar direita</button><button onclick="send('motion',5)">Dançar · 4 s</button><button onclick="send('motion',6)">Agachar</button><button onclick="send('motion',7)">Levantar</button><button onclick="send('motion',20)">Flexão · repetir</button><button onclick="jump()">Pulo frontal · 1 vez</button></div>
<h2>Movimentos dos vídeos</h2><div class="grid"><button onclick="send('motion',22)">Balanço do corpo · repetir</button><button onclick="send('motion',23)">Tchau alternado · duas patas</button><button onclick="send('motion',24)">Agachar / levantar · repetir</button><button onclick="send('motion',25)">Respirar · repetir</button></div>

</section></div>


<script>
const names=['Frente Esquerda Rotação','Frente Esquerda Cima/Baixo','Frente Direita Rotação','Frente Direita Cima/Baixo','Trazeira Esquerda Rotação','Trazeira Esquerda Cima/Baixo','Trazeira Direita Rotação','Trazeira Direita Cima/Baixo'];
const $=id=>document.getElementById(id);let joyX=0,joyY=0,joyPointer=null,joyDirection=0,joyTimer=null,joySequence=0,joyGeneration=0;
let st=null,busy=false,polling=false,speedEditing=false,revision=0,ampEditing=false,connected=false,requestController=null,pollTimer=null;
const LOG_STORAGE='kani-log-v20';
let clientId='';try{clientId=sessionStorage.getItem('kani-client-v23')||'';}catch(e){}
if(!/^[0-9a-f]{12}$/.test(clientId)){clientId=(Math.random().toString(16).slice(2)+'000000000000').slice(0,12);try{sessionStorage.setItem('kani-client-v23',clientId);}catch(e){}}
let lastSnapshot=null,snapshotReceived='',logOmitted=0,logSaveTimer=null,lastPaintCount=-1;

let logHistory=[],logBoot='',logSummary='',logAfter=0,logEverConnected=false,logStorageOK=true;
try {
 const saved=JSON.parse(localStorage.getItem(LOG_STORAGE)||'null');
 if(saved&&typeof saved.summary==='string')logSummary=saved.summary.slice(0,700);
 if(saved&&saved.snapshot){lastSnapshot=saved.snapshot;snapshotReceived=saved.snapshotReceived||'';}
 if(saved&&Number.isSafeInteger(saved.omitted))logOmitted=saved.omitted;
 if(saved&&Array.isArray(saved.lines))logHistory=saved.lines.filter(x=>typeof x==='string').slice(-3000).map(x=>x.slice(0,450));
 if(saved&&typeof saved.boot==='string'&&/^[0-9a-f]{8}$/.test(saved.boot)){logBoot=saved.boot;logAfter=Number.isSafeInteger(saved.after)&&saved.after>=0&&saved.after<=4294967295?saved.after:0;}
}catch(e){logStorageOK=false;}
function paintLog(force=false){
 $('logHealth').textContent=logSummary;
 if(!force&&$('logPanel').hidden)return;
 if(!force&&lastPaintCount===logHistory.length&&lastPaintCount<3000)return;lastPaintCount=logHistory.length;
 const area=$('logText'),nearBottom=area.scrollTop+area.clientHeight>=area.scrollHeight-40;
 $('logHealth').textContent=logSummary;
 area.value=logHistory.join('\n');if(nearBottom)area.scrollTop=area.scrollHeight;
}
function saveBrowserLog(){try{localStorage.setItem(LOG_STORAGE,JSON.stringify({lines:logHistory,boot:logBoot,after:logAfter,summary:logSummary,snapshot:lastSnapshot,snapshotReceived,omitted:logOmitted}));}catch(e){logStorageOK=false;$('logAction').textContent='Armazenamento local indisponível; copie antes de fechar a página.';}}
function appendBrowserLog(line){logHistory.push(line);if(logHistory.length>3000){logOmitted+=logHistory.length-3000;logHistory=logHistory.slice(-3000);}}
function scheduleLogSave(){if(logSaveTimer===null)logSaveTimer=setTimeout(()=>{logSaveTimer=null;saveBrowserLog()},5000);}
function pageLog(message){appendBrowserLog('[navegador '+new Date().toLocaleTimeString()+'] '+message);paintLog();scheduleLogSave();}
function relativeTime(ms){const sec=Math.floor(ms/1000);return String(Math.floor(sec/3600)).padStart(2,'0')+':'+String(Math.floor(sec/60)%60).padStart(2,'0')+':'+String(sec%60).padStart(2,'0');}
function receiveDiagnostics(d){
 if(!d||typeof d.boot!=='string'||!Array.isArray(d.entries))return;
 let changed=false;
 if(logBoot!==d.boot){appendBrowserLog('=== Inicio '+d.boot+' | '+d.reset+' (codigo '+d.resetCode+') ===');logBoot=d.boot;logAfter=0;changed=true;}
 if(d.lost>0){appendBrowserLog('[ESP '+d.boot+'] '+d.lost+' linha(s) antiga(s) não disponíveis no buffer.');changed=true;}
 for(const e of d.entries)if(Number.isSafeInteger(e.id)&&e.id>logAfter&&typeof e.text==='string'){
  appendBrowserLog('['+d.boot+' +'+relativeTime(e.at)+'] '+e.text);logAfter=e.id;changed=true;
 }
 logSummary='Inicio '+d.boot+' · Ligado '+d.uptime+' s · Reinício: '+d.reset+' · Memória livre '+d.heap+' bytes · Mínima '+d.minHeap+' bytes';
 $('logHealth').textContent=logSummary;
 if(changed){paintLog();scheduleLogSave();}
}
function exportLogText(){return (logSummary?logSummary+'\n':'')+'KANI v43 · snapshot recebido em '+snapshotReceived+' · linhas antigas omitidas: '+logOmitted+'\n\nCONFIGURACAO E DIAGNOSTICO RECEBIDOS\n'+JSON.stringify(lastSnapshot,null,2)+'\n\nEVENTOS\n'+logHistory.join('\n');}
async function copyLog(){
 saveBrowserLog();const area=$('logText'),text=exportLogText();
 if(!text){$('logAction').textContent='Ainda sem registros.';return;}
 let ok=false;try{if(navigator.clipboard&&window.isSecureContext){await navigator.clipboard.writeText(text);ok=true;}}catch(e){}
 if(!ok){area.value=text;area.focus();area.select();area.setSelectionRange(0,area.value.length);try{ok=document.execCommand('copy');}catch(e){}}
 $('logAction').textContent=ok?'Log copiado. Pode colar no chat.':'Texto selecionado: use Copiar ou Ctrl+C.';
}
function downloadLog(){saveBrowserLog();const blob=new Blob([exportLogText()],{type:'text/plain;charset=utf-8'}),url=URL.createObjectURL(blob),a=document.createElement('a');a.href=url;a.download='KANI_v29_log.txt';a.click();setTimeout(()=>URL.revokeObjectURL(url),1000);}
function clearBrowserLog(){logHistory=[];logOmitted=0;lastPaintCount=-1;paintLog();saveBrowserLog();$('logAction').textContent='Histórico deste navegador limpo. Novos eventos continuam sendo recebidos.';}
paintLog();pageLog('Página v43 aberta; aguardando KANI.');
for(let i=0;i<8;i++)$('sel').add(new Option(names[i],i));
const labels=i=>i%2?['Cima','Baixo']:['Frente','Trás'];
function endpoints(s,i){return st.inverted&(1<<i)?[s.high,s.low]:[s.low,s.high];}
function labelSpeed(v){$('speedLabel').textContent=v+'/100 · '+(Number(v)*4.5).toFixed(1)+'°/s nominal';}
let current27=3,plan27=[],trail27=[],taught27=[],epoch27='',lastTask27=0,pen27=null;
function showTab(tab){
 stopJoystick();
 if(tab!==current27&&st?.nav?.task&&st.diag.controller)send('halt');
 if((current27===6||current27===9||current27===true)&&tab!==current27)leave28();
 current27=tab;const key=tab;if(tab===6||tab===7||tab===9||tab===true)refresh29();if(tab===8)schedulePoll(0);if(tab===6){sync28();schedulePoll(0);}
 $(tab===5?'teachDock':'joyDock').append($('joyPad'),$('joyText'));for(const [panel,button,value] of [['joystickPanel','tabJoy',3],['movement','tabMove',true],['configurationPanel','tabCal',false],['drawPanel','tabDraw',4],['teachPanel','tabTeach',5],['lab28','tab28',6],['sounds29','tab29',7],['sensorLab31','tab31',8],['scene31','tabScene31',9]]){$(panel).hidden=key!==value;$(button).className=key===value?'ok':'';}}

async function applyAmplitude(v){await send('amplitude',v);ampEditing=false;draw();}
function jump(){send('motion',8);}
let cache42=null,serial42=0;
function slot42(){return $('event42').selectedIndex}
async function api42(op,key,body=''){
 const r=await fetch('/files29',{method:'POST',body:new URLSearchParams({op,key,body,cid:clientId}),cache:'no-store'});
 const msg=await r.text();if(!r.ok)throw Error(msg);return msg
}
function unpack42(data){
 const a=data.split(','),rate=a[0].startsWith('R')?Number(a.shift().slice(1)):100;
 const [face,action,duration,n]=a.map(Number),i=4+10*n;
 return {face,action,duration,rate,poses:a.slice(4,i).map(Number),tones:a.slice(i,-1).join(',')+','}
}
async function load42(){
 const key=slot42(),rev=++serial42;
 $('apply42').disabled=true;cache42=null;$('saved42').textContent='Consultando o KANI…';
 try{
  const data=await api42('read42',key);
  const {items}=await disk29('list');if(rev!==serial42)return;
  const c=data?unpack42(data):null;
  cache42=c;
  $('face42').selectedIndex=c?.face||0;$('time42').value=c?.duration||4000;
  for(const k of ['m','s']){
   const el=$(k==='m'?'move42':'sound42');el.innerHTML='';
   const built=k==='m'?[[0,'Nenhum'],[5,'Dançar · 4 s'],[12,'Tchau esquerdo'],[13,'Tchau direito'],[14,'Reverência'],[16,'Carinho'],[18,'Patinha esquerda'],[19,'Patinha direita'],[23,'Tchau alternado']]:[[0,'Silêncio']];
   for(const [v,name] of built)el.add(new Option(name,String(v)));
   for(const [id,name] of items)if(id[0]===k)el.add(new Option(name,id));
   if(c&&(k==='m'?c.action===99:c.tones!=='0,')){
    el.add(new Option(k==='m'?'Manter poses salvas':'Manter som salvo','saved'));el.value='saved'
   }else el.value=String(k==='m'&&c?c.action:0)
  }
  $('saved42').textContent=c?'Personalizada · cópia no KANI'+(c.action===99?' · '+c.rate+'% · mantém a pose final':''):'Padrão ativo · escolha os itens para personalizar';
  $('apply42').disabled=false
 }catch(e){if(rev===serial42)$('saved42').textContent=e.message}
}
async function save42(reset){
 const key=slot42(),rev=++serial42;
 if(reset&&!confirm('Restaurar o padrão desta interação?'))return;
 const move=$('move42').value,sound=$('sound42').value,face=$('face42').selectedIndex,ms=Number($('time42').value);
 $('apply42').disabled=true;
 try{
  let data='';
  if(!reset){
   if(!Number.isInteger(ms)||ms<500||ms>12000)throw Error('Escolha entre 500 e 12000 ms.');
   let poses=[],tones='0,',action=Number(move),rate=100;
   if(move==='saved'){rate=cache42.rate;poses=cache42.poses;action=99}
   else if(move.startsWith('m')){
    const item=await disk29('get',move);
    if(!moveOK29(item)||item.steps.some(r=>r.action||r.rule))throw Error('Escolha uma sequência de poses simples.');
    rate=in28(item.rate,25,300)?item.rate:100;poses=item.steps.flatMap(r=>[r.ms,r.pause,...r.axes]);action=99
   }
   const total=poses.reduce((a,v,i)=>a+(i%10<2?v:0),0);if(total>48000||total*100>60000*rate)throw Error('Limite de 48 s em poses e 60 s após ajuste de velocidade.');
   if(sound==='saved')tones=cache42.tones;
   else if(sound.startsWith('s')){
    const item=await disk29('get',sound);if(!soundOK29(item))throw Error('Som inválido.');
    tones=tonesWire29(item)
   }
   if(key>=13&&action&&!confirm('Um gesto no ar poderá mover as patas sem outro toque. Ativar com supervisão?'))return;
   data=(action===99&&rate!==100?'R'+rate+',':'')+[face,action,ms,poses.length/10,...poses,tones].join(',')
  }
  if(rev!==serial42)return;
  await api42(reset?'reset42':'save42',key,data);
  if(rev===serial42)await load42()
 }catch(e){if(rev===serial42)$('saved42').textContent=e.message}
 finally{if(rev===serial42)$('apply42').disabled=false}
}

async function save41(){
 const mask=Number($('x41').checked)+2*Number($('y41').checked)+4*Number($('swap41').checked);
 if(await send('flip41',mask)&&st.sensors.ap41)st.sensors.ap41.flip=mask;
 draw()
}
function render41(a,ok,locked){
 ['x41','y41','swap41'].forEach((k,i)=>{const el=$(k);el.disabled=locked;if(!locked)el.checked=!!(a.flip&(1<<i))});
 if(current27!==8||freezeLab31)return;
 const live=i=>ok&&!a.paused&&a.age[i]>=0&&a.age[i]<1200;
 const age=i=>a.age[i]<0?'':(' · há '+(a.age[i]/1000).toFixed(1)+' s');
 $('info41').textContent='ID '+a.id+' · '+a.msg+(a.paused?' · Pausado durante movimento':'');
 const box=$('opt41');
 if(!box.children.length)for(let i=0;i<5;i++)box.append(document.createElement('b'));
 ['Luz','Vermelho','Verde','Azul','Proximidade'].forEach((label,i)=>box.children[i].textContent=label+' '+(live(i===4?1:0)?(i===4?a.p:a.c[i]):'—'));
 $('stats42').textContent='Pico de proximidade '+a.peak+' · Limiar '+a.th+' · Modo de gesto '+a.mode+' · Amostras '+a.packets+' · Estado FIFO '+a.flags+' · Descartes '+a.reject+' · ΔX '+a.dx+' · ΔY '+a.dy+' · Janela '+a.span+' ms';
 if(!$('threshold42').dataset.init&&a.th){$('threshold42').value=a.th;$('threshold42').dataset.init='1'}
 $('fifo41').textContent=a.age[2]<0?'Aguardando amostra direcional':['Cima','Baixo','Esq.','Dir.'].map((k,i)=>k+' '+a.d[i]).join(' · ')+age(2);
 $('last41').textContent='Último gesto · '+({3:'Cima',4:'Esquerda',5:'Direita',10:'Baixo'}[a.g]||'—')+age(3)+' · Total '+a.total
}
async function saveVersion38(on){
 if(await send('version38',Number(on))){st.showVersion38=Number(on);draw()}
}
async function saveHud34(){
 const mask=Number($('dist34').checked)+2*Number($('volt34').checked);
 if(await send('hud34',mask)){st.hud34=mask;draw();}
}
function draw(){
 if(!st||!st.sensors||!st.diag)return;
 const q=st.sensors,m=st.motionOptions; diagnostics29(q);if(st.nav)render27();if(current27===6)sync28();
 const foreign=st.diag.controllerPresent&&!st.diag.controller;
 const autoBusy=busy||q.training||q.calibrating||q.autoRecovering||st.motion!==0||foreign;
 $('controllerInfo').textContent=foreign?'Outro navegador tem o controle. Parar libera para assumir aqui.':st.diag.controller?'Controle neste navegador':'Pronto para controlar';
 const motionBusy=autoBusy||q.autoRunning||st.explore>=0||st.servos.some(s=>s.cycling||s.pos!==s.target);
 for(const [id,key] of [['diagStride','strideScale'],['diagLift','liftScale'],['turnScale','turnScale'],['gestureScale','gestureScale']]){
  $(id).disabled=motionBusy;
  if(!$(id).dataset.edit){$(id).value=m[key];$(id+'Label').textContent=m[key]+'%';}
 }
 $('patternInfo').textContent='Diagonal · pares opostos'+' · velocidade '+st.speed+'/100'+(st.motion>=1&&st.motion<=4?' · '+(st.motionPreparing>=0?'Preparando quatro apoios':'fase '+st.motionPhase):'');
 $('autoStart').disabled=autoBusy||q.autoRunning||!q.imu||!q.calibrated;
 $('autoPause').disabled=busy||(!q.autoRunning&&!q.autoRecovering);$('autoReject').disabled=busy||!q.autoRunning||foreign;
 $('autoRecover').disabled=busy||q.autoRunning||q.autoRecovering||q.training||q.calibrating||st.motion!==0||foreign;
 $('autoResume').disabled=autoBusy||q.autoRunning||!q.autoPaused||q.autoBlocked;
 $('autoStand').disabled=$('autoApply').disabled=autoBusy||q.autoRunning||!q.autoReady;
 $('autoRestore').disabled=autoBusy||q.autoRunning||!q.postureBackup;
 $('postureEnabled').checked=q.usePosture;$('postureEnabled').disabled=autoBusy||q.autoRunning||!q.postureAvailable;
 $('autoStatus').textContent=q.autoMessage;
 $('autoProgress').value=q.autoReady?4:q.autoRound;
 $('autoProgressText').textContent=q.autoProgress+' ensaios concluídos · '+['Postura','Busca de apoios','Elevação progressiva','Validação'][q.autoRound]+(q.autoRunning?' · '+['Frente esquerda','Frente direita','Traseira esquerda','Traseira direita'][q.autoLeg]+' · alvo '+q.autoGoal+'% / teto '+q.height+'%':q.autoRecovering?' · Restaurando a base':q.autoBlocked?' · Bloqueado; confira o motivo':q.autoPaused?' · Pausado':q.autoReady?' · Candidato pronto':'');
 $('autoFailure').textContent='Último motivo registrado: '+q.autoFailure+' · Progresso: '+(q.checkpointPending?'RAM; gravação pendente':'último confirmado na flash: '+q.checkpointSaved+' ensaios');
 $('autoRows').innerHTML=['Frente esquerda','Frente direita','Traseira esquerda','Traseira direita'].map((name,l)=>'<tr><td>'+name+'</td><td>'+q.postureValues[l][0]+'%</td><td>'+q.postureValues[l][1]+'%</td><td>'+q.autoValues[l][0]+'% / '+q.autoValues[l][1]+'% / '+q.searchProfile.lift[l]+'%</td></tr>').join('');
 $('postureStatus').textContent=q.usePosture?'Postura automática aplicada na marcha.':q.postureAvailable?'Perfil salvo disponível; uso desativado.':'Usando apoio manual; conclua e aplique o ajuste para usar o perfil.';
 $('learnPause').disabled=busy||!q.training;
 $('learnResume').disabled=busy||foreign||q.training||q.autoRunning||q.autoRecovering||q.calibrating||!q.trainingPaused||st.motion!==0;
 $('learnTry').disabled=busy||foreign||q.training||q.autoRunning||q.autoRecovering||q.calibrating||!q.gaitCandidateReady||st.motion!==0;
 $('learnApply').disabled=busy||foreign||q.training||q.autoRunning||q.autoRecovering||!q.gaitCandidateReady||!q.gaitCandidateTested||st.motion!==0;
 $('candidateInfo').textContent=q.gaitCandidateReady?'Candidato salvo · nota MPU '+q.candidateScore+(q.gaitCandidateActive?' · Em teste; observe o avanço.':q.gaitCandidateTested?' · Teste realizado; confirme avanço antes de aplicar.':' · Ainda precisa testar e observar o avanço.'):'Sem candidato compatível com os ajustes atuais.';

 $('releaseGait').hidden=!q.gaitTiltLatched;
 if(!q.training&&q.gaitTiltLatched)$('msg').textContent=q.alert;
 $('joyBattery').textContent=q.batteryEnabled?(q.batteryValid?'Bateria: '+Number(q.batteryVoltage).toFixed(2)+' V':'Bateria: aguardando leitura'):'Bateria: leitura desativada';
 $('joyDistance').textContent=q.rangeValid?'Distância frontal: '+((st.optics?.[6]>0?st.optics[6]:q.distance)/10).toFixed(1)+' cm':'Distância frontal: sem leitura válida';
 $('sensorReadings').textContent=(q.imu?q.model+' · Rolagem '+q.roll+'° · Inclinação frente/trás '+q.pitch+'°':'MPU sem leitura')+(q.yawValid?' | Giro relativo: '+q.yawAngle+'° · '+q.yawRate+'°/s':' | Giro: calibre o MPU')+' | '+(q.rangeValid?'Frente: '+(q.distance/10).toFixed(1)+' cm':'Distância indisponível');
 $('sensorInfo').textContent=(q.imu?'Temperatura '+q.temperature+' °C · Aceleração '+q.accelMagnitude+' g · ':'')+(q.calibrating?'Calibrando… ':q.calibrated?'Referência calibrada · ':'Sem referência · ')+q.message;
 $('sensorAlert').textContent=q.alert;
 $('orientation').value=q.orientation;$('guard').checked=!!q.guard;$('led').checked=!!q.led;
 $('protectionState').textContent=!q.guard?'Proteções desativadas.':'Inclinação: '+(q.imu&&q.calibrated?'monitorada':'indisponível')+' · Distância apenas informativa; avanço livre';
 for(const key of ['bodySupport','height','pause','brightness'])if(!$(key).dataset.edit){$(key).value=q[key];$(key+'Label').textContent=q[key]+(key==='pause'?' ms':'%');}
 for(const key of ['squatDepth','walkTrim']) {
  $(key).disabled=motionBusy;
  if(!$(key).dataset.edit){$(key).value=q[key];$(key+'Label').textContent=q[key]+(key==='squatDepth'?'% do curso calibrado':'% · positivo aumenta passo esquerdo');}
 }
 $('learningInfo').textContent=(q.training?(q.stage===1?'Tentativa '+(q.trial+1)+'/'+q.trials+' · ':'Preparação · '):'')+q.trainingMessage+(q.training&&q.stage===1?((q.dragReported?' · Arrasto registrado':'')+(q.noAdvance?' · Sem avanço registrado':'')):'');
 $('learningScores').innerHTML='<table><tr><th>Tentativa</th><th>Balanço + giro + avaliação (menor é melhor)</th></tr>'+q.scores.map((v,i)=>'<tr><td>'+q.labels[i]+'</td><td>'+(v===-2?'Descartada: não avançou':v===-3?'Descartada: giro acima de 45°':v<0?'—':v.toFixed(2))+'</td></tr>').join('')+'</table>';
 $('reportDrag').disabled=busy||!q.training||q.stage!==1||q.dragReported;
 $('reportNoAdvance').disabled=busy||!q.training||q.stage!==1||q.noAdvance;
 if(q.ap41)render41(q.ap41,q.apds40,busy||!connected);
 $('inputs40').textContent='APDS-9960 '+(q.ap41?q.ap41.id+' · '+q.ap41.msg:(q.apds40?'OK':'ausente'))+' · Toque '+(['cabeça','esquerda','direita'].filter((_,i)=>q.touch40&(1<<i)).join(' + ')||'—');
 $('warn39').textContent=q.low39?'Bateria baixa · movimentos bloqueados. Recarregue o KANI.':'';
 const cut=$('cut39');
 cut.oninput=()=>cut.dataset.edited='1';
 if(!cut.dataset.edited&&document.activeElement!==cut)cut.value=(q.cut39/100).toFixed(2);
 $('save39').disabled=busy||!connected||!!q.low39;
 $('limit39').textContent=' Salvo em '+(q.cut39/100).toFixed(2)+' V';
 $('track39').textContent=q.low39?'Bateria baixa · recarregue':q.status39;
 $('go39').disabled=busy||!connected||!!q.roam39||!!q.low39;
 $('batteryEnabled').checked=q.batteryEnabled;$('batteryEnabled').disabled=q.training;
 $('storageDetail').textContent='NVS: '+st.diag.nvsAvailable+' entradas disponíveis para gravar · '+st.diag.nvsFree+'/'+st.diag.nvsTotal+' livres incluindo reserva · erro: '+st.diag.nvsError+(st.diag.nvsKey?' · chave '+st.diag.nvsKey:'')+' · escritas '+st.diag.nvsWrites+' · máximo '+st.diag.nvsWriteMaxMs+' ms';
 $('batteryReading').textContent=!q.batteryEnabled?'Leitura desativada.':q.batteryValid?'Bateria 2S: '+Number(q.batteryVoltage).toFixed(2)+' V':'Sem leitura válida · aguarde e confira o divisor.';
 $('gaitStandard').checked=!q.useLearned;$('gaitLearned').checked=q.useLearned;$('gaitLearned').disabled=!q.hasLearned||q.training||q.autoRunning||st.motion!==0;$('gaitStandard').disabled=q.training||q.autoRunning||st.motion!==0;
 $('savedGait').textContent=q.hasLearned?'Marcha salva · amplitude '+q.learnedParams[0]+'% · altura '+q.learnedParams[1]+'% · equilíbrio '+q.learnedParams[2]+'% · '+(m.pattern===1?'distribuição frente/trás ':'sequência ')+(q.learnedParams[4]+1)+' · velocidade e pausa: barra atual · escalas FE/FD/TE/TD de passo '+q.legStride.join('/')+'% · levantamento '+q.legLift.join('/')+'%':'Ainda sem marcha aprendida salva.';
 $('headingEnabled').checked=q.headingEnabled;$('headingReverse').checked=q.headingSign===-1;
 $('headingEnabled').disabled=$('headingReverse').disabled=busy||q.training||q.autoRunning||st.motion!==0;
 $('headingInfo').textContent='Correção atual: '+q.headingTrim+'% · equilíbrio base: '+q.activeTrim+'%'+(q.training?' · velocidade fixa neste treino: '+q.trainSpeed+'/100':'');
 $('speed').disabled=q.training||q.autoRunning||q.autoRecovering||foreign;
 $('learnStart').disabled=busy||foreign||q.training||q.autoRunning||q.autoRecovering||q.calibrating||!q.calibrated||!q.usePosture||st.motion!==0;

 $('soundEnabled').checked=st.soundEnabled;$('buzzerStatus').textContent=st.buzzerOK?' · GPIO12':' · Timer indisponível';
 if(!ampEditing){$('amp').value=st.amplitude;$('ampLabel').textContent=st.amplitude+'%';}
 showBlock32(st.block32||0);
 $('display32').value=st.face32??1;
 $('version38').disabled=$('dist34').disabled=$('volt34').disabled=busy||!connected;
 if(!busy){$('version38').checked=!!st.showVersion38;$('dist34').checked=!!(st.hud34&1);$('volt34').checked=!!(st.hud34&2)}
 $('displayStatus32').textContent=st.spiFail32?'Falha no barramento SPI':st.face32?'Olhos ativos · SPI sem detecção de tela':'Display desativado';
 $('live31').textContent=(st.block32?'Bloco '+st.block32+' · ':'')+(q.rangeValid?'Frente '+(q.distance/10).toFixed(1)+' cm':st.free32?'Sem alvo · presumido livre':q.rangeStatus===3?'Abaixo do mínimo':'Frente sem leitura')+' · '+(st.edit28?.step?'Etapa '+st.edit28.step+'/'+st.edit28.total+' · ':'')+st.motionName;
 $('motionStatus').textContent='Estado: '+st.motionName+(st.motion>=1&&st.motion<=4?' · '+'Diagonal':'');
 if(!speedEditing){$('speed').value=st.speed;labelSpeed(st.speed);}
 $('sel').value=st.focus;
 let i=st.focus,s=st.servos[i],d=labels(i),e=endpoints(s,i);
 $('position').textContent=(s.on?'':'Sinal desligado · ')+s.pos+' µs | '+((s.pos-s.zero)*.09).toFixed(1)+'° relativo';
 $('limits').textContent=d[0]+' '+e[0]+' · Zero '+s.zero+' · '+d[1]+' '+e[1]+' µs';
 $('markFirst').textContent='Marcar '+d[0]+' aqui';$('markSecond').textContent='Marcar '+d[1]+' aqui';
 $('explore').textContent=st.explore===i?'Encerrar exploração':'Explorar limites';
 $('saved').textContent=!st.storage?'Memória indisponível: configurações não serão salvas.':st.dirty?'Salvamento pendente…':'Configurações salvas.';
 let active=st.servos.some(s=>s.cycling),count=st.servos.filter((s,i)=>st.selected&(1<<i)).length;
 $('cycle').textContent=active?'Parar ciclo':'Iniciar ciclo';$('cycle').disabled=busy||(!active&&(count===0||st.explore>=0));
 $('selectionCount').textContent=count+' selecionada(s) · '+st.servos.filter(s=>s.cycling).length+' oscilando';
 $('rows').innerHTML=st.servos.map((s,i)=>{let d=labels(i),e=endpoints(s,i),blocked=busy||q.training||q.autoRunning||st.explore>=0;return `<tr class="${s.cycling?'active':''}"><td><input type="checkbox" aria-label="Selecionar ${names[i]}" ${st.selected&(1<<i)?'checked':''} ${busy?'disabled':''} onchange="send('select',this.checked?1:0,${i})"></td><td class="name">${names[i]}<br><small>S${i+1} · GPIO ${s.pin}</small></td><td>${d[0]}<br>${e[0]} µs</td><td>${s.zero} µs</td><td>${d[1]}<br>${e[1]} µs</td><td>${s.pos} µs<br>${((s.pos-s.zero)*.09).toFixed(1)}°</td><td><button ${blocked?'disabled':''} onclick="send('goto_first',undefined,${i})">${d[0]}</button><button ${busy||(st.explore>=0&&st.explore!==i)?'disabled':''} onclick="send('zero',undefined,${i})">Zero</button><button ${blocked?'disabled':''} onclick="send('goto_second',undefined,${i})">${d[1]}</button></td><td><input type="checkbox" aria-label="Inverter sentido de ${names[i]}" ${st.inverted&(1<<i)?'checked':''} ${busy||s.cycling||s.pos!==s.target?'disabled':''} onchange="send('invert',this.checked?1:0,${i})"></td><td>${s.on?(s.cycling?'Oscilando':'Ativo'):'Desligado'}</td></tr>`;}).join('');
}
// Uma requisicao ativa; comandos cancelam a consulta, nunca sao reenviados automaticamente.
async function request(url,options={}) {
 const controller=new AbortController();requestController=controller;
 const timer=setTimeout(()=>controller.abort(),8000);
 try {
   const r=await fetch(url,{...options,cache:'no-store',signal:controller.signal});
   const body=await r.text();return {ok:r.ok,body};
 } finally {clearTimeout(timer);if(requestController===controller)requestController=null;}
}
function linkState(ok){if(!ok)showBlock32(0);if(ok!==connected){if(ok){pageLog(logEverConnected?'Comunicação restabelecida.':'Conectado ao KANI.');logEverConnected=true;}else if(logEverConnected)pageLog('Comunicação perdida; aguardando reconexão.');}connected=ok;$('connection').textContent=ok?'Conectado ao KANI':'Sem comunicação · tentando novamente…';}
async function refresh(){
 const rev=revision;const r=await request('/state?editor='+((current27===6||current27===9||current27===true)&&!document.hidden?1:0)+(current27===8&&!freezeLab31?'&lab31='+lastLab31:'')+'&map='+(document.hidden?0:1)+'&cid='+clientId+'&log_after='+logAfter+'&log_boot='+encodeURIComponent(logBoot));if(!r.ok)throw Error('HTTP de estado sem sucesso');
 let data;try{data=JSON.parse(r.body)}catch(e){throw Error('JSON inválido: '+r.body.slice(0,60))}if(rev!==revision)return;
 receiveDiagnostics(data.diag);st=data;if(current27===8&&!freezeLab31)receive31(data);lastSnapshot={...data,servoNames:names,diag:{...data.diag,entries:undefined}};snapshotReceived=new Date().toLocaleString();
 joySequence=Math.max(joySequence,st.joySeq||0);linkState(true);try{draw()}catch(e){pageLog('Falha de interface: '+e.message)}
}
function schedulePoll(delay=1500){clearTimeout(pollTimer);pollTimer=setTimeout(poll,delay);}
async function poll(){
 if(busy||polling){schedulePoll();return;}polling=true;
 const rev=revision;
 try{await refresh();}catch(e){if(rev===revision){pageLog('Consulta falhou: '+(e.name==='AbortError'?'tempo excedido de 8 s':e.message));linkState(false);}}
 finally{polling=false;if(!busy)schedulePoll(connected?((current27===6||current27===8||current27===9||current27===true||current27===4||current27===5||st?.nav?.task||st?.sensors?.roam39)?300:1500):2500+Math.floor(Math.random()*500));}
}
async function saveCut39(){
 const e=$('cut39');
 if(!e.value||!e.reportValidity())return;
 if(await send('cut39',Math.round(Number(e.value)*100)))e.dataset.edited='';
}
async function send(op,delta,id=st?st.focus:0,fx=null,rules=null){
 if(['stop','halt','zero_all'].includes(op))cancel28();
 if(['stop','halt','zero_all','motion','learn_start','learn_resume','learn_try','auto_start','auto_resume','auto_stand','auto_recover','group_start'].includes(op)&&joyPointer!==null)stopJoystick(false);
 if(busy&&!(op==='joy'&&delta===0)&&!['stop','halt','zero_all','group_stop','sound_stop','learn_stop','learn_pause','auto_pause','auto_reject','horn'].includes(op))return;
 clearTimeout(pollTimer);if(requestController)requestController.abort();
 busy=true;const rev=++revision;draw();
 try{
   const data=new URLSearchParams({op,id,cid:clientId});if(delta!==undefined)data.set('delta',delta);
   if(fx)data.set('fx',fx);if(rules)data.set('rules31',rules);
   if(op==='joy'){if(current27===5)data.set('teach','1');data.set('seq',++joySequence);data.set('x',joyX);data.set('y',joyY);}
   if(op==='learn_feedback')data.set('trial',st.sensors.trial);
   if(op==='stop'||op==='halt'||op==='zero_all')joySequence++;
   const r=await request('/cmd',{method:'POST',body:data});if(rev!==revision)return;
   linkState(true);$('msg').textContent=r.body;return r.ok;
 }catch(e){if(rev===revision){pageLog('Comando '+op+' sem confirmação: '+(e.name==='AbortError'?'tempo excedido de 8 s':e.message));linkState(false);$('msg').textContent='Comando não confirmado; não será repetido automaticamente.';return false;}}
 finally{if(rev===revision){busy=false;draw();schedulePoll(50);}}
}
async function applySpeed(v){await send('speed',v);speedEditing=false;draw();}
function groupCycle(){if(st)send(st.servos.some(s=>s.cycling)?'group_stop':'group_start');}
function exploration(){send('explore');}
function resume(){send('on');}

function directionAt(x,y){return Math.abs(y)>=8?(y>0?1:2):Math.abs(x)>=8?(x<0?3:4):0;}
function setJoyAxes(x,y){
 joyX=Math.abs(x)<8?0:Math.round(x);joyY=Math.abs(y)<8?0:Math.round(y);
 joyDirection=directionAt(joyX,joyY);
 const power=Math.min(100,Math.round(Math.hypot(joyX,joyY)));
 $('joyText').textContent=!joyDirection?'Parado':(joyY>0?'Frente':joyY<0?'Ré':'Girar')+(joyX<0?' · esquerda':joyX>0?' · direita':'')+' · '+power+'% do limite configurado';
}
function setJoyDirection(d){setJoyAxes(d===10||d===3?-100:d===11||d===4?100:0,d===1?100:d===2?-100:0);}
async function joyPump(){
 clearTimeout(joyTimer);const generation=joyGeneration;
 if(joyPointer===null)return;
 if(!busy){const ok=await send('joy',joyDirection);if(generation!==joyGeneration)return;if(ok===false){stopJoystick();return;}}
 if(joyPointer!==null)joyTimer=setTimeout(joyPump,200);
}
function stopJoystick(transmit=true){
 const active=joyPointer!==null;joyPointer=null;joyGeneration++;clearTimeout(joyTimer);setJoyDirection(0);$('joyKnob').style.transform='translate(0px,0px)';
 if(active&&transmit)send('joy',0);
}
function beginJoystick(e,element){
 if(current27===5&&st?.nav?.task!==2)return false;
 if(joyPointer!==null||!connected||busy||!st)return false;
 if((st.diag.controllerPresent&&!st.diag.controller)||st.sensors.training||st.sensors.autoRunning||st.sensors.autoRecovering||st.sensors.calibrating){$('msg').textContent='Pare os testes ou aguarde a calibração antes de usar o joystick.';return false;}
 e.preventDefault();joyPointer=e.pointerId;joyGeneration++;element.setPointerCapture(e.pointerId);return true;
}
function moveJoystick(e){
 if(e.pointerId!==joyPointer)return;
 const r=$('joyPad').getBoundingClientRect(),radius=r.width/2-40;
 let x=e.clientX-r.left-r.width/2,y=e.clientY-r.top-r.height/2;
 const length=Math.hypot(x,y);if(length>radius){x=x*radius/length;y=y*radius/length;}
 $('joyKnob').style.transform=`translate(${x}px,${y}px)`;setJoyAxes(x/radius*100,-y/radius*100);
}
$('joyPad').addEventListener('pointerdown',e=>{if(beginJoystick(e,$('joyPad'))){moveJoystick(e);joyPump();}});
$('joyPad').addEventListener('pointermove',moveJoystick);
for(const element of [$('joyPad'),...document.querySelectorAll('.joyKey')]){
 element.style.touchAction='none';
 if(element!==$('joyPad'))element.addEventListener('pointerdown',e=>{if(beginJoystick(e,element)){setJoyDirection(Number(element.dataset.dir));joyPump();}});
 for(const event of ['pointerup','pointercancel','lostpointercapture'])element.addEventListener(event,e=>{if(e.pointerId===joyPointer)stopJoystick();});
}
window.addEventListener('blur',()=>stopJoystick());window.addEventListener('pagehide',()=>stopJoystick());
document.addEventListener('visibilitychange',()=>{if(document.hidden)stopJoystick();});

function reportVisibility(visible){
 pageLog('Página '+(visible?'visível':'oculta/tela bloqueada'));saveBrowserLog();
 if(!visible&&st&&st.diag.controller){const data=new URLSearchParams({op:'diag_visibility',delta:'0',cid:clientId,id:'0'});try{navigator.sendBeacon('/cmd',data)}catch(e){}}
 if(visible)schedulePoll(50);
}
document.addEventListener('visibilitychange',()=>reportVisibility(!document.hidden));
window.addEventListener('pagehide',()=>reportVisibility(false));
window.addEventListener('online',()=>schedulePoll(50));
const dist27=(a,b)=>Math.hypot(a.x-b.x,a.y-b.y);
function clear27(){if(st?.nav&&!st.nav.task){plan27=[];render27()}}
function undo27(){if(st?.nav&&!st.nav.task){plan27.pop();render27()}}
let next36=0,timer36,working36=false;
async function ota36(action){
 if(working36)return;
 if(action==='install'&&!confirm('Instalar v'+next36+' e reiniciar o KANI?'))return;
 if(action==='forget'&&!confirm('Apagar a rede externa salva?'))return;
 working36=true;clearTimeout(timer36);
 const body=new URLSearchParams({action,version:next36});
 if(action==='save'){
  body.set('ssid',$('ssid36').value);body.set('pw',$('pw36').value);
  if($('install37').checked&&!confirm('Autorizar instalação automática de versões estáveis com sinais desligados?')){working36=false;return;}
  body.set('install37',+$('install37').checked);
  body.set('auto',+$('auto36').checked);body.set('beta',+$('beta36').checked);$('pw36').value='';
 }
 try{
  let r=await fetch('/ota36',{method:'POST',headers:{'X-Kani':'ota'},body,signal:AbortSignal.timeout(9000)});
  const msg=await r.text();$('info36').textContent=msg;
  if(r.ok&&(action==='save'||action==='forget')){$('ssid36').value='';delete $('panel36').dataset.loaded}
  if(r.ok&&action==='forget')for(const id of ['beta36','auto36','install37'])$(id).checked=false;
  next36=Number(msg.match(/Disponível v(\d+)/)?.[1]||0);
  $('install36').disabled=!next36;
  if(action==='status'&&msg.startsWith('Wi-Fi salvo')&&!$('panel36').dataset.loaded){
   $('install37').checked=msg.includes('instalação automática');$('auto36').checked=msg.includes('consulta automática');$('beta36').checked=msg.includes('Beta');$('panel36').dataset.loaded='1';
  }
  if(r.status===202||/…|%$/.test(msg))timer36=setTimeout(()=>ota36('status'),1800);
 }catch(e){$('info36').textContent='Reconecte ao KANI e reabra esta seção para consultar o estado.'}
 finally{working36=false}
}

function go27(){if(plan27.length&&st&&!st.nav.task)send('nav_draw',plan27.map(p=>p.x+','+p.y).join(';'),st.nav.epoch)}
function finish27(){stopJoystick(false);send('nav_end')}
function paint27(cv,n,path,trail){
 const c=cv.getContext('2d'),w=cv.width,h=cv.height;
 let scale=3;
 for(const p of [...path,...trail,n])scale=Math.min(scale,(w/2-38)/Math.max(1,Math.abs(p.x)),(h/2-38)/Math.max(1,Math.abs(p.y)));
 if(pen27!==null&&cv.id==='mapDraw'&&cv.scale27)scale=cv.scale27;
 cv.scale27=scale;
 c.setTransform(1,0,0,1,w/2,h/2);c.fillStyle='#101923';c.fillRect(-w/2,-h/2,w,h);
 let unit=10;while(scale*unit<19)unit*=2;
 const gap=unit*scale;
 for(let k=0;k<=w/2/gap;k++)for(let sign of [-1,1]){
  const a=k*gap*sign;c.strokeStyle=k?'#253447':'#465d73';c.lineWidth=k?1:2;
  c.beginPath();c.moveTo(a,-h/2);c.lineTo(a,h/2);c.moveTo(-w/2,a);c.lineTo(w/2,a);c.stroke();
 }
 c.font='bold 24px system-ui';c.fillStyle='#b7cbdc';c.fillText(unit+' cm / div',16-w/2,33-h/2);
 function line(pts,color,size){
  c.lineWidth=size;c.lineCap=c.lineJoin='round';c.strokeStyle=color;c.beginPath();
  for(const p of pts)c.lineTo(p.x*scale,-p.y*scale);c.stroke();
 }
 line(path,'#579fff',11);line(trail,'#ff414b',6);
 if(path.length){let p=path.at(-1);c.fillStyle='#9ecbff';c.beginPath();c.arc(p.x*scale,-p.y*scale,9,0,Math.PI*2);c.fill()}
 c.save();c.translate(n.x*scale,-n.y*scale);c.rotate(n.h*Math.PI/180);c.fillStyle='#ffca69';c.strokeStyle='#111b26';c.lineWidth=4;
 c.beginPath();c.moveTo(0,-28);c.lineTo(19,19);c.lineTo(0,11);c.lineTo(-19,19);c.closePath();c.fill();c.stroke();c.restore();
}
function render27(){
 const n=st.nav,key=st.diag.boot+'/'+n.epoch,pt={x:n.x,y:n.y};
 if(epoch27!==key){
  if(epoch27.split('/')[0]!==st.diag.boot||n.task===2)taught27=[];
  epoch27=key;trail27=[];plan27=[];pen27=null;
 }
 if(!trail27.length||dist27(pt,trail27.at(-1))>.15){trail27.push(pt);if(trail27.length>1200)trail27.shift()}
 if(n.task===2||lastTask27===2)taught27=trail27.slice();
 lastTask27=n.task;
 const scale=n.cm?n.cm.toFixed(2)+' cm/ciclo':'escala provisória de 4 cm/ciclo';
 const info=n.msg+' · '+scale+' · '+Math.round(n.h)+'°';
 $('profiles27').textContent=(n.profiles||[]).slice().sort((a,b)=>b[3]-a[3]).map(([a,h,v,d,k])=>(k?'★ ':'')+d+' cm/ciclo · amplitude '+a+'% · altura '+h+'% · vel. '+v).join(' \n')||'Nenhum avanço salvo';
 $('profiles27').style.whiteSpace='pre-line';
 $('info27').textContent=info+' · esquerda '+n.left+'°/ciclo · direita '+n.right+'°/ciclo'+(n.task>=4?' · '+n.half/2+' ciclos':'')+' · '+(st.sensors.rangeValid?st.sensors.distance/10+' cm à frente':'sem leitura frontal');
 const drawing=n.task===1;
 if(!drawing&&plan27.origin&&dist27(pt,plan27.origin)>1&&lastPlan27!==1){plan27=[]}
 if(!drawing&&lastPlan27===1)plan27=[];
 lastPlan27=n.task;
 $('drawInfo').textContent=info+' · '+(drawing?n.point+' / ':'')+plan27.length+' pontos'+(!n.cm?' · Calibre o avanço em Configuração':'');
 $('teachInfo').textContent=info+' · '+n.count+' comandos'+(n.ready?' · gravação disponível':'');
 const why=busy?'Enviando comando':n.task?'Percurso ou teste em andamento':!plan27.length?'Desenhe a partir da seta':'';
 $('go27').disabled=!!why;$('go27').title=why;
 $('drawInfo').style.color=n.estimate?'#ffd354':'';
 $('drawInfo').textContent+=(n.estimate===1?' · Estimativa pela marcha mais próxima':n.estimate===2?' · Estimativa inicial sem calibração':'')+(why?' · '+why:'');
 $('rec27').disabled=busy||!!n.task;$('end27').disabled=busy||n.task!==2;
 $('play27').disabled=busy||!!n.task||!n.ready||!n.aligned;$('align27').disabled=busy||!!n.task||!n.ready;
 if(current27===4)paint27($('mapDraw'),n,plan27.length?[plan27.origin,...plan27]:[],trail27);
 if(current27===5)paint27($('mapTeach'),n,taught27,n.task===2?[]:trail27);
}
let lastPlan27=0;
const pad27=$('mapDraw');
function point27(e,drag){
 if(e.pointerId!==pen27||!st?.nav||st.nav.task)return;
 const b=pad27.getBoundingClientRect(),s=pad27.scale27;
 if(!b.width||!s)return;
 const p={x:Math.round(((e.clientX-b.left)/b.width-.5)*pad27.width/s),y:Math.round((.5-(e.clientY-b.top)/b.height)*pad27.height/s)};
 if(!plan27.length)plan27.origin={x:st.nav.x,y:st.nav.y};
 if(dist27(p,plan27.at(-1)||plan27.origin)<Math.max(drag?8:3,st.nav.cm*.8))return;
 if(plan27.length>=64){$('drawInfo').textContent='Limite de 64 pontos';return}
 plan27.push(p);
 while(plan27.length>=2){
  const a=plan27.at(-3)||plan27.origin,b=plan27.at(-2),len=dist27(a,p);
  if(!len||dist27(a,b)>len||dist27(b,p)>len||Math.abs((p.y-a.y)*(b.x-a.x)-(p.x-a.x)*(b.y-a.y))/len>2)break;
  plan27.splice(-2,1);
 }
 render27();
}
pad27.onpointerdown=e=>{if(!st?.nav||st.nav.task||st.motion||pen27!==null)return;pen27=e.pointerId;pad27.setPointerCapture(pen27);point27(e,false)};
pad27.onpointermove=e=>point27(e,true);
pad27.onpointerup=e=>{point27(e,false);pen27=null};
pad27.onlostpointercapture=()=>pen27=null;

let steps28=[],pending28=0,inflight28=false,starting28=false,timer28=0,gen28=0;
const local28='kani.moves.28',sticks28=Array.from({length:8},(_,i)=>$('axis28_'+i));
const notice28=t=>$('notice28').textContent=t;
const axes28=()=>sticks28.map(e=>Number(e.value));
function toPct28(s,i){
 const [a,b]=endpoints(s,i),d=s.target-s.zero;
 if(!d)return 0;
 return Math.round(Math.max(-100,Math.min(100,d*(a-s.zero)>0?100*d/(a-s.zero):-100*d/(b-s.zero))));
}
function cancel28(){quickToken31++;pending28=0;gen28++;clearTimeout(timer28)}
function leave28(){
 quickToken31++;
 const owned=st?.diag?.controller&&(st.edit28?.step||st.edit28?.moving);
 if(owned||inflight28||starting28||pending28)send('halt');
 cancel28()
}
document.addEventListener('visibilitychange',()=>{if(document.hidden&&(current27===6||current27===9||current27===true))leave28()});
function sync28(){
 if(!st?.edit28)return;
 const e=st.edit28,q=st.sensors;
 const lock=!connected||!!e.step||!!st.motion||!!st.nav.task||q.training||q.autoRunning||q.calibrating||q.autoRecovering||st.explore>=0||(st.diag.controllerPresent&&!st.diag.controller)||st.servos.some(s=>s.cycling);
 sticks28.forEach((el,i)=>{
  el.disabled=!!lock;
  if(!busy&&!inflight28&&!pending28&&!starting28){
   el.value=toPct28(st.servos[i],i);$('num28_'+i).textContent=el.value;
  }
 });
 $('status28').textContent=e.step?'Etapa '+e.step+' de '+e.total+' · ciclo '+e.round:e.moving?'Movendo as patas…':steps28.length+' de 40 etapas';
 for(let i=0;i<steps28.length;i++)$('row28_'+i)?.classList.toggle('live28',e.step===i+1&&e.total===steps28.length);
}
function axis28(i,value){
 if(current27!==6||sticks28[i].disabled)return;
 $('num28_'+i).textContent=value;pending28|=1<<i;
 if(!inflight28){clearTimeout(timer28);timer28=setTimeout(flush28,32)}
}
async function flush28(){
 if(!pending28||inflight28)return;
 if(!connected||document.hidden||current27!==6){cancel28();return}
 if(busy){timer28=setTimeout(flush28,50);return}
 const mask=pending28,g=gen28;pending28=0;inflight28=true;
 const ok=await send('axis28',[mask,...axes28()].join(','),st.edit28.epoch);
 inflight28=false;
 if(g===gen28&&!ok){cancel28();notice28('Confira o aviso no topo antes de continuar.')}
 if(pending28)timer28=setTimeout(flush28,40);
}
const in28=(n,a,b)=>Number.isInteger(n)&&n>=a&&n<=b;
function valid28(f){return f&&in28(f.ms,100,30000)&&in28(f.pause,0,30000)&&Array.isArray(f.axes)&&f.axes.length===8&&f.axes.every(v=>in28(v,-100,100))}
function frame28(){return {ms:Number($('ms28').value),pause:Number($('pause28').value),axes:axes28()}}
function copy28(){
 if(!st)return;
 const lines=axes28().map((v,i)=>{
  let s=st.servos[i],p=endpoints(s,i)[v>=0?0:1];
  return names[i]+' '+v+'% · '+(s.zero+Math.trunc((p-s.zero)*Math.abs(v)/100))+' µs'
 });
 const t=$('transfer28');t.value=lines.join('\n');
 try{t.focus({preventScroll:true});t.select();if(document.execCommand('copy'))return notice28('Posições copiadas.')}catch{}
 notice28('Copie as posições no campo abaixo.');
}
let catalog29=[],notes29=[],editing29=-1,loaded29=false,rev29=0;
const sel29=k=>$(k==='c'?'saved31':k==='m'?'saved28':'bank29'),name29=k=>$(k==='c'?'sceneName31':k==='m'?'name28':'soundName29');
const text29=(k,t)=>$(k==='c'?'info31':k==='m'?'notice28':'feedback29').textContent=t;
const esc29=t=>String(t).replaceAll('&','&amp;').replaceAll('<','&lt;').replaceAll('>','&gt;').replaceAll('"','&quot;');
async function disk29(op,key='',item=null){
 const data=new URLSearchParams({op,key,cid:clientId});
 if(item){data.set('name',item.name);data.set('body',JSON.stringify(item))}
 const r=await fetch('/files29',{method:'POST',body:data,cache:'no-store'});
 if(!r.ok)throw Error(await r.text());
 return op==='get'||op==='list'?await r.json():await r.text();
}
async function refresh29(selected=''){
 const rev=++rev29;
 try{
  const result=await disk29('list');
  if(rev!==rev29)return;
  catalog29=result.items;loaded29=true;quickList31();sceneOptions31();
  for(const k of ['m','s','c']){
   const sel=sel29(k),old=selected[0]===k?selected:sel.value;
   sel.innerHTML='';
   for(const [id,name] of catalog29)if(id[0]===k)sel.add(new Option(name,id));
   if(old&&catalog29.some(a=>a[0]===old))sel.value=old;
  }
  $('spaceM29').textContent=$('spaceS29').textContent='ESP32 · '+Math.round(result.used/1024)+' KiB usados · '+Math.floor((result.total-result.used)/1024)+' KiB livres';
  if(!st?.edit28?.step)list28();
 }catch(e){if(rev!==rev29)return;loaded29=false;$('quickMsg31').textContent=e.message;$('spaceM29').textContent=$('spaceS29').textContent=e.message}
}
async function put29(k,item,skip=false){
 if(!item.name||item.name.length>48)throw Error('Digite um nome de até 48 caracteres.');
 await refresh29();
 if(!loaded29)throw Error($('spaceM29').textContent||'Veja Configuração → Armazenamento.');
 const prior=catalog29.find(([id,n])=>id[0]===k&&n===item.name);
 if(prior&&skip)return false;
 const id=prior?prior[0]:k+Array.from(crypto.getRandomValues(new Uint8Array(8)),v=>v.toString(16).padStart(2,'0')).join('');
 await disk29('put',id,item);await refresh29(id);return true
}
function pack28(rows){return {format:rows.some(f=>f.rule||f.action)?'kani31':'kani29',name:$('name28').value.trim(),rate:in28(Number($('rate28').value),25,300)?Number($('rate28').value):100,steps:rows}}
async function save28(rows=steps28){
 try{const obj=pack28(rows);if(!moveOK29(obj))throw Error('Confira as etapas e o limite de 256 notas por movimento.');
 await put29('m',obj);notice28('Salvo no ESP32.')}catch(e){notice28(e.message)}
}
function savePose28(){save28([frame28()])}
async function rename29(k){
 try{
  const key=sel29(k).value,name=name29(k).value.trim();
  if(!key||!name||name.length>48||catalog29.some(([id,n])=>id[0]===k&&n===name))throw Error('Selecione um item e informe um novo nome disponível.');
  const obj=await disk29('get',key);obj.name=name;
  await disk29('put',key,obj);await refresh29(key);text29(k,'Nome alterado.');
 }catch(e){text29(k,e.message)}
}
async function remove29(k){
 const key=sel29(k).value;if(!key)return;
 const entry=catalog29.find(a=>a[0]===key);
 if(!entry||!confirm('Excluir '+(k==='c'?'a cena':k==='m'?'o movimento':'o som')+' “'+entry[1]+'” do KANI? Esta ação não pode ser desfeita.'))return;
 try{await disk29('delete',key);await refresh29();text29(k,'Excluído do ESP32.')}catch(e){text29(k,e.message)}
}
async function migrate29(){
 let n=0,skip=0;
 try{
  for(const obj of saved28List()){
   if(!moveOK29(obj)||!obj.name){skip++;continue}
   if(await put29('m',obj,true))n++;else skip++;
  }
  notice28(n+' migrados, '+skip+' ignorados (já existentes ou inválidos). Originais mantidos no navegador.');
 }catch(e){notice28(n+' migrados. '+e.message)}
}
async function load28(){
 try{if(sel29('m').value)apply28(await disk29('get',sel29('m').value))}catch(e){notice28(e.message)}
}
function soundOK29(o){return o?.format==='kaniSound29'&&typeof o.name==='string'&&o.name.length<=48&&in28(o.tempo,50,200)&&Array.isArray(o.notes)&&in28(o.notes.length,1,128)&&o.notes.every(noteOK29)}
function moveOK29(o){return ['kani28','kani29','kani31'].includes(o?.format)&&typeof o.name==='string'&&in28(o.name.length,0,48)&&Array.isArray(o.steps)&&in28(o.steps.length,1,40)&&o.steps.every(f=>valid28(f)&&validRule31(f)&&(!f.sound||soundOK29(f.sound)))&&o.steps.reduce((n,f)=>n+(f.sound?.notes.length||0),0)<=256}
function noteOK29(t){return Array.isArray(t)&&t.length===3&&in28(t[0],40,5000)&&in28(t[1],10,10000)&&in28(t[2],0,10000)}
function tonesWire29(o){
 if(!o)return '0,';
 return [o.notes.length,...o.notes.flatMap(([hz,ms,gap])=>[hz,Math.max(10,Math.round(ms*100/o.tempo)),Math.round(gap*100/o.tempo)])].join(',')+','
}
function tone29(){return ['hz29','ms29','gap29'].map(k=>Number($(k).value))}
function packSound29(notes=notes29){return {format:'kaniSound29',name:$('soundName29').value.trim(),tempo:Number($('tempo29').value),notes}}
function pitch29Change(){
 const o=Number($('oct29').value),k=$('pitch29').value;
 if(k!==''&&in28(o,2,7))$('hz29').value=Math.round(440*Math.pow(2,(12*(o+1)+Number(k)-69)/12))
}
$('pitch29').add(new Option('Livre',''));
['Dó','Dó♯','Ré','Ré♯','Mi','Fá','Fá♯','Sol','Sol♯','Lá','Lá♯','Si'].forEach((n,i)=>$('pitch29').add(new Option(n,i)));
function action29(title,icon,js){return '<button title="'+title+'" aria-label="'+title+'" onclick="'+js+'">'+icon+'</button>'}
function line29(i,mode){
 const call=(title,icon,act)=>action29(title,icon,(mode?'noteEdit29':'change28')+'('+i+','+act+')');
 return call('Duplicar','⧉',"'copy'")+call('Subir','↑',-1)+call('Descer','↓',1)+call('Excluir','×',"'del'")
}
function soundList29(){
 editing29=-1;$('update29').disabled=true;
 $('tones29').innerHTML=notes29.map(([hz,ms,gap],i)=>'<article><b>'+(i+1)+'</b><code>'+hz+' Hz · '+ms+' ms + '+gap+' ms</code>'+action29('Testar','▷','hear29([notes29['+i+']])')+action29('Editar','✎','editTone29('+i+')')+line29(i,true)+'</article>').join('');
 text29('s',notes29.length+' de 128 notas');
}
function editTone29(i){
 editing29=i;$('update29').disabled=false;
 ['hz29','ms29','gap29'].forEach((k,j)=>$(k).value=notes29[i][j]);$('pitch29').value='';
 text29('s','Editando nota '+(i+1))
}
function add29(replace=false){
 let n=tone29();if(!noteOK29(n))return text29('s','Use 40–5000 Hz, duração 10–10000 ms e pausa 0–10000 ms.');
 if(replace&&editing29>=0)notes29[editing29]=n;else if(notes29.length<128)notes29.push(n);soundList29()
}
function noteEdit29(i,a){
 if(a==='del')notes29.splice(i,1);else if(a==='copy'){if(notes29.length<128)notes29.splice(i+1,0,notes29[i])}
 else if(notes29[i+a])[notes29[i+a],notes29[i]]=[notes29[i],notes29[i+a]];
 soundList29()
}
function checkedSound29(notes=notes29){
 const o=packSound29(notes);if(!soundOK29(o))throw Error('Confira notas e andamento (50–200%).');return o
}
function hear29(notes){try{send('test29',tonesWire29(checkedSound29(notes)))}catch(e){text29('s',e.message)}}
async function saveSound29(){try{await put29('s',checkedSound29());text29('s','Som salvo no ESP32.')}catch(e){text29('s',e.message)}}
function displaySound29(o){
 if(!soundOK29(o))throw Error('Som inválido.');
 notes29=o.notes;$('soundName29').value=o.name;$('tempo29').value=o.tempo;soundList29()
}
async function loadSound29(){try{if(sel29('s').value)displaySound29(await disk29('get',sel29('s').value))}catch(e){text29('s',e.message)}}
async function importSound29(el){try{if(el.files[0]?.size>32000)throw Error('Arquivo grande demais');displaySound29(JSON.parse(await el.files[0].text()))}catch(e){text29('s','JSON inválido.')}finally{el.value=''}}
function exportSound29(){
 try{const o=checkedSound29(),a=document.createElement('a');a.href=URL.createObjectURL(new Blob([JSON.stringify(o)],{type:'application/json'}));a.download=(o.name||'som')+'.json';a.click();setTimeout(()=>URL.revokeObjectURL(a.href),1500)}catch(e){text29('s',e.message)}
}
async function bind29(i,id){
 if(!editable28())return;
 const old=steps28[i];if(!old)return;
 try{
  if(id==='keep')return;
  const sound=id?.startsWith('orig')?factoryS31[+id.slice(4)]:id?await disk29('get',id):null;
  if(sound&&!soundOK29(sound))throw Error('Som inválido');
  if(steps28[i]!==old||!editable28())return;
  const next={...old,sound},all=steps28.slice();all[i]=next;
  if(!moveOK29(pack28(all)))throw Error('Máximo de 256 notas somadas nas etapas.');
  steps28[i]=next;notice28(sound?'Cópia do som vinculada. Salve o movimento.':'Som removido.');
 }catch(e){notice28(e.message)}finally{list28()}
}
function list28(){
 const options=factoryS31.map((o,j)=>'<option value="orig'+j+'">♫ '+esc29(o.name)+'</option>').join('')+catalog29.filter(([k])=>/^s[a-f0-9]{16}$/.test(k)).map(([id,n])=>'<option value="'+id+'">'+esc29(n)+'</option>').join('');
 $('steps28').innerHTML=steps28.map((f,i)=>'<article id="row28_'+i+'"><b>'+(i+1)+'</b><code>'+f.ms+' ms + '+f.pause+' ms</code><code>'+esc29(describe31(f))+'</code><select aria-label="Som da etapa '+(i+1)+'" onchange="bind29('+i+',this.value)">'+(f.sound?'<option value="keep">♫ '+esc29(f.sound.name)+'</option>':'')+'<option value="">Sem som</option>'+options+'</select>'+action29('Editar ação e tempos','⚙','edit31('+i+')')+action29('Testar','▷','play28('+i+')')+action29('Atualizar posição e tempos','✎',"change28("+i+",'edit')")+line29(i,false)+'</article>').join('');
 $('status28').textContent=steps28.length+' de 40 etapas';
}
let initTof29=false;
function preset29(){
 const p=Number($('profile29').value);
 $('signal29').value=p ? 0.10 : 0.25;$('pre29').value=p?18:14;$('final29').value=p?14:10
}
async function applyTof29(){
 const v=['profile29','limit29','signal29','pre29','final29'].map(id=>Number($(id).value));v[2]=Math.round(v[2]*100);
 if(await send('optics29',v.join(',')))initTof29=false;
}
function diagnostics29(q){
 if(!st.optics)return;
 const [p,limit,signal,pre,end,raw,filtered,good,bad]=st.optics;
 if(!initTof29){['profile29','limit29','signal29','pre29','final29'].forEach((id,i)=>$(id).value=[p,limit,signal/100,pre,end][i]);initTof29=true}
 const label={0:'válida',1:'incerteza alta',2:'sinal fraco',3:'alcance mínimo',4:'fase sem retorno útil',5:'falha de hardware',250:'sem retorno',251:'acima do máximo',252:'erro de comunicação',253:'sem nova amostra',255:'sem medida'};
 $('diag29').textContent=(q.tof?['Rápido','Equilibrado','Longo alcance'][p]:'Sensor ausente')+' · bruto '+(raw<0?'—':raw+' mm')+' · filtrado '+(filtered<0?'—':(filtered/10).toFixed(1)+' cm')+' · '+(label[q.rangeStatus]||'inválida')+' ('+q.rangeStatus+') · '+good+' válidas / '+bad+' inválidas · '+(good+bad?(100*good/(good+bad)).toFixed(1)+'% válidas':'aguardando');
}
function editable28(){
 if(starting28||st?.edit28?.step){notice28('Pare a reprodução para editar.');return false}
 return true;
}
function add28(){
 if(!editable28())return;
 let f=frame28();if(!valid28(f)||steps28.length>=40)return notice28('Use até 40 etapas, duração de 100 a 30000 ms e pausa de 0 a 30000 ms.');
 steps28.push(f);list28();notice28('Posição adicionada.')
}
function change28(i,action){
 if(!editable28())return;
 if(action==='edit'){
  let f=frame28();if(!valid28(f))return notice28('Confira os tempos.');
  steps28[i]={...steps28[i],...f};
 }else if(action==='copy'){
  if(steps28.length>=40)return notice28('Limite de 40 etapas.');
  steps28.splice(i+1,0,clone31(steps28[i]));
 }else if(action==='del')steps28.splice(i,1);
 else if(steps28[i+action])[steps28[i],steps28[i+action]]=[steps28[i+action],steps28[i]];
 list28()
}
async function play28(i,quick=null,blocks=''){
 if(!editable28()||busy||!connected||pending28||inflight28)return notice28('Aguarde a conexão e os servos.');
 let rows=quick|| (i===undefined?steps28:[steps28[i]]),loops=quick||i!==undefined?1:$('forever28').checked?0:Number($('loops28').value),rate=quick?100:Number($('rate28').value);
 if(!rows.length||!rows.every(valid28)||!in28(loops,i===undefined&&$('forever28').checked?0:1,999)||!in28(rate,25,300))return notice28('Confira as etapas, ciclos (1–999) e velocidade (25–300%).');
 if(i!==undefined){$('ms28').value=rows[0].ms;$('pause28').value=rows[0].pause}
 if(!moveOK29(pack28(rows)))return notice28('Confira os sons. Limite de 256 notas.');
 starting28=true;
 let ok=await send('play28',[rows.length,loops,rate,...rows.flatMap(f=>[f.ms,f.pause,...f.axes])].join(','),st.edit28.epoch,rows.map(f=>tonesWire29(f.sound)).join(''),rows.map(f=>(f.action??0)+',').join('')+blocks);
 starting28=false;notice28(ok?'Reprodução iniciada.':$('msg').textContent);
}
function saved28List(){try{const a=JSON.parse(localStorage.getItem(local28)||'[]');if(Array.isArray(a))return a}catch{}return []}
function apply28(obj){
 if(!editable28())return;
 if(!moveOK29(obj))return notice28('Arquivo inválido ou acima de 256 notas.');
 $('rate28').value=in28(obj.rate,25,300)?obj.rate:100;steps28=obj.steps;$('name28').value=obj.name.slice(0,48);list28();notice28('Lista carregada. Use Testar para mover as patas.')
}
function export28(){
 if(!steps28.length)return notice28('Adicione uma posição primeiro.');
 const data=JSON.stringify(pack28(steps28));$('transfer28').value=data;
 const a=document.createElement('a');a.href=URL.createObjectURL(new Blob([data],{type:'application/json'}));a.download=($('name28').value.trim()||'KANI')+'.json';a.click();setTimeout(()=>URL.revokeObjectURL(a.href),1500);
}
function import28(){try{apply28(JSON.parse($('transfer28').value))}catch{notice28('Confira o JSON.')}}
async function file28(el){try{const f=el.files[0];if(!f||f.size>64000)return notice28('Selecione um JSON de até 64 KB.');$('transfer28').value=await f.text();import28()}finally{el.value=''}}
const factoryM31=[{"format":"kani31","name":"Andar frente","steps":[{"action":1,"axes":[0,0,0,0,0,0,0,0],"ms":4000,"pause":0}]},{"format":"kani31","name":"Andar trás","steps":[{"action":2,"axes":[0,0,0,0,0,0,0,0],"ms":4000,"pause":0}]},{"format":"kani31","name":"Girar esquerda","steps":[{"action":3,"axes":[0,0,0,0,0,0,0,0],"ms":4000,"pause":0}]},{"format":"kani31","name":"Girar direita","steps":[{"action":4,"axes":[0,0,0,0,0,0,0,0],"ms":4000,"pause":0}]},{"format":"kani31","name":"Dançar","steps":[{"action":5,"axes":[0,0,0,0,0,0,0,0],"ms":4000,"pause":0}]},{"format":"kani31","name":"Agachar","steps":[{"action":6,"axes":[0,0,0,0,0,0,0,0],"ms":3000,"pause":0}]},{"format":"kani31","name":"Levantar","steps":[{"action":7,"axes":[0,0,0,0,0,0,0,0],"ms":3000,"pause":0}]},{"format":"kani31","name":"Pulo frontal","steps":[{"action":8,"axes":[0,0,0,0,0,0,0,0],"ms":3000,"pause":0}]},{"format":"kani31","name":"Andar esquerda","steps":[{"action":10,"axes":[0,0,0,0,0,0,0,0],"ms":4000,"pause":0}]},{"format":"kani31","name":"Andar direita","steps":[{"action":11,"axes":[0,0,0,0,0,0,0,0],"ms":4000,"pause":0}]},{"format":"kani31","name":"Tchau · mão esquerda","steps":[{"action":12,"axes":[0,0,0,0,0,0,0,0],"ms":3000,"pause":0}]},{"format":"kani31","name":"Tchau · mão direita","steps":[{"action":13,"axes":[0,0,0,0,0,0,0,0],"ms":3000,"pause":0}]},{"format":"kani31","name":"Reverência","steps":[{"action":14,"axes":[0,0,0,0,0,0,0,0],"ms":3000,"pause":0}]},{"format":"kani31","name":"Espreguiçar","steps":[{"action":15,"axes":[0,0,0,0,0,0,0,0],"ms":3000,"pause":0}]},{"format":"kani31","name":"Fazer carinho","steps":[{"action":16,"axes":[0,0,0,0,0,0,0,0],"ms":3000,"pause":0}]},{"format":"kani31","name":"Reboladinha","steps":[{"action":17,"axes":[0,0,0,0,0,0,0,0],"ms":3000,"pause":0}]},{"format":"kani31","name":"Dar patinha · esquerda","steps":[{"action":18,"axes":[0,0,0,0,0,0,0,0],"ms":3000,"pause":0}]},{"format":"kani31","name":"Dar patinha · direita","steps":[{"action":19,"axes":[0,0,0,0,0,0,0,0],"ms":3000,"pause":0}]},{"format":"kani31","name":"Flexão","steps":[{"action":20,"axes":[0,0,0,0,0,0,0,0],"ms":3000,"pause":0}]},{"format":"kani31","name":"Balanço do corpo","steps":[{"action":22,"axes":[0,0,0,0,0,0,0,0],"ms":3000,"pause":0}]},{"format":"kani31","name":"Tchau alternado · duas patas","steps":[{"action":23,"axes":[0,0,0,0,0,0,0,0],"ms":3000,"pause":0}]},{"format":"kani31","name":"Agachar / levantar","steps":[{"action":24,"axes":[0,0,0,0,0,0,0,0],"ms":3000,"pause":0}]},{"format":"kani31","name":"Respirar","steps":[{"action":25,"axes":[0,0,0,0,0,0,0,0],"ms":3000,"pause":0}]}],factoryS31=[{"format":"kaniSound29","name":"Olá!","notes":[[880,90,40],[1320,110,0],[1760,130,0]],"tempo":100},{"format":"kaniSound29","name":"Feliz","notes":[[660,90,0],[880,90,0],[1100,100,0],[880,100,0],[1320,180,0]],"tempo":100},{"format":"kaniSound29","name":"Robô","notes":[[440,80,60],[440,80,0],[880,180,0]],"tempo":100},{"format":"kaniSound29","name":"Curioso","notes":[[1200,60,0],[800,60,0],[1400,60,0],[900,60,0],[1600,100,0]],"tempo":100},{"format":"kaniSound29","name":"Soninho","notes":[[880,180,0],[660,180,0],[440,240,0]],"tempo":100},{"format":"kaniSound29","name":"Melodia","notes":[[523,120,0],[659,120,0],[784,120,0],[1047,180,0],[784,120,0],[659,120,0],[523,220,0]],"tempo":100},{"format":"kaniSound29","name":"Buzina","notes":[[880,160,55],[880,230,0]],"tempo":100},{"format":"kaniSound29","name":"Boas-vindas Wi-Fi","notes":[[659,100,0],[784,100,0],[988,140,0],[1319,220,0]],"tempo":100},{"format":"kaniSound29","name":"Som Feliz","notes":[[370,130,20],[370,150,0],[392,150,0],[440,130,20],[440,150,0],[392,150,0],[370,150,0],[330,250,0]],"tempo":100},{"format":"kaniSound29","name":"Que susto!","notes":[[740,55,0],[1175,60,0],[1760,110,60],[1568,58,30],[1760,92,65],[988,125,0]],"tempo":100},{"format":"kaniSound29","name":"Tudo girando","notes":[[784,100,0],[622,110,0],[698,100,0],[523,130,0],[587,110,0],[440,145,0],[494,125,0],[370,155,45],[392,110,0],[294,240,0]],"tempo":100}];
const metrics31=['Acel. X (g)','Acel. Y (g)','Acel. Z (g)','Giro X (°/s)','Giro Y (°/s)','Giro Z (°/s)','Acel. angular X (°/s²)','Acel. angular Y (°/s²)','Acel. angular Z (°/s²)','Roll (°)','Pitch (°)','Yaw (°)','Acel. total (g)','MPU (°C)','Distância (cm)','Bateria (V)'];
const ops31=['<','≤','>','≥'],clone31=o=>JSON.parse(JSON.stringify(o));
const labels31={'-2':'Parar sequência','-1':'Próxima etapa',0:'Pose dos controles'};
factoryM31.forEach((o,i)=>{labels31[o.steps[0].action]=o.name;$('factoryM31').add(new Option(o.name,i))});
factoryS31.forEach((o,i)=>$('factoryS31').add(new Option(o.name,i)));
metrics31.forEach((n,i)=>$('metric31').add(new Option(n,i)));
for(const [k,n] of Object.entries(labels31))$('do31').add(new Option(n,k));
let editing31=null;
const mode31=v=>Number.isInteger(v)&&Object.prototype.hasOwnProperty.call(labels31,v);
function validRule31(f){return f.rule===undefined&&(f.action===undefined||mode31(f.action))}
function describe31(f){return f.action?labels31[f.action]:f.axes.join(' · ')}
function new31(){
 if(!editable28()||(steps28.length&&!confirm('Limpar as etapas do editor? Os arquivos salvos serão mantidos.')))return;
 steps28=[];editing31=null;$('update31').hidden=true;$('name28').value='';list28()
}
function edit31(i){
 if(!editable28())return;
 const f=steps28[i],a=f.rule;editing31=f;
 $('ms28').value=f.ms;$('pause28').value=f.pause;$('do31').value=f.action??0;
 $('update31').hidden=false;$('update31').textContent='Aplicar à etapa '+(i+1);$('builder31').open=true;$('builder31').scrollIntoView({block:'nearest'})
}
function add31(update=false){
 if(!editable28())return;
 const i=steps28.indexOf(editing31);
 if(update&&i<0)return notice28('Selecione novamente a etapa.');
 if(!update&&steps28.length>=40)return notice28('Limite de 40 etapas.');
 const f=frame28();f.action=+$('do31').value;
 if(!valid28(f)||!validRule31(f))return notice28('Confira os tempos e a ação.');
 if(update){f.sound=editing31.sound;f.axes=editing31.axes;steps28[i]=f}else steps28.push(f);
 editing31=null;$('update31').hidden=true;list28();notice28(update?'Etapa atualizada.':'Etapa adicionada.')
}
function quickList31(){
 const a=catalog29.filter(([id])=>/^m[a-f0-9]{16}$/.test(id));
 $('quick31').innerHTML=a.map(([id,n])=>'<button class="ok" onclick="quick31Run(\''+id+'\')">'+esc29(n)+'</button>').join('');
 $('quickMsg31').textContent=a.length?'Executa uma vez a 100% do ritmo do editor.':'Salve no Editor de Movimentos para criar botões aqui.'
}
let quickToken31=0;
async function quick31Run(key){
 const token=++quickToken31;
 try{
  const o=await disk29('get',key);
  if(token!==quickToken31||current27!==true||document.hidden)return;
  if(!moveOK29(o))throw Error('Movimento inválido.');
  await play28(undefined,o.steps);$('quickMsg31').textContent=$('notice28').textContent
 }catch(e){$('quickMsg31').textContent=e.message}
}
let scene31=[],sceneRev31=0;
function condition31(i,save){
 const b=scene31[i];if(!b||!b.kind)return;
 if(!save){
  $('kind31').value=b.kind;$('metric31').value=b.sensor;$('op31').selectedIndex=b.op;$('value31').value=b.value;$('timeout31').value=b.timeout;
  type31();info31('Ajuste os campos e clique em Aplicar condição no bloco '+(i+1)+'. Os movimentos serão mantidos.');return
 }
 try{
  const copy=scene31.slice();
  copy[i]={...b,sensor:+$('metric31').value,op:$('op31').selectedIndex,value:$('value31').valueAsNumber,timeout:$('timeout31').valueAsNumber};
  compile31(copy);scene31=copy;showScene31()
 }catch(e){info31(e.message)}
}
const info31=t=>$('info31').textContent=t;
function sceneOptions31(){
 for(const id of ['yes31','no31']){
  const sel=$(id),old=sel.value;sel.innerHTML='';
  const opts=[...factoryM31.map((o,i)=>['f'+i,o.name]),['skip','Próximo bloco'],['stop','Parar cena'],...catalog29.filter(([k])=>k[0]==='m').map(([k,n])=>[k,'Meu · '+n])];
  for(const [key,n] of opts)sel.add(new Option(n,key));
  sel.value=opts.some(a=>a[0]===old)?old:id==='yes31'?'f0':'skip'
 }
}
function type31(){
 const k=+$('kind31').value;
 for(const name of ['sensor','op','value','time'])$(name+'Field31').hidden=!k;
 $('noField31').hidden=k!==1;
 $('explain31').textContent=['Executa o movimento uma vez.','IF testa até o prazo. Use 0 ms para decidir imediatamente. Se a condição ocorrer, executa o primeiro movimento. Caso contrário, executa Senão.','WHILE repete enquanto a condição for verdadeira. Ao ficar falsa, interrompe o movimento e passa ao próximo bloco. Limite de 1 a 30.000 ms.'][k]
}
$('metric31').value=14;sceneOptions31();type31();
function compile31(list){
 if(!Array.isArray(list)||!list.length||list.length>40)throw Error('Use de 1 a 40 blocos.');
 let rows=[],blocks='';
 for(const b of list){
  if(!in28(b.kind,0,2)||!in28(b.sensor,0,15)||!in28(b.op,0,3)||!Number.isFinite(b.value)||Math.abs(b.value)>100000||!in28(b.timeout,b.kind===2?1:0,30000)||!moveOK29(b.yes)||(b.kind===1?!moveOK29(b.no):!!b.no))throw Error('Confira condição, tempo e movimentos.');
  const a=b.yes.steps,d=b.no?.steps||[];
  blocks+=[b.kind,b.sensor,b.op,Math.round(b.value*1000),b.timeout,a.length,d.length].join(',')+',';
  rows.push(...a,...d)
 }
 if(!moveOK29(pack28(rows)))throw Error('A cena excede 40 etapas ou 256 notas.');
 return {rows,blocks}
}
function showBlock32(n){
 const box=$('blocks31');
 if(!box.children)return;
 for(const row of box.children)row.classList.toggle('running32',row.id==='sceneRow32_'+n);
 for(const btn of box.querySelectorAll('button'))btn.disabled=!!n;
 for(const b of $('scene31').querySelectorAll('button,input,select')){
  if(b.classList.contains('stop')||b.closest('#blocks31'))continue;
  b.disabled=!!n
 }
}
function showScene31(){
 sceneRev31++;
 $('blocks31').innerHTML=scene31.map((b,i)=>{
  const label=['Executar','IF','WHILE'][b.kind]+(b.kind?' '+metrics31[b.sensor]+' '+ops31[b.op]+' '+b.value+' · '+b.timeout+' ms':'')+' → '+b.yes.name+(b.no?' | Senão → '+b.no.name:'');
  return '<article id="sceneRow32_'+(i+1)+'"><b>'+(i+1)+'. '+esc29(label)+'</b> '+(b.kind?'<button onclick="condition31('+i+',false)">Editar condição</button><button onclick="condition31('+i+',true)">Aplicar condição</button>':'')+[[-1,'↑'],[1,'↓'],[0,'Excluir']].map(([d,t])=>'<button onclick="modify31('+i+','+d+')">'+t+'</button>').join('')+'</article>'
 }).join('');
 info31(scene31.length?compile31(scene31).rows.length+' de 40 etapas':'Adicione um bloco.')
}
function modify31(i,d){
 if(!d)scene31.splice(i,1);else if(scene31[i+d])[scene31[i],scene31[i+d]]=[scene31[i+d],scene31[i]];
 showScene31()
}
async function pick31(k){
 if(k.startsWith('f'))return clone31(factoryM31[+k.slice(1)]);
 if(k==='skip'||k==='stop')return {format:'kani31',name:k==='skip'?'Próximo bloco':'Parar cena',steps:[{axes:Array(8).fill(0),action:k==='skip'?-1:-2,ms:100,pause:0}]};
 return disk29('get',k)
}
async function appendScene31(){
 try{
  const rev=sceneRev31,k=+$('kind31').value,y=$('yes31').value,n=$('no31').value;
  const b={kind:k,sensor:+$('metric31').value,op:$('op31').selectedIndex,value:k?$('value31').valueAsNumber:0,timeout:k?$('timeout31').valueAsNumber:0};
  b.yes=await pick31(y);if(k===1)b.no=await pick31(n);
  if(rev!==sceneRev31)return;
  compile31([...scene31,b]);scene31.push(b);showScene31()
 }catch(e){info31(e.message)}
}
function resetScene31(){
 if(scene31.length&&!confirm('Limpar a cena do editor? As cenas salvas serão mantidas.'))return false;
 scene31=[];$('sceneName31').value='';showScene31();return true
}
async function runScene31(){
 try{const p=compile31(scene31);await play28(undefined,p.rows,p.blocks);info31($('notice28').textContent)}catch(e){info31(e.message)}
}
function packScene31(){compile31(scene31);return {format:'kaniScene31',name:$('sceneName31').value.trim(),blocks:scene31}}
async function saveScene31(){try{await put29('c',packScene31());info31('Cena salva no KANI.')}catch(e){info31(e.message)}}
async function loadScene31(el){
 try{
  if(!el&&!$('saved31').value)return;
  if(el&&(!el.files[0]||el.files[0].size>64000))throw Error('Escolha um JSON de até 64 KB.');
  const o=el?JSON.parse(await el.files[0].text()):await disk29('get',$('saved31').value);
  if(o.format!=='kaniScene31'||typeof o.name!=='string'||o.name.length>48)throw Error('Cena inválida.');
  compile31(o.blocks);scene31=o.blocks;$('sceneName31').value=o.name;showScene31()
 }catch(e){info31(e.message)}finally{if(el)el.value=''}
}
function download31(name,data,type){
 const a=document.createElement('a');a.href=URL.createObjectURL(new Blob([data],{type}));a.download=name;a.click();setTimeout(()=>URL.revokeObjectURL(a.href),1500)
}
function exportScene31(){try{const o=packScene31();download31((o.name||'Cena')+'.json',JSON.stringify(o),'application/json')}catch(e){info31(e.message)}}
let freezeLab31=false,lastLab31=0,labBoot31='',samples31=[],low31=[],high31=[];
const paintColor31=i=>'hsl('+(i*137%360)+',85%,70%)';
function freeze31Change(){freezeLab31=!freezeLab31;$('freeze31').textContent=freezeLab31?'Retomar':'Congelar';schedulePoll(0)}
function clearLab31(){samples31=[];low31=[];high31=[];paintLab31()}
function receive31(data){
 if(labBoot31!==data.diag.boot){lastLab31=0;labBoot31=data.diag.boot;clearLab31()}
 for(const row of data.lab31||[]){
  if(row[0]<=lastLab31)continue;
  lastLab31=row[0];samples31.push(row);
  row.slice(1).forEach((v,i)=>{if(Number.isFinite(v)){low31[i]=Math.min(low31[i]??v,v);high31[i]=Math.max(high31[i]??v,v)}})
 }
 if(samples31.length>6000)samples31.splice(0,samples31.length-6000);
 paintLab31()
}
function paintLab31(){
 const fmt=v=>Number.isFinite(v)?v.toFixed(3):'—',last=samples31[samples31.length-1],sel=[];
 $('labStatus31').textContent=samples31.length+' amostras · '+(last?(last[0]/1000).toFixed(2)+' s desde o início do KANI':'aguardando dados');
 metrics31.forEach((n,i)=>{
  $('now31_'+i).textContent=fmt(last?.[i+1]);$('min31_'+i).textContent=fmt(low31[i]);$('max31_'+i).textContent=fmt(high31[i]);
  if($('ch31_'+i).checked)sel.push(i)
 });
 const c=$('chart31').getContext('2d');c.clearRect(0,0,940,380);
 const a=samples31.slice(-260).filter(r=>last[0]-r[0]<=10000);
 const vals=sel.flatMap(i=>a.map(r=>r[i+1])).filter(Number.isFinite);
 c.font='20px sans-serif';c.fillStyle='#c5d6ee';
 if(!vals.length){c.fillText('Sem dados nos canais selecionados',80,180);return}
 const lo=Math.min(...vals),hi=Math.max(...vals),pad=Math.max(.01,(hi-lo)*.1),span=hi-lo+2*pad;
 for(let j=0;j<=4;j++){const y=22+j*80;c.fillText((hi+pad-j*span/4).toFixed(2),0,y+6);c.fillStyle='#344559';c.fillRect(105,y,825,1);c.fillStyle='#c5d6ee';c.fillText((j*2.5-10)+' s',100+j*197,373)}
 for(const i of sel){
  c.strokeStyle=paintColor31(i);c.lineWidth=3;c.beginPath();let prev=0;
  for(const r of a){const v=r[i+1];if(!Number.isFinite(v)){prev=0;continue}
   const x=930-(last[0]-r[0])*.0825,y=22+320*(hi+pad-v)/span;
   if(!prev||r[0]-prev>150)c.moveTo(x,y);else c.lineTo(x,y);prev=r[0]
  }c.stroke()
 }
}
$('channels31').innerHTML=metrics31.map((n,i)=>'<tr><td><label style="color:'+paintColor31(i)+'"><input type="checkbox" id="ch31_'+i+'" onchange="paintLab31()" '+(i===9||i===10?'checked':'')+'> '+n+'</label></td>'+['now','min','max'].map(k=>'<td id="'+k+'31_'+i+'">—</td>').join('')+'</tr>').join('');
function csv31(){
 if(!samples31.length)return;
 download31('KANI-Sensores.csv','\ufeff'+['tempo_ms',...metrics31].join(';')+'\r\n'+samples31.map(r=>r.map(v=>v===null?'':String(v).replace('.',',')).join(';')).join('\r\n'),'text/csv;charset=utf-8')
}

soundList29();list28();

let storageBusy30=false, bytes30=0;
const hint30=t=>$('notice30').textContent=t;
const human30=n=>(n/1048576).toLocaleString('pt-BR',{maximumFractionDigits:3})+' MiB';
function view30(data){
 bytes30=data.size;
 $('summary30').textContent='Flash '+human30(data.flash)+' · PSRAM '+(data.ram?human30(data.ram)+' ('+human30(data.freeRam)+' livres)':'não detectada ou desativada')+' · NVS '+(data.nvsOK?data.nvs+' entradas disponíveis':'indisponível');
 $('fs30').textContent=data.mounted?'LittleFS ativo · '+Math.round(data.used/1024)+' KiB usados · '+Math.floor((data.total-data.used)/1024)+' KiB livres':'LittleFS indisponível';
 $('fs30').style.color=data.mounted?'#77e6be':'#ffcb81';
 $('parts30').textContent=data.parts.map(([name,at,n])=>name.padEnd(12)+' 0x'+at.toString(16).padStart(8,'0')+'   '+(n/1024)+' KiB').join('\n');
 $('recovery30').hidden=!data.canInit;
 $('check30').hidden=!data.mounted;
 $('remount30').hidden=!!data.mounted;
 $('size30').textContent=human30(bytes30);
 hint30(data.message);
}
async function maintenance30(op){
 if(storageBusy30)return;
 storageBusy30=true;
 const post=(op,more={})=>fetch('/storage30',{method:'POST',cache:'no-store',body:new URLSearchParams({op,cid:clientId,...more})});
 const read=async r=>{if(!r.ok)throw Error(await r.text());return r};
 const box=$('storage30');
 box.setAttribute('aria-busy','true');
 for(const btn of box.querySelectorAll('button'))btn.disabled=true;
 try{
  hint30(op==='backup'?'Lendo partição. Mantenha a página aberta…':'Consultando o KANI…');
  if(op==='backup'){
   const r=await read(await post(op)),file=await r.blob();
   if(!bytes30||file.size!==bytes30)throw Error('Cópia incompleta. Não formate.');
   const a=document.createElement('a');a.href=URL.createObjectURL(file);a.download='KANI-spiffs-'+Date.now()+'.bin';a.click();
   setTimeout(()=>URL.revokeObjectURL(a.href),30000);
   hint30('Cópia recebida. Confira o download de '+file.size+' bytes antes de continuar.');return;
  }
  let extra={};
  if(op==='format'){
   const token=await (await read(await post('prepare'))).text();
   const answer=window.prompt('Apagar todos os dados da partição spiffs ('+human30(bytes30)+')? A NVS das calibrações será preservada. Digite FORMATAR para confirmar.');
   if(answer!=='FORMATAR'){hint30('Cancelado. Nenhum arquivo apagado.');return}
   extra={token,confirm:answer};hint30('Inicializando e testando a memória. Mantenha a alimentação ligada…');
  }
  const d=await (await read(await post(op,extra))).json();view30(d);
  if(d.mounted&&op!=='info')await refresh29();
 }catch(e){hint30((op==='format'?'Confira o diagnóstico antes de tentar novamente. ':'')+e.message)}
 finally{storageBusy30=false;box.setAttribute('aria-busy','false');for(const btn of box.querySelectorAll('button'))btn.disabled=false}
}

showTab(3);schedulePoll(0);
</script></html>
)KANIHTML";

// Nunca formatar na partida. O único alvo permitido é data/spiffs com rótulo spiffs.
bool fs29=false;
const esp_partition_t *part30=nullptr;
String msg30="Aguardando diagnóstico",token30,owner30;
uint32_t issued30=0;
void status30(String text){
 msg30=text;logPrintf("Armazenamento %s",text.c_str());
}
bool eligible30(){
 if(!part30||fs29||esp_littlefs_mounted("spiffs"))return false;
 if(part30->encrypted||!part30->size||part30->address>ESP.getFlashChipSize()||
    part30->size>ESP.getFlashChipSize()-part30->address)return false;
 // O formatador usa o rótulo. Rejeitar duplicação e sobreposição.
 auto it=esp_partition_find(ESP_PARTITION_TYPE_ANY,ESP_PARTITION_SUBTYPE_ANY,nullptr);
 int hits=0;
 while(it){
  auto p=esp_partition_get(it);
  if(!strcmp(p->label,"spiffs"))hits++;
  if((p->address!=part30->address||p->size!=part30->size||strcmp(p->label,"spiffs"))&&uint64_t(p->address)<uint64_t(part30->address)+part30->size&&
     uint64_t(part30->address)<uint64_t(p->address)+p->size){
   esp_partition_iterator_release(it);return false;
  }
  it=esp_partition_next(it);
 }
 return hits==1;
}
void mount29(){
 part30=esp_partition_find_first(ESP_PARTITION_TYPE_DATA,ESP_PARTITION_SUBTYPE_DATA_SPIFFS,"spiffs");
 logPrintf("Flash %lu bytes | PSRAM %lu bytes | livre %lu",(unsigned long)ESP.getFlashChipSize(),(unsigned long)ESP.getPsramSize(),(unsigned long)ESP.getFreePsram());
 if(!part30){status30("Partição data/spiffs ausente. Confira Partition Scheme.");return;}
 logPrintf("LittleFS spiffs @0x%08lX tamanho %lu",(unsigned long)part30->address,(unsigned long)part30->size);
 if(!fs29)fs29=LittleFS.begin(false,"/littlefs",6,"spiffs");
 if(fs29)status30("LittleFS montado. "+String(LittleFS.usedBytes())+" de "+String(LittleFS.totalBytes())+" bytes usados.");
 else status30("LittleFS não montado. Dados preservados. Veja Configuração → Armazenamento.");
}
bool test30(){
 if(!fs29){status30("Monte o LittleFS antes do teste.");return false;}
 String path="/teste30-"+String(esp_random());
 if(LittleFS.exists(path)){status30("Nome de teste em uso. Repita o teste.");return false;}
 String data="KANI30-"+String(esp_random())+"-"+String(millis());
 File out=LittleFS.open(path,"w");
 if(!out){status30("Não foi possível criar o arquivo de teste.");return false;}
 bool written=out.print(data)==data.length();out.close();
 File in=LittleFS.open(path,"r");
 bool read=in&&in.readString()==data;in.close();
 bool removed=LittleFS.remove(path);
 if(!removed){status30("Falha ao excluir "+path);return false;}
 if(!written||!read){status30(!written?"Gravação incompleta.":"Falha na releitura do arquivo.");return false;}
 status30("Teste OK. Arquivo gravado, lido, conferido e excluído.");return true;
}
void info30(){
 noteNvsStats();
 String s="{\"mounted\":"+String(int(fs29))+",\"canInit\":"+String(int(eligible30()))+",\"message\":";
 appendJSONText(s,msg30.c_str());
 s+=",\"flash\":"+String(ESP.getFlashChipSize())+",\"ram\":"+String(ESP.getPsramSize())+",\"freeRam\":"+String(ESP.getFreePsram());
 s+=",\"nvs\":"+String(nvsAvailable)+",\"nvsOK\":"+String(int(storageOK))+",\"used\":"+String(fs29?LittleFS.usedBytes():0)+",\"total\":"+String(fs29?LittleFS.totalBytes():0);
 s+=",\"size\":"+String(part30?part30->size:0)+",\"parts\":[";
 bool first=true;
 for(auto it=esp_partition_find(ESP_PARTITION_TYPE_ANY,ESP_PARTITION_SUBTYPE_ANY,nullptr);it;it=esp_partition_next(it)){
  auto p=esp_partition_get(it);
  if(!first)s+=',';first=false;s+="[";appendJSONText(s,p->label);
  s+=","+String(p->address)+","+String(p->size)+"]";
 }
 s+="]}";server.send(200,"application/json",s);
}
void storage30(){
 closeHTTPHeaders();
 const String op=server.arg("op"),id=server.arg("cid");
 auto fail=[](int code,const char* text){server.send(code,"text/plain; charset=utf-8",text);};
 if(op=="info"){info30();return;}
 if(controlBusy()||soundId>=0){fail(409,"Pare o KANI e aguarde o fim dos sons e movimentos.");return;}
 if(!acceptCommandClient("storage30"))return;
 if(op=="mount"){token30="";mount29();info30();return;}
 if(op=="test"){token30="";test30();info30();return;}
 if(!eligible30()){fail(409,"Inicialização bloqueada. Confira o diagnóstico.");return;}
 if(op=="backup"){
  static char chunk[4096];
  server.sendHeader("Content-Disposition","attachment; filename=kani-spiffs.bin");
  server.setContentLength(part30->size);server.send(200,"application/octet-stream","");
  for(size_t at=0;at<part30->size;at+=sizeof(chunk)){
   size_t n=min(size_t(part30->size-at),sizeof(chunk));
   if(!server.client().connected()||esp_partition_read(part30,at,chunk,n)!=ESP_OK){
    logLine("Backup incompleto");server.client().stop();return;
   }
   server.sendContent(chunk,n);delay(1);
  }
  return;
 }
 if(op=="prepare"){
  char t[25];snprintf(t,sizeof(t),"%08lx%08lx%08lx",(unsigned long)esp_random(),(unsigned long)esp_random(),(unsigned long)esp_random());
  issued30=millis();token30=t;owner30=id;server.send(200,"text/plain",token30);return;
 }
 if(op!="format"||!token30.length()||owner30!=id||server.arg("token")!=token30||
    server.arg("confirm")!="FORMATAR"||millis()-issued30>60000){
  fail(409,"Confirmação inválida ou expirada. Nenhum arquivo apagado.");return;
 }
 token30="";owner30="";
 mount29();
 if(fs29){status30("LittleFS recuperado sem formatar. Execute o teste.");info30();return;}
 if(!eligible30()){fail(409,"Partição incompatível. Operação cancelada.");return;}
 logLine("Formatacao confirmada somente na particao spiffs");
 esp_err_t err=esp_littlefs_format("spiffs");
 if(err!=ESP_OK){status30("Erro na formatação de spiffs. "+String(esp_err_to_name(err)));info30();return;}
 mount29();
 if(fs29)test30();else status30("Partição formatada, mas não montou. Confira o log antes de repetir.");
 info30();
}
bool validKey29(String key){
 if(key.length()!=17||(key[0]!='s'&&key[0]!='m'&&key[0]!='c'))return false;
 for(int i=1;i<17;i++)if(!isxdigit((unsigned char)key[i]))return false;
 return true;
}
// Interaction slots 0..16. Only bounded, one-shot pose sequences are accepted.
bool parse42(String data,int &face,int &motion,int &duration,int &count){
 const char *p=data.c_str();
 poseRate43=100;
 if(*p=='R'){p++;if(!number28(p,25,300,',',poseRate43))return false;}
 if(!number28(p,0,16,',',face)||!number28(p,0,99,',',motion)||
    !number28(p,500,12000,',',duration)||!number28(p,0,40,',',count))return false;
 if(motion!=0&&motion!=5&&motion!=12&&motion!=13&&motion!=14&&motion!=16&&motion!=18&&motion!=19&&motion!=23&&motion!=99)return false;
 if((motion==99)!=(count>0))return false;
 int total=0;
 for(int j=0;j<count;j++){
  int ms,pause,v;
  if(!number28(p,100,12000,',',ms)||!number28(p,0,12000,',',pause))return false;
  total+=ms+pause;if(total>48000||total*100>60000*poseRate43)return false;
  frames28[j].ms=ms;frames28[j].pause=pause;actions31[j]=0;
  for(int i=0;i<8;i++){
   if(!number28(p,-100,100,',',v))return false;
   frames28[j].axis[i]=v;
  }
 }
 return *p&&decode29(String(p),1);
}
String file42(int slot){return String("/touch42-")+String(slot);}
String get42(int slot){
 if(!fs29||!LittleFS.exists(file42(slot)))return "";
 File f=LittleFS.open(file42(slot),"r");
 if(!f||f.size()>5200)return "";
 String data=f.readString();f.close();return data;
}
bool settings42(String op){
 if(op!="read42"&&op!="save42"&&op!="reset42")return false;
 int slot;
 if(!integerArg("key",slot)||slot<0||slot>16){server.send(400,"text/plain","Evento inválido");return true;}
 if(op=="read42"){server.send(200,"text/plain",get42(slot));return true;}
 if(!acceptCommandClient("files29"))return true;
 if(joystickActive){server.send(409,"text/plain","Aguarde o fim do movimento.");return true;}
 String path=file42(slot);
 if(op=="reset42"){
  bool ok=!LittleFS.exists(path)||LittleFS.remove(path);
  server.send(ok?200:500,"text/plain",ok?"Padrão restaurado":"Falha ao restaurar");return true;
 }
 int face,motion,duration,count;
 String data=server.arg("body");
 stopSound();
 if(data.length()>5200||!parse42(data,face,motion,duration,count)){
  server.send(400,"text/plain","Confira poses, som e duração.");return true;
 }
 File f=LittleFS.open("/temp42","w");
 bool ok=f&&f.print(data)==data.length();f.close();
 if(ok){File r=LittleFS.open("/temp42","r");ok=r&&r.readString()==data;r.close();}
 if(ok)ok=LittleFS.rename("/temp42",path);
 if(!ok)LittleFS.remove("/temp42");
 server.send(ok?200:500,"text/plain",ok?"Interação salva":"Falha na gravação");return true;
}

void files29(){
 closeHTTPHeaders();
 auto fail=[](int code,const char* why){server.send(code,"text/plain; charset=utf-8",why);};
 if(!fs29){fail(503,"LittleFS indisponível. Acesse Configuração → Armazenamento.");return;}
 if(controlBusy()){fail(409,"Pare o KANI antes de acessar a memória.");return;}
 String op=server.arg("op"),key=server.arg("key");
 if(settings42(op))return;
 if(op=="list"){
  String s="{\"total\":"+String(LittleFS.totalBytes())+",\"used\":"+String(LittleFS.usedBytes())+",\"items\":[";
  File root=LittleFS.open("/");
  if(!root){fail(500,"Falha ao listar arquivos.");return;}
  int n=0;
  for(File f=root.openNextFile();f;f=root.openNextFile()){
   String id=f.name();if(id.startsWith("/"))id=id.substring(1);
   if(!validKey29(id)||f.isDirectory())continue;
   String name=f.readStringUntil('\n');
   if(n++)s+=',';
   s+="[\""+id+"\",";appendJSONText(s,name.c_str());s+="]";
   if(s.length()>24000){fail(507,"Catálogo grande demais.");return;}
  }
  s+="]}";server.send(200,"application/json",s);return;
 }
 if(!validKey29(key)){fail(400,"Identificador inválido.");return;}
 String path="/"+key;
 if(op=="get"){
  File f=LittleFS.open(path,"r");if(!f){fail(404,"Arquivo ausente.");return;}
  f.readStringUntil('\n');String body=f.readString();f.close();server.send(200,"application/json",body);return;
 }
 if(!acceptCommandClient("files29"))return;
 if(op=="delete"){
  if(!LittleFS.remove(path)){fail(404,"Falha ao excluir.");return;}
  fail(200,"Excluído.");return;
 }
 if(op!="put"){fail(400,"Operação inválida.");return;}
 String name=server.arg("name"),body=server.arg("body");
 name.trim();
 if(!name.length()||name.length()>128||name.indexOf('\n')>=0||name.indexOf('\r')>=0||body.length()>18000||!body.startsWith("{")||!body.endsWith("}")){fail(400,"Nome ou tamanho inválido (até 18 KB).");return;}
 if(!LittleFS.exists(path)){
  File root=LittleFS.open("/");int n=0;
  for(File f=root.openNextFile();f;f=root.openNextFile())n++;
  if(n>=100){fail(507,"Limite de 100 arquivos.");return;}
 }
 File tmp=LittleFS.open("/stage29","w");
 if(!tmp){fail(507,"Sem espaço para salvar.");return;}
 bool ok=tmp.print(name)==name.length()&&tmp.print('\n')==1&&tmp.print(body)==body.length();
 tmp.close();
 File verify=LittleFS.open("/stage29","r");
 ok=ok&&verify&&verify.readStringUntil('\n')==name&&verify.readString()==body;
 verify.close();
 if(!ok||!LittleFS.rename("/stage29",path)){
  LittleFS.remove("/stage29");fail(500,"Não foi possível confirmar a gravação.");return;
 }
 fail(200,"Salvo no KANI.");
}

// A nova imagem só é confirmada após o servidor e o AP iniciarem.
extern "C" bool verifyRollbackLater(void){return true;}
namespace OTA36 {
constexpr char root[]="https://api.github.com/repos/stevanmachado/Kani/contents/";
constexpr char ca[]=R"CERT(
-----BEGIN CERTIFICATE-----
MIIFijCCA3KgAwIBAgIQdY39i658BwD6qSWn4cetFDANBgkqhkiG9w0BAQwFADBf
MQswCQYDVQQGEwJHQjEYMBYGA1UEChMPU2VjdGlnbyBMaW1pdGVkMTYwNAYDVQQD
Ey1TZWN0aWdvIFB1YmxpYyBTZXJ2ZXIgQXV0aGVudGljYXRpb24gUm9vdCBSNDYw
HhcNMjEwMzIyMDAwMDAwWhcNNDYwMzIxMjM1OTU5WjBfMQswCQYDVQQGEwJHQjEY
MBYGA1UEChMPU2VjdGlnbyBMaW1pdGVkMTYwNAYDVQQDEy1TZWN0aWdvIFB1Ymxp
YyBTZXJ2ZXIgQXV0aGVudGljYXRpb24gUm9vdCBSNDYwggIiMA0GCSqGSIb3DQEB
AQUAA4ICDwAwggIKAoICAQCTvtU2UnXYASOgHEdCSe5jtrch/cSV1UgrJnwUUxDa
ef0rty2k1Cz66jLdScK5vQ9IPXtamFSvnl0xdE8H/FAh3aTPaE8bEmNtJZlMKpnz
SDBh+oF8HqcIStw+KxwfGExxqjWMrfhu6DtK2eWUAtaJhBOqbchPM8xQljeSM9xf
iOefVNlI8JhD1mb9nxc4Q8UBUQvX4yMPFF1bFOdLvt30yNoDN9HWOaEhUTCDsG3X
ME6WW5HwcCSrv0WBZEMNvSE6Lzzpng3LILVCJ8zab5vuZDCQOc2TZYEhMbUjUDM3
IuM47fgxMMxF/mL50V0yeUKH32rMVhlATc6qu/m1dkmU8Sf4kaWD5QazYw6A3OAS
VYCmO2a0OYctyPDQ0RTp5A1NDvZdV3LFOxxHVp3i1fuBYYzMTYCQNFu31xR13NgE
SJ/AwSiItOkcyqex8Va3e0lMWeUgFaiEAin6OJRpmkkGj80feRQXEgyDet4fsZfu
+Zd4KKTIRJLpfSYFplhym3kT2BFfrsU4YjRosoYwjviQYZ4ybPUHNs2iTG7sijbt
8uaZFURww3y8nDnAtOFr94MlI1fZEoDlSfB1D++N6xybVCi0ITz8fAr/73trdf+L
HaAZBav6+CuBQug4urv7qv094PPK306Xlynt8xhW6aWWrL3DkJiy4Pmi1KZHQ3xt
zwIDAQABo0IwQDAdBgNVHQ4EFgQUVnNYZJX5khqwEioEYnmhQBWIIUkwDgYDVR0P
AQH/BAQDAgGGMA8GA1UdEwEB/wQFMAMBAf8wDQYJKoZIhvcNAQEMBQADggIBAC9c
mTz8Bl6MlC5w6tIyMY208FHVvArzZJ8HXtXBc2hkeqK5Duj5XYUtqDdFqij0lgVQ
YKlJfp/imTYpE0RHap1VIDzYm/EDMrraQKFz6oOht0SmDpkBm+S8f74TlH7Kph52
gDY9hAaLMyZlbcp+nv4fjFg4exqDsQ+8FxG75gbMY/qB8oFM2gsQa6H61SilzwZA
Fv97fRheORKkU55+MkIQpiGRqRxOF3yEvJ+M0ejf5lG5Nkc/kLnHvALcWxxPDkjB
JYOcCj+esQMzEhonrPcibCTRAUH4WAP+JWgiH5paPHxsnnVI84HxZmduTILA7rpX
DhjvLpr3Etiga+kFpaHpaPi8TD8SHkXoUsCjvxInebnMMTzD9joiFgOgyY9mpFui
TdaBJQbpdqQACj7LzTWb4OE4y2BThihCQRxEV+ioratF4yUQvNs+ZUH7G6aXD+u5
dHn5HrwdVw1Hr8Mvn4dGp+smWg9WY7ViYG4A++MnESLn/pmPNPW56MORcr3Ywx65
LvKRRFHQV80MNNVIIb/bE/FmJUNS0nAiNs2fxBx1IK1jcmMGDw4nztJqDby1ORrp
0XZ60Vzk50lJLVU3aPAaOpg+VBeHVOmmJ1CJeyAvP/+/oYtKR5j/K3tJPsMpRmAY
QqszKbrAKbkTidOIijlBO8n9pu0f9GBj39ItVQGL
-----END CERTIFICATE-----
-----BEGIN CERTIFICATE-----
MIICOjCCAcGgAwIBAgIQQvLM2htpN0RfFf51KBC49DAKBggqhkjOPQQDAzBfMQsw
CQYDVQQGEwJHQjEYMBYGA1UEChMPU2VjdGlnbyBMaW1pdGVkMTYwNAYDVQQDEy1T
ZWN0aWdvIFB1YmxpYyBTZXJ2ZXIgQXV0aGVudGljYXRpb24gUm9vdCBFNDYwHhcN
MjEwMzIyMDAwMDAwWhcNNDYwMzIxMjM1OTU5WjBfMQswCQYDVQQGEwJHQjEYMBYG
A1UEChMPU2VjdGlnbyBMaW1pdGVkMTYwNAYDVQQDEy1TZWN0aWdvIFB1YmxpYyBT
ZXJ2ZXIgQXV0aGVudGljYXRpb24gUm9vdCBFNDYwdjAQBgcqhkjOPQIBBgUrgQQA
IgNiAAR2+pmpbiDt+dd34wc7qNs9Xzjoq1WmVk/WSOrsfy2qw7LFeeyZYX8QeccC
WvkEN/U0NSt3zn8gj1KjAIns1aeibVvjS5KToID1AZTc8GgHHs3u/iVStSBDHBv+
6xnOQ6OjQjBAMB0GA1UdDgQWBBTRItpMWfFLXyY4qp3W7usNw/upYTAOBgNVHQ8B
Af8EBAMCAYYwDwYDVR0TAQH/BAUwAwEB/zAKBggqhkjOPQQDAwNnADBkAjAn7qRa
qCG76UeXlImldCBteU/IvZNeWBj7LRoAasm4PdCkT0RHlAFWovgzJQxC36oCMB3q
4S6ILuH5px0CMk7yn2xVdOOurvulGu7t0vzCAxHrRVxgED1cf5kDW21USAGKcw==
-----END CERTIFICATE-----
-----BEGIN CERTIFICATE-----
MIIF3jCCA8agAwIBAgIQAf1tMPyjylGoG7xkDjUDLTANBgkqhkiG9w0BAQwFADCB
iDELMAkGA1UEBhMCVVMxEzARBgNVBAgTCk5ldyBKZXJzZXkxFDASBgNVBAcTC0pl
cnNleSBDaXR5MR4wHAYDVQQKExVUaGUgVVNFUlRSVVNUIE5ldHdvcmsxLjAsBgNV
BAMTJVVTRVJUcnVzdCBSU0EgQ2VydGlmaWNhdGlvbiBBdXRob3JpdHkwHhcNMTAw
MjAxMDAwMDAwWhcNMzgwMTE4MjM1OTU5WjCBiDELMAkGA1UEBhMCVVMxEzARBgNV
BAgTCk5ldyBKZXJzZXkxFDASBgNVBAcTC0plcnNleSBDaXR5MR4wHAYDVQQKExVU
aGUgVVNFUlRSVVNUIE5ldHdvcmsxLjAsBgNVBAMTJVVTRVJUcnVzdCBSU0EgQ2Vy
dGlmaWNhdGlvbiBBdXRob3JpdHkwggIiMA0GCSqGSIb3DQEBAQUAA4ICDwAwggIK
AoICAQCAEmUXNg7D2wiz0KxXDXbtzSfTTK1Qg2HiqiBNCS1kCdzOiZ/MPans9s/B
3PHTsdZ7NygRK0faOca8Ohm0X6a9fZ2jY0K2dvKpOyuR+OJv0OwWIJAJPuLodMkY
tJHUYmTbf6MG8YgYapAiPLz+E/CHFHv25B+O1ORRxhFnRghRy4YUVD+8M/5+bJz/
Fp0YvVGONaanZshyZ9shZrHUm3gDwFA66Mzw3LyeTP6vBZY1H1dat//O+T23LLb2
VN3I5xI6Ta5MirdcmrS3ID3KfyI0rn47aGYBROcBTkZTmzNg95S+UzeQc0PzMsNT
79uq/nROacdrjGCT3sTHDN/hMq7MkztReJVni+49Vv4M0GkPGw/zJSZrM233bkf6
c0Plfg6lZrEpfDKEY1WJxA3Bk1QwGROs0303p+tdOmw1XNtB1xLaqUkL39iAigmT
Yo61Zs8liM2EuLE/pDkP2QKe6xJMlXzzawWpXhaDzLhn4ugTncxbgtNMs+1b/97l
c6wjOy0AvzVVdAlJ2ElYGn+SNuZRkg7zJn0cTRe8yexDJtC/QV9AqURE9JnnV4ee
UB9XVKg+/XRjL7FQZQnmWEIuQxpMtPAlR1n6BB6T1CZGSlCBst6+eLf8ZxXhyVeE
Hg9j1uliutZfVS7qXMYoCAQlObgOK6nyTJccBz8NUvXt7y+CDwIDAQABo0IwQDAd
BgNVHQ4EFgQUU3m/WqorSs9UgOHYm8Cd8rIDZsswDgYDVR0PAQH/BAQDAgEGMA8G
A1UdEwEB/wQFMAMBAf8wDQYJKoZIhvcNAQEMBQADggIBAFzUfA3P9wF9QZllDHPF
Up/L+M+ZBn8b2kMVn54CVVeWFPFSPCeHlCjtHzoBN6J2/FNQwISbxmtOuowhT6KO
VWKR82kV2LyI48SqC/3vqOlLVSoGIG1VeCkZ7l8wXEskEVX/JJpuXior7gtNn3/3
ATiUFJVDBwn7YKnuHKsSjKCaXqeYalltiz8I+8jRRa8YFWSQEg9zKC7F4iRO/Fjs
8PRF/iKz6y+O0tlFYQXBl2+odnKPi4w2r78NBc5xjeambx9spnFixdjQg3IM8WcR
iQycE0xyNN+81XHfqnHd4blsjDwSXWXavVcStkNr/+XeTWYRUc+ZruwXtuhxkYze
Sf7dNXGiFSeUHM9h4ya7b6NnJSFd5t0dCy5oGzuCr+yDZ4XUmFF0sbmZgIn/f3gZ
XHlKYC6SQK5MNyosycdiyA5d9zZbyuAlJQG03RoHnHcAP9Dc1ew91Pq7P8yF1m9/
qS3fuQL39ZeatTXaw2ewh0qpKJ4jjv9cJ2vhsE/zB+4ALtRZh8tSQZXq9EfX7mRB
VXyNWQKV3WKdwrnuWih0hKWbt5DHDAff9Yk2dDLWKMGwsAvgnEzDHNb842m1R0aB
L6KCq9NjRHDEjf8tM7qtj3u1cIiuPhnPQCjY/MiQu12ZIvVS5ljFH4gxQ+6IHdfG
jjxDah2nGN59PRbxYvnKkKj9
-----END CERTIFICATE-----
-----BEGIN CERTIFICATE-----
MIICjzCCAhWgAwIBAgIQXIuZxVqUxdJxVt7NiYDMJjAKBggqhkjOPQQDAzCBiDEL
MAkGA1UEBhMCVVMxEzARBgNVBAgTCk5ldyBKZXJzZXkxFDASBgNVBAcTC0plcnNl
eSBDaXR5MR4wHAYDVQQKExVUaGUgVVNFUlRSVVNUIE5ldHdvcmsxLjAsBgNVBAMT
JVVTRVJUcnVzdCBFQ0MgQ2VydGlmaWNhdGlvbiBBdXRob3JpdHkwHhcNMTAwMjAx
MDAwMDAwWhcNMzgwMTE4MjM1OTU5WjCBiDELMAkGA1UEBhMCVVMxEzARBgNVBAgT
Ck5ldyBKZXJzZXkxFDASBgNVBAcTC0plcnNleSBDaXR5MR4wHAYDVQQKExVUaGUg
VVNFUlRSVVNUIE5ldHdvcmsxLjAsBgNVBAMTJVVTRVJUcnVzdCBFQ0MgQ2VydGlm
aWNhdGlvbiBBdXRob3JpdHkwdjAQBgcqhkjOPQIBBgUrgQQAIgNiAAQarFRaqflo
I+d61SRvU8Za2EurxtW20eZzca7dnNYMYf3boIkDuAUU7FfO7l0/4iGzzvfUinng
o4N+LZfQYcTxmdwlkWOrfzCjtHDix6EznPO/LlxTsV+zfTJ/ijTjeXmjQjBAMB0G
A1UdDgQWBBQ64QmG1M8ZwpZ2dEl23OA1xmNjmjAOBgNVHQ8BAf8EBAMCAQYwDwYD
VR0TAQH/BAUwAwEB/zAKBggqhkjOPQQDAwNoADBlAjA2Z6EWCNzklwBBHU6+4WMB
zzuqQhFkoJ2UOQIReVx7Hfpkue4WQrO/isIJxOzksU0CMQDpKmFHjFJKS04YcPbW
RNZu9YO6bVi9JNlWSOrvxKJGgYhqOkbRqZtNyWHa0V1Xahg=
-----END CERTIFICATE-----
-----BEGIN CERTIFICATE-----
MIIDjjCCAnagAwIBAgIQAzrx5qcRqaC7KGSxHQn65TANBgkqhkiG9w0BAQsFADBh
MQswCQYDVQQGEwJVUzEVMBMGA1UEChMMRGlnaUNlcnQgSW5jMRkwFwYDVQQLExB3
d3cuZGlnaWNlcnQuY29tMSAwHgYDVQQDExdEaWdpQ2VydCBHbG9iYWwgUm9vdCBH
MjAeFw0xMzA4MDExMjAwMDBaFw0zODAxMTUxMjAwMDBaMGExCzAJBgNVBAYTAlVT
MRUwEwYDVQQKEwxEaWdpQ2VydCBJbmMxGTAXBgNVBAsTEHd3dy5kaWdpY2VydC5j
b20xIDAeBgNVBAMTF0RpZ2lDZXJ0IEdsb2JhbCBSb290IEcyMIIBIjANBgkqhkiG
9w0BAQEFAAOCAQ8AMIIBCgKCAQEAuzfNNNx7a8myaJCtSnX/RrohCgiN9RlUyfuI
2/Ou8jqJkTx65qsGGmvPrC3oXgkkRLpimn7Wo6h+4FR1IAWsULecYxpsMNzaHxmx
1x7e/dfgy5SDN67sH0NO3Xss0r0upS/kqbitOtSZpLYl6ZtrAGCSYP9PIUkY92eQ
q2EGnI/yuum06ZIya7XzV+hdG82MHauVBJVJ8zUtluNJbd134/tJS7SsVQepj5Wz
tCO7TG1F8PapspUwtP1MVYwnSlcUfIKdzXOS0xZKBgyMUNGPHgm+F6HmIcr9g+UQ
vIOlCsRnKPZzFBQ9RnbDhxSJITRNrw9FDKZJobq7nMWxM4MphQIDAQABo0IwQDAP
BgNVHRMBAf8EBTADAQH/MA4GA1UdDwEB/wQEAwIBhjAdBgNVHQ4EFgQUTiJUIBiV
5uNu5g/6+rkS7QYXjzkwDQYJKoZIhvcNAQELBQADggEBAGBnKJRvDkhj6zHd6mcY
1Yl9PMWLSn/pvtsrF9+wX3N3KjITOYFnQoQj8kVnNeyIv/iPsGEMNKSuIEyExtv4
NeF22d+mQrvHRAiGfzZ0JFrabA0UWTW98kndth/Jsw1HKj2ZL7tcu7XUIOGZX1NG
Fdtom/DzMNU+MeKNhJ7jitralj41E6Vf8PlwUHBHQRFXGU7Aj64GxJUTFy8bJZ91
8rGOmaFvE7FBcf6IKshPECBV1/MUReXgRPTqh5Uykw7+U0b6LJ3/iyK5S9kJRaTe
pLiaWN0bfVKfjllDiIGknibVb63dDcY3fe0Dkhvld1927jyNxF1WW6LZZm6zNTfl
MrY=
-----END CERTIFICATE-----
-----BEGIN CERTIFICATE-----
MIIDrzCCApegAwIBAgIQCDvgVpBCRrGhdWrJWZHHSjANBgkqhkiG9w0BAQUFADBh
MQswCQYDVQQGEwJVUzEVMBMGA1UEChMMRGlnaUNlcnQgSW5jMRkwFwYDVQQLExB3
d3cuZGlnaWNlcnQuY29tMSAwHgYDVQQDExdEaWdpQ2VydCBHbG9iYWwgUm9vdCBD
QTAeFw0wNjExMTAwMDAwMDBaFw0zMTExMTAwMDAwMDBaMGExCzAJBgNVBAYTAlVT
MRUwEwYDVQQKEwxEaWdpQ2VydCBJbmMxGTAXBgNVBAsTEHd3dy5kaWdpY2VydC5j
b20xIDAeBgNVBAMTF0RpZ2lDZXJ0IEdsb2JhbCBSb290IENBMIIBIjANBgkqhkiG
9w0BAQEFAAOCAQ8AMIIBCgKCAQEA4jvhEXLeqKTTo1eqUKKPC3eQyaKl7hLOllsB
CSDMAZOnTjC3U/dDxGkAV53ijSLdhwZAAIEJzs4bg7/fzTtxRuLWZscFs3YnFo97
nh6Vfe63SKMI2tavegw5BmV/Sl0fvBf4q77uKNd0f3p4mVmFaG5cIzJLv07A6Fpt
43C/dxC//AH2hdmoRBBYMql1GNXRor5H4idq9Joz+EkIYIvUX7Q6hL+hqkpMfT7P
T19sdl6gSzeRntwi5m3OFBqOasv+zbMUZBfHWymeMr/y7vrTC0LUq7dBMtoM1O/4
gdW7jVg/tRvoSSiicNoxBN33shbyTApOB6jtSj1etX+jkMOvJwIDAQABo2MwYTAO
BgNVHQ8BAf8EBAMCAYYwDwYDVR0TAQH/BAUwAwEB/zAdBgNVHQ4EFgQUA95QNVbR
TLtm8KPiGxvDl7I90VUwHwYDVR0jBBgwFoAUA95QNVbRTLtm8KPiGxvDl7I90VUw
DQYJKoZIhvcNAQEFBQADggEBAMucN6pIExIK+t1EnE9SsPTfrgT1eXkIoyQY/Esr
hMAtudXH/vTBH1jLuG2cenTnmCmrEbXjcKChzUyImZOMkXDiqw8cvpOp/2PV5Adg
06O/nVsJ8dWO41P0jmP6P6fbtGbfYmbW0W5BjfIttep3Sp+dWOIrWcBAI+0tKIJF
PnlUkiaY4IBIqDfv8NZ5YBberOgOzW6sRBc4L0na4UU+Krk2U886UAb3LujEV0ls
YSEY1QSteDwsOoBrp+uvFRTp2InBuThs4pFsiv9kuXclVzDAGySj4dzp30d8tbQk
CAUw7C29C79Fv1C5qfPrmAESrciIxpg0X40KPMbp1ZWVbd4=
-----END CERTIFICATE-----
-----BEGIN CERTIFICATE-----
MIIFazCCA1OgAwIBAgIRAIIQz7DSQONZRGPgu2OCiwAwDQYJKoZIhvcNAQELBQAw
TzELMAkGA1UEBhMCVVMxKTAnBgNVBAoTIEludGVybmV0IFNlY3VyaXR5IFJlc2Vh
cmNoIEdyb3VwMRUwEwYDVQQDEwxJU1JHIFJvb3QgWDEwHhcNMTUwNjA0MTEwNDM4
WhcNMzUwNjA0MTEwNDM4WjBPMQswCQYDVQQGEwJVUzEpMCcGA1UEChMgSW50ZXJu
ZXQgU2VjdXJpdHkgUmVzZWFyY2ggR3JvdXAxFTATBgNVBAMTDElTUkcgUm9vdCBY
MTCCAiIwDQYJKoZIhvcNAQEBBQADggIPADCCAgoCggIBAK3oJHP0FDfzm54rVygc
h77ct984kIxuPOZXoHj3dcKi/vVqbvYATyjb3miGbESTtrFj/RQSa78f0uoxmyF+
0TM8ukj13Xnfs7j/EvEhmkvBioZxaUpmZmyPfjxwv60pIgbz5MDmgK7iS4+3mX6U
A5/TR5d8mUgjU+g4rk8Kb4Mu0UlXjIB0ttov0DiNewNwIRt18jA8+o+u3dpjq+sW
T8KOEUt+zwvo/7V3LvSye0rgTBIlDHCNAymg4VMk7BPZ7hm/ELNKjD+Jo2FR3qyH
B5T0Y3HsLuJvW5iB4YlcNHlsdu87kGJ55tukmi8mxdAQ4Q7e2RCOFvu396j3x+UC
B5iPNgiV5+I3lg02dZ77DnKxHZu8A/lJBdiB3QW0KtZB6awBdpUKD9jf1b0SHzUv
KBds0pjBqAlkd25HN7rOrFleaJ1/ctaJxQZBKT5ZPt0m9STJEadao0xAH0ahmbWn
OlFuhjuefXKnEgV4We0+UXgVCwOPjdAvBbI+e0ocS3MFEvzG6uBQE3xDk3SzynTn
jh8BCNAw1FtxNrQHusEwMFxIt4I7mKZ9YIqioymCzLq9gwQbooMDQaHWBfEbwrbw
qHyGO0aoSCqI3Haadr8faqU9GY/rOPNk3sgrDQoo//fb4hVC1CLQJ13hef4Y53CI
rU7m2Ys6xt0nUW7/vGT1M0NPAgMBAAGjQjBAMA4GA1UdDwEB/wQEAwIBBjAPBgNV
HRMBAf8EBTADAQH/MB0GA1UdDgQWBBR5tFnme7bl5AFzgAiIyBpY9umbbjANBgkq
hkiG9w0BAQsFAAOCAgEAVR9YqbyyqFDQDLHYGmkgJykIrGF1XIpu+ILlaS/V9lZL
ubhzEFnTIZd+50xx+7LSYK05qAvqFyFWhfFQDlnrzuBZ6brJFe+GnY+EgPbk6ZGQ
3BebYhtF8GaV0nxvwuo77x/Py9auJ/GpsMiu/X1+mvoiBOv/2X/qkSsisRcOj/KK
NFtY2PwByVS5uCbMiogziUwthDyC3+6WVwW6LLv3xLfHTjuCvjHIInNzktHCgKQ5
ORAzI4JMPJ+GslWYHb4phowim57iaztXOoJwTdwJx4nLCgdNbOhdjsnvzqvHu7Ur
TkXWStAmzOVyyghqpZXjFaH3pO3JLF+l+/+sKAIuvtd7u+Nxe5AW0wdeRlN8NwdC
jNPElpzVmbUq4JUagEiuTDkHzsxHpFKVK7q4+63SM1N95R1NbdWhscdCb+ZAJzVc
oyi3B43njTOQ5yOf+1CceWxG1bQVs5ZufpsMljq4Ui0/1lvh+wjChP4kqKOJ2qxq
4RgqsahDYVvTH9w7jXbyLeiNdd8XM2w9U/t7y0Ff/9yi0GE44Za4rF2LN9d11TPA
mRGunUHBcnWEvgJBQl9nJEiU0Zsnvgc/ubhPgXRR4Xq37Z0j4r7g1SgEEzwxA57d
emyPxgcYxn/eR44/KJ4EBs+lVDR3veyJm+kXQ99b21/+jh5Xos1AnX5iItreGCc=
-----END CERTIFICATE-----
)CERT";
struct Config {char ssid[33],key[64];bool beta,automatic;} conf={};
struct Release {int v,size;char hash[65];} found={},requested={};
std::atomic<int> phase{0},percent{0};
std::atomic<bool> cancel{false},power{false};
std::atomic<int> mv38{-1};
int low38=-1,high38=-1;
std::atomic<uint32_t> stamp40{0},waits40{0};
std::atomic<bool> waiting40{false},unsafe40{false};
uint32_t errorsAt40=0,expired40=0;
bool wasExpired40=false;
void sample38(){
 int mv=batteryEnabled&&batteryValid&&millis()-batteryAt<2000?int(batteryVoltage*1000+.5f):-1;
 stamp40=mv>=0?batteryAt:0;
 mv38=mv;
 if(mv>=0&&(batteryVoltage<7.4f||batteryVoltage>8.55f))unsafe40=true;
 bool expired=batteryAt&&millis()-batteryAt>=2000;
 if(expired&&!wasExpired40)expired40++;
 wasExpired40=expired;
 if(mv>=0){
  if(low38<0||mv<low38)low38=mv;
  if(mv>high38)high38=mv;
 }
}
// Only the worker waits. The main loop continues to sample ADC and serve HTTP.
bool await40(){
 uint32_t t=millis();
 for(;;){
  if(cancel||unsafe40){waiting40=false;return false;}
  uint32_t at=stamp40.load();
  if(at&&millis()-at<2000&&power&&mv38>=7400&&mv38<=8550){waiting40=false;return true;}
  if(millis()-t>=5000){waiting40=false;return false;}
  if(!waiting40.exchange(true))++waits40;
  delay(20);
 }
}
const char *reason40(){return cancel?"Cancelado":unsafe40?"Tensão 2S fora de 7,40 a 8,55 V":"Sem média 2S válida por 5 s";}
String error38(const char *step,esp_err_t err,int written,int total,uint32_t base){
 char info[166];
 snprintf(info,sizeof(info),"%s | %s (0x%X) | %d%% %d/%d bytes | 0x%08lX | %d mV",step,esp_err_to_name(err),unsigned(err),written*100/total,written,total,(unsigned long)(base+written),mv38.load());
 return String(info);
}
String message="Aguardando consulta";
String result;
bool pending=false,apOK=false;
uint32_t last=0,bootAt=0,noticeAt=0;
int notice=0;
bool autonomous=false,scheduled=false;
int tried=0;
bool allow37(){
 return autonomous&&conf.automatic&&!conf.beta;
}
bool idle(){
 if(controlBusy()||dirty||pending)return false;
 for(bool b:enabled)if(b)return false;
 return true;
}
bool goodPower(){return batteryEnabled&&batteryValid&&millis()-batteryAt<2000&&batteryVoltage>=7.4f&&batteryVoltage<=8.55f;}
int getFile(const String &file,uint8_t *out,int capacity){
 String url=String(root)+file+"?ref=ota";
 esp_http_client_config_t c={};
 c.url=url.c_str();c.cert_pem=ca;c.timeout_ms=12000;c.disable_auto_redirect=true;
 c.buffer_size=4096;c.user_agent="KANI-S3-OTA";
 auto h=esp_http_client_init(&c);if(!h)return -1;
 esp_http_client_set_header(h,"Accept","application/vnd.github.raw+json");
 esp_http_client_set_header(h,"Accept-Encoding","identity");
 int n=0;uint32_t start=millis();
 if(esp_http_client_open(h,0)!=ESP_OK)n=-1;
 else{
  int64_t len=esp_http_client_fetch_headers(h);
  int code=esp_http_client_get_status_code(h);
  if(code!=200)n=code>0?-code:-1;
  else if(len>capacity)n=-2;
  else{
   while(n<capacity&&!cancel&&millis()-start<120000){
    int part=esp_http_client_read(h,(char*)out+n,min(4096,capacity-n));
    if(part<0){n=-2;break;}
    if(!part)break;
    n+=part;
    if(capacity>512)percent=n*100/capacity;
   }
   if(n<=0||cancel||!esp_http_client_is_complete_data_received(h))n=-2;
  }
 }
 esp_http_client_close(h);esp_http_client_cleanup(h);return n;
}
bool parse(const char *buf,Release &r){
 char extra;
 return sscanf(buf,"KANI-S3-1 %6d %8d %64[0-9a-f] %c",&r.v,&r.size,r.hash,&extra)==3&&
   strlen(r.hash)==64&&r.v>0&&r.size>=500000&&r.size<=0x280000;
}
String failure(int n){
 if(n==-404)return "Publicação ausente no GitHub. Confira o canal e a branch ota.";
 if(n==-403||n==-429)return "Limite do GitHub. Aguarde uma hora.";
 return n<-2?String("HTTP ")+String(-n):"Falha de rede, TLS ou arquivo incompleto";
}
String run(bool install){
 found={};
 WiFi.mode(WIFI_AP_STA);WiFi.setAutoReconnect(false);
 WiFi.begin(conf.ssid,conf.key);
 for(int i=0;i<100&&WiFi.status()!=WL_CONNECTED&&!cancel;i++)delay(200);
 if(cancel||WiFi.status()!=WL_CONNECTED)return "Sem conexão externa. Confira Wi-Fi 2,4 GHz.";
 configTime(0,0,"pool.ntp.org","time.google.com");
 for(int i=0;i<60&&time(nullptr)<1750000000&&!cancel;i++)delay(200);
 if(time(nullptr)<1750000000)return "Sem hora para validar HTTPS";
 phase=2;
 char buf[257]={};
 int n=getFile(conf.beta?"beta.txt":"stable.txt",(uint8_t*)buf,256);
 if(n<0)return failure(n);
 Release r={};if(!parse(buf,r))return "Manifesto inválido ou incompatível";
 if(r.v<=KANI_VERSION)return "Firmware atualizado";
 auto slot=esp_ota_get_next_update_partition(nullptr);
 if(!slot||slot->size<r.size||slot==esp_ota_get_running_partition())return "Sem espaço no segundo slot OTA";
 found=r;
 bool automaticInstall=scheduled&&allow37()&&r.v>tried;
 if(!automaticInstall&&(!install||r.v!=requested.v||strcmp(r.hash,requested.hash)))return String("Disponível v")+r.v+" · aguardando confirmação";
 if(!await40())return reason40();
 phase=3;
 std::unique_ptr<uint8_t,decltype(&free)> data((uint8_t*)ps_malloc(r.size+1),free);
 if(!data)return "Ative PSRAM OPI";
 n=getFile(String(r.hash)+".bin",data.get(),r.size+1);
 if(n<0)return failure(n);
 if(n!=r.size||data.get()[0]!=0xe9)return "Imagem incorreta";
 unsigned char digest[32];char hex[65];
 if(mbedtls_sha256(data.get(),n,digest,0))return "Erro SHA-256";
 for(int i=0;i<32;i++)sprintf(hex+2*i,"%02x",digest[i]);
 if(strcmp(hex,r.hash))return "SHA-256 diferente. Atualização cancelada.";
 if(!await40())return reason40();
 if(automaticInstall){
  // Evita instalar repetidamente a mesma versão após um rollback.
  if(prefs.putInt("try37",r.v)!=4)return "Falha ao registrar tentativa OTA";
  tried=r.v;
 }
 // A imagem já foi validada em PSRAM. Escrever a partir de RAM interna.
 std::unique_ptr<uint8_t,decltype(&free)> block((uint8_t*)heap_caps_malloc(4096,MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT),free);
 if(!block)return "Sem RAM interna para o bloco OTA";
 percent=0;phase=4;
 esp_ota_handle_t handle;
 esp_err_t rc=esp_ota_begin(slot,OTA_WITH_SEQUENTIAL_WRITES,&handle);
 if(rc!=ESP_OK)return error38("Inicio",rc,0,n,slot->address);
 for(int i=0;i<n;i+=4096){
  int len=min(n-i,4096);
  memcpy(block.get(),data.get()+i,len);
  if(!await40()){
   String why=error38(reason40(),ESP_ERR_INVALID_STATE,i,n,slot->address);
   esp_ota_abort(handle);return why;
  }
  rc=esp_ota_write(handle,block.get(),len);
  if(rc!=ESP_OK){
   esp_ota_abort(handle);return error38("Escrita flash",rc,i,n,slot->address);
  }
  percent=(i+len)*100/n;delay(1);
 }
 if(!await40()){esp_ota_abort(handle);return error38(reason40(),ESP_ERR_INVALID_STATE,n,n,slot->address);}
 rc=esp_ota_end(handle);
 if(rc!=ESP_OK)return error38("Validacao",rc,n,n,slot->address);
 if(!await40())return error38(reason40(),ESP_ERR_INVALID_STATE,n,n,slot->address);
 rc=esp_ota_set_boot_partition(slot);
 if(rc!=ESP_OK)return error38("Selecao boot",rc,n,n,slot->address);
 return "OK";
}
void worker(void *arg){
 result=run(arg!=nullptr);
 WiFi.disconnect(false,false);WiFi.mode(WIFI_AP);
 phase=5;vTaskDelete(nullptr);
}
void beginJob(bool install,bool scheduledJob){
 scheduled=scheduledJob;notice=0;
 errorsAt40=adcFaults40;expired40=0;wasExpired40=false;unsafe40=waiting40=false;waits40=0;
 low38=high38=-1;sample38();last=millis();power=goodPower();cancel=false;percent=0;requested=found;phase=1;
 if(xTaskCreate(worker,"KaniOTA",14336,install?(void*)1:nullptr,1,nullptr)!=pdPASS){phase=0;message="Sem memória para OTA";}
}
String status(){
 if(waiting40)return "Pausa OTA · aguardando leitura 2S";
 int p=phase.load();
 if(p==1)return "Conectando ao Wi-Fi externo…";
 if(p==2)return "Verificando GitHub…";
 if(p==3||p==4)return String(p==3?"Baixando ":"Gravando ")+String(percent.load())+"%";
 if(p)return "Finalizando…";
 return String(conf.ssid[0]?"Wi-Fi salvo · ":"Configure a rede · ")+(conf.beta?"Beta":"Estável")+(conf.automatic?" · consulta automática":"")+(allow37()?" · instalação automática":"")+" · "+message;
}
void handle(){
 auto reply=[](int code,String s){closeHTTPHeaders();server.send(code,"text/plain; charset=utf-8",s);};
 if(server.header("X-Kani")!="ota"){reply(403,"Requisição inválida");return;}
 String action=server.arg("action");
 if(action=="status"){reply(200,status());return;}
 if(phase!=0){reply(409,status());return;}
 if(!idle()){reply(409,"Apoie o KANI e use parar sinal. Aguarde o salvamento.");return;}
 if(action=="forget"){
  if(prefs.isKey("wifi36")&&!prefs.remove("wifi36")){reply(500,"Falha NVS");return;}
  conf={};found={};autonomous=false;prefs.remove("auto37");message="Rede removida";reply(200,message);return;
 }
 if(action=="save"){
  Config c=conf;String ss=server.arg("ssid"),pw=server.arg("pw");
  if(ss.length()||pw.length()){
   if(!ss.length()||ss.length()>32||pw.length()<8||pw.length()>63){reply(400,"Informe rede e senha de 8 a 63 bytes");return;}
   ss.toCharArray(c.ssid,33);memset(c.key,0,64);pw.toCharArray(c.key,64);
  }
  if(!c.ssid[0]){reply(400,"Preencha a rede e a senha");return;}
  c.beta=server.arg("beta")=="1";c.automatic=server.arg("auto")=="1";
  bool opt=server.arg("install37")=="1";
  if(opt&&(c.beta||!c.automatic)){reply(400,"Instalação automática exige canal estável e consulta automática.");return;}
  if(!storageOK||(autonomous&&!opt&&prefs.putBool("auto37",false)!=1)||prefs.putBytes("wifi36",&c,sizeof c)!=sizeof c){reply(500,"Falha NVS");return;}
  conf=c;found={};last=millis();
  if(opt&&!autonomous&&prefs.putBool("auto37",true)!=1){reply(500,"Rede salva. Não foi possível ativar OTA automática.");return;}
  autonomous=opt;message="Configuração salva";reply(200,status());return;
 }
 if(!conf.ssid[0]){reply(400,"Salve a rede primeiro");return;}
 bool install=action=="install";
 if(install&&(!goodPower()||found.v<=KANI_VERSION||server.arg("version").toInt()!=found.v)){
  reply(409,"Verifique a versão e a bateria 2S (mínimo 7,4 V com leitura ativa).");return;
 }
 if(!install&&action!="check"){reply(400,"Ação inválida");return;}
 reply(202,"Conectando… Se o Wi-Fi cair, reconecte ao KANI.");beginJob(install,false);
}
void tick(){
 uint32_t now=millis();
 static uint32_t held=0,rebootAt=0;
 static bool used=false;
 if(Serial.available()>0&&Serial.read()=='?')Serial.printf("KANI-ROBOT senha local: %s\n",Face32::key37);
 if(digitalRead(0)==LOW&&!pending&&!phase){
  if(!held)held=now;
  if(!used&&now-held>=1200){notice=11;noticeAt=now;used=true;}
 }else{held=0;used=false;}
 if(pending&&now-bootAt>6000){
  if(!apOK||!storageOK||!psramFound())esp_ota_mark_app_invalid_rollback_and_reboot();
  else if(esp_ota_mark_app_valid_cancel_rollback()==ESP_OK){
   pending=false;logLine("OTA confirmada. Sinais desligados.");
   message="Instalação confirmada";notice=7;noticeAt=now;
   clearWiFiChimes();success28();
  }
 }
 if(phase)sample38();
 power=goodPower();
 if(phase==5){
  message=result;logPrintf("OTA %s",message.c_str());
  logPrintf("OTA pausas=%u ADC invalidos=%u ultimo ADC invalido=%d mV medias vencidas=%u",unsigned(waits40.load()),unsigned(adcFaults40-errorsAt40),adcFaults40==errorsAt40?-1:badAdc40,unsigned(expired40));
  logPrintf("OTA bateria min=%d max=%d mV | -1 sem leitura",low38,high38);
  if(result=="OK"){phase=6;rebootAt=now;}
  else{
   notice=result=="Firmware atualizado"?8:result.startsWith("Disponível")?9:result=="Verifique a bateria"?13:10;
   noticeAt=now;phase=0;
  }
 }
 if(phase==6&&now-rebootAt>=1600)ESP.restart();
 // Sem movimento automático nem retirada de apoio para atualizar.
 if(!phase&&conf.automatic&&conf.ssid[0]&&idle()&&soundId<0&&notice!=11&&
    now-bootAt>20000UL&&(!last||now-last>=21600000UL)&&
    (!controlId[0]||now-lastContact>15000UL)){
  beginJob(false,true);
 }
 if(notice&&now-noticeAt>uint32_t(notice==11?10000:4800))notice=0;
 int p=phase.load();
 Face32::card37=pending?6:p>=5?5:p?p:notice;
 Face32::progress37=p>=5?100:constrain(percent.load(),0,100);
}
void init(){
 esp_ota_img_states_t s;
 pending=esp_ota_get_state_partition(esp_ota_get_running_partition(),&s)==ESP_OK&&s==ESP_OTA_IMG_PENDING_VERIFY;
 if(storageOK&&prefs.getBytesLength("wifi36")==sizeof conf)prefs.getBytes("wifi36",&conf,sizeof conf);
 conf.ssid[32]=0;conf.key[63]=0;
 pinMode(0,INPUT_PULLUP);
 if(storageOK){autonomous=prefs.getBool("auto37",false);tried=prefs.getInt("try37",0);}
 WiFi.persistent(false);
 const char *headers[]={"X-Kani"};server.collectHeaders(headers,1);
 server.addMiddleware([](WebServer &srv,Middleware::Callback next){
  if(srv.client().localIP()!=WiFi.softAPIP()||srv.hostHeader()!="192.168.4.1"){srv.send(403,"text/plain","Use 192.168.4.1 no KANI-ROBOT");return true;}
  if((pending||phase)&&srv.method()!=HTTP_GET&&srv.uri()!="/ota36"){
   if(srv.uri()=="/cmd"&&srv.arg("op")=="stop")cancel=true;
   srv.send(409,"text/plain","OTA em andamento. Sinais parados.");return true;
  }
  return next();
 });
 server.on("/ota36",HTTP_POST,handle);
}
}

// Local keys use independent active-high momentary modules, no new libraries.
constexpr uint8_t keys40[]={41,42,47};
uint32_t menuAt40=0;
bool setupReg41(uint8_t reg,uint8_t value){
 uint8_t actual=0;
 if(!writeI2C(0x39,reg,value)){
  snprintf(diag41,sizeof(diag41),"Falha de escrita em 0x%02X",reg);return false;
 }
 if(reg==0x80&&value==1)delay(10);
 // GCONF4 contains a self-clearing FIFO reset and a dynamic mode bit.
 if(reg==0xab)return true;
 if(!readI2C(0x39,reg,&actual,1)){
  snprintf(diag41,sizeof(diag41),"Falha de leitura em 0x%02X",reg);return false;
 }
 if(actual==value)return true;
 snprintf(diag41,sizeof(diag41),"Registro 0x%02X esperado 0x%02X recebido 0x%02X",reg,value,actual);
 return false;
}
bool probe41(){
 uint8_t again=0;
 if(!readI2C(0x39,0x92,&id41,1)||!readI2C(0x39,0x92,&again,1)){
  strcpy(diag41,"Falha I2C ao ler ID");return false;
 }
 if(again!=id41){strcpy(diag41,"ID instavel");return false;}
 if(id41!=0xab&&id41!=0x9c&&id41!=0xa8&&id41!=0x9e){
  strcpy(diag41,"ID sem suporte");return false;
 }
 const uint8_t regs[][2]={{0x80,1},{0x81,0xf6},{0x8e,0x87},{0x8f,0x88},{0xa0,uint8_t(threshold42)},
 {0xa1,uint8_t(threshold42/2)},{0xa2,0x40},{0xa3,0x72},{0xa6,0xc9},{0xaa,0},{0xab,4},{0x80,0x47}};
 for(auto &p:regs)if(!setupReg41(p[0],p[1])){writeI2C(0x39,0x80,0);return false;}
 strcpy(diag41,id41==0x9e?"Experimental - registros OK":"Registros OK");return true;
}
void init40(){
 for(auto pin:keys40)pinMode(pin,INPUT_PULLDOWN);
 if(storageOK)threshold42=constrain(prefs.getInt("apTh42",15),3,100);
 if(storageOK)flip41=prefs.getInt("flip41",0)&7;
 apds40=probe41();
 logPrintf("APDS-9960 0x39 ID %02X %s | eixos %d | toque 41/42/47",id41,diag41,flip41);
}
void sample41(uint32_t now){
 static uint32_t previous=0;
 if(now-previous<150)return;
 previous=now;
 uint8_t status=0,data[8];
 if(!readI2C(0x39,0x93,&status,1))return;
 if((status&1)&&readI2C(0x39,0x94,data,8)){
  for(int i=0;i<4;i++)color41[i]=data[i*2]|(uint16_t(data[i*2+1])<<8);
  atColor41=now;
 }
 if((status&2)&&readI2C(0x39,0x9c,data,1)){
  prox41=data[0];peak42=max(peak42,int(prox41));atProx41=now;
 }
 readI2C(0x39,0xab,&mode42,1);readI2C(0x39,0xaf,&flags42,1);
}
void look40(int m,uint32_t now){
 Face32::active=now;faceFor42=4000;Face32::preview=m;Face32::previewAt=now;
}
void pick40(int delta,uint32_t now){
 menu40=(menu40+10+delta)%10;menuAt40=now;Face32::active=now;
}
void gesture40(uint32_t now,bool busy){
 static uint32_t poll=0,last=0,cool=0;
 static int xs[128],ys[128],count=0,errors=0;
 static uint32_t started=0;
 static bool overflow=false;
 bool &paused=paused41;
 if(!apds40||now-poll<10)return;
 poll=now;
 if(paused!=busy){
  count=0;overflow=false;
  if(!writeI2C(0x39,0x80,busy?1:0x47)){apds40=false;strcpy(diag41,"Falha ao alternar modo");logLine(diag41);return;}
  paused=busy;
  if(!busy){writeI2C(0x39,0xab,4);cool=now;}
 }
 if(busy)return;
 sample41(now);
 uint8_t n=0,buf[32];
 bool ok=readI2C(0x39,0xae,&n,1)&&n<=32;
 for(int left=n;ok&&left>0;left-=8){
  int batch=min(8,left);
  if(!readI2C(0x39,0xfc,buf,4*batch)){ok=false;break;}
  for(int i=0;i<batch;i++){
   uint8_t *p=buf+4*i;memcpy(dir41,p,4);atDir41=nearHand42=now;
   if(packets42<2000000000)packets42++;
   int u=p[0],d=p[1],l=p[2],r=p[3];
   if(l+r<12||u+d<12||max(max(l,r),max(u,d))>=255)continue;
   if(!count)started=now;
   last=now;
   if(count>=128||now-started>850){overflow=true;continue;}
   xs[count]=(l-r)*100/(l+r);ys[count]=(u-d)*100/(u+d);count++;
  }
 }
 if(!ok){
  count=0;overflow=false;
  if(++errors>=3){apds40=false;strcpy(diag41,"Falha na leitura FIFO");logLine("APDS sem resposta. Gestos suspensos.");}
  return;
 }
 errors=0;
 if(!count||now-last<65)return;
 int k=count;count=0;span43=last-started;
 if(overflow||k<4||now-cool<250){overflow=false;rejected43++;return;}
 // Compare averaged ends and require a consistent trend across the trajectory.
 int w=max(2,k/3),dx=0,dy=0,tx=0,ty=0;
 for(int i=0;i<k;i++){
  int weight=k-1-2*i;
  tx+=weight*xs[i];ty+=weight*ys[i];
  if(i<w){dx+=xs[i]-xs[k-1-i];dy+=ys[i]-ys[k-1-i];}
 }
 dx/=w;dy/=w;dx43=dx;dy43=dy;
 int major=max(abs(dx),abs(dy)),minor=min(abs(dx),abs(dy));
 int trend=abs(dx)>abs(dy)?tx:ty;
 int axis=abs(dx)>abs(dy)?dx:dy;
 if(major<22||major*4<minor*5||trend*axis<=0||abs(trend)<k*k*2){rejected43++;return;}
 cool=now;
 if(flip41&4){int t=dx;dx=dy;dy=t;}
 if(flip41&1)dx=-dx;
 if(flip41&2)dy=-dy;
 int m=abs(dx)>abs(dy)?(dx>0?5:4):(dy>0?10:3);
 gesture41=m;atGesture41=now;events41++;
 logPrintf("Gesto APDS dx=%d dy=%d amostras=%d",dx,dy,k);
 if(menu40>=0){if(m==4||m==5)pick40(m==4?-1:1,now);}
 else interaction42(m==4?13:m==5?14:m==3?15:16,now);
}
void select40(uint32_t now){
 int i=menu40;menu40=-1;Face32::preview=0;
 if(i==9)return;
 if(i==7){success28();return;}
 if(i==8){stopSound();Face32::active=now-61000;return;}
 if(i==0){look40(6,now);playSound(1);return;}
 if(controlBusy()||!level39()||low39||
   (batteryEnabled&&(!pack39(now)||batteryVoltage*100<=cut39))){
  logLine("Menu: confira postura, MPU e bateria");look40(9,now);return;
 }
 // A new explicit menu action is required to energize outputs.
 if(!prepareAutoServos()){stopAll();return;}
 const int modes[]={0,12,13,18,19,14,5};
 startMotion(modes[i]);localUntil40=now+6500;
 logPrintf("Menu local %s",titles40[i]);
}

void interaction42(int event,uint32_t now){
 if(event<0||event>16||controlBusy()||joystickActive||low39||OTA36::pending||OTA36::phase)return;
 const int faces[]={6,2,0,4,0,15,5,0,14,4,5,16,2,4,5,3,10};
 const int moves[]={0,0,5,0,18,0,0,19,0,-1,-2,0,-3,0,0,0,0};
 const int sounds[]={1,8,-1,-1,-1,3,-1,-1,12,-1,-1,5,0,-1,-1,-1,-1};
 int face=faces[event],motion=moves[event],duration=face==14?5000:4000,count=0;
 String data=get42(event);
 bool mapped=data.length()>0;
 if(mapped){
  stopSound();
  if(!parse42(data,face,motion,duration,count)){logLine("Interacao invalida");return;}
 }else if(Face32::preview==14&&now-Face32::previewAt<faceFor42&&event<13){
  face=(event>=3&&event<=5)||event==9?5:4;motion=0;
 }
 logPrintf("Interacao %d | olhos %d movimento %d personalizada %d",event,face,motion,mapped);
 if(motion){
  if(!level39()||!servosSettled()||(batteryEnabled&&(!pack39(now)||batteryVoltage*100<=cut39))){
   logLine("Interacao bloqueada por postura ou bateria");return;
  }
  for(int i=0;i<8;i++)if(!enabled[i]){logLine("Interacao bloqueada por sinal desligado");return;}
  haltMotion();
  Face32::preview=0;
  if(motion==99){
   custom42=true;size28=count;repeats28=1;rate28=poseRate43;blockCount31=round28=index28=pc31=0;
   playing28=true;next28(now);
  }else if(motion<0){
   demo42=motion==-1?-1:motion==-2?1:3;beginNative31(GAIT_STAND);
  }else beginNative31(motion);
  localUntil40=now+(motion==99?15000:9000);
 }
 if(face){look40(face,now);faceFor42=duration;}
 if(mapped){stopSound();cue29(0);}
 else if(sounds[event]>=0)playSound(sounds[event]);
 localAudio42=now+duration;
}
void local40(uint32_t now){
 static int raw=0,stable=0,key=0,seq=0;
 static uint32_t edge=0,down=0,release=0,seen=0;
 static bool armed=false;
 int bits=0;
 for(int i=0;i<3;i++)if(digitalRead(keys40[i]))bits|=1<<i;
 if(raw!=bits){raw=bits;edge=now;}
 int prev=stable;
 if(now-edge>=45)stable=raw;
 touchBits40=stable;
 if(seen!=stopEpoch42){seen=stopEpoch42;seq=key=0;armed=false;menu40=-1;}
 if(OTA36::phase||OTA36::pending||low39){
  menu40=-1;armed=false;seq=key=0;return;
 }
 if(localAudio42&&int32_t(now-localAudio42)>=0){
  if(soundId==9||soundId==12)stopSound();
  localAudio42=0;
 }
 if(localUntil40){
  if(custom42&&playing28){
   // Watch step progress, allowing slow servos and programmed pauses.
   static int step=-1,tick=-1;
   if(step!=index28||tick!=tick28){
    step=index28;tick=tick28;
    localUntil40=now+5000U+uint32_t(frames28[index28].pause)*100/rate28;
   }
  }
  if(custom42&&!playing28){
   custom42=false;localUntil40=0;
   logLine("Interacao concluida: pose final mantida");
  }else if(int32_t(now-localUntil40)>=0||!navIMU()||gaitTiltLatched||
           max(fabsf(roll),fabsf(pitch))>=(custom42?28.f:15.f)){
   logPrintf("Comando local interrompido: %s etapa %d roll %.1f pitch %.1f",
    int32_t(now-localUntil40)>=0?"tempo":!navIMU()?"MPU":"inclinacao",index28+1,roll,pitch);
   haltMotion();seq=key=0;armed=false;return;
  }else if(!playing28&&!motionMode){
   localUntil40=0;logLine("Fim de comando local");
  }
 }
 bool busy=controlBusy()||joystickActive;
 int pressed=stable&~prev;
 if(busy||!Face32::cfg||now-menuAt40>=15000)menu40=-1;
 if(busy){
  seq=key=0;
  if(pressed&1){
   navFinish("Toque na cabeça");pauseAuto("Toque");pauseTraining("Toque");
   calibrating=false;joystickSeq++;haltMotion();
   if(explore>=0)stopAll();
   armed=false;logLine("Parado por toque");
  }
  gesture40(now,true);return;
 }
 if(!armed){if(!stable&&!raw&&now>1600)armed=true;return;}
 if(!stable&&!raw&&!key&&!seq){gesture40(now,false);if(controlBusy())return;}
 if((stable&1)&&(stable&6)){armed=false;seq=key=0;return;}
 if(stable==6&&key!=6){key=6;down=now;seq=0;}
 else if(!key&&pressed){key=stable;down=now;}
 if(key&&stable==key&&now-down>=((key==1||key==6)?3000U:2000U)){
  int k=key;key=seq=0;armed=false;
  if(k==1){
   if(Face32::cfg){menu40=menu40<0?0:-1;menuAt40=now;Face32::active=now;playSound(0);localAudio42=now+600;}
  }else if(menu40<0&&k==6){
   bool asleep=now-Face32::active>=60000;
   stopSound();Face32::preview=0;Face32::hello=0;happy28=0;
   Face32::active=asleep?now:now-61000;
   if(asleep)look40(2,now);
  }else if(menu40<0)interaction42(k==2?9:10,now);
  return;
 }
 if(key&&!stable){
  int k=key;key=0;
  if(menu40>=0){
   seq=0;
   if(k==1)select40(now);
   else if(k==2||k==4)pick40(k==2?-1:1,now);
   return;
  }
  if(k==6){seq=0;interaction42(11,now);return;}
  seq=10*seq+k;release=now;
  if(seq>=100){
   int event=seq==111?2:seq==222?5:seq==444?8:seq==242?12:-1;
   seq=0;if(event>=0)interaction42(event,now);
  }
  return;
 }
 if(seq&&!raw&&!key&&now-release>=400){
  int event=seq==1?0:seq==11?1:seq==2?3:seq==22?4:seq==4?6:seq==44?7:-1;
  seq=0;if(event>=0)interaction42(event,now);
 }
}

void setup() {
  Serial.begin(115200);
  beginDiagnosticLog();
  initBuzzer();
  logPrintf("Buzzer GPIO12: %s\n",buzzerOK?"timer OK":"falha");
  bool directions17Applied=false,posture18Applied=false,posture19Applied=false;
  cfg.magic=MAGIC;
  for(int i=0;i<8;i++) cfg.servo[i]={HARD_MIN,1500,HARD_MAX};
  storageOK=prefs.begin("kani-cal",false);OTA36::init();
  if(storageOK)Face32::showVersion38=prefs.getInt("top38",1)!=0;
  if(storageOK)Face32::hud=constrain(prefs.getInt("hud34",3),0,3);
  if(storageOK)Face32::cfg=constrain(prefs.getInt("face32",1),0,4);
  if(storageOK&&prefs.getBytesLength("map27")==sizeof(navStore)){
   prefs.getBytes("map27",&navStore,sizeof(navStore));
   if(navStore.magic!=0x274D4150)navStore={};
   for(auto &p:navStore.slot)if(!isfinite(p.cm)||p.cm<0||p.cm>30||!isfinite(p.left)||!isfinite(p.right))p={};
  }noteNvsStats();
  if(!storageOK){nvs_handle_t h=0;nvsLastError=nvs_open("kani-cal",NVS_READWRITE,&h);if(nvsLastError==ESP_OK)nvs_close(h);logPrintf("NVS abertura falhou erro=%s (0x%X)",esp_err_to_name(nvsLastError),unsigned(nvsLastError));}
  logPrintf("NVS aberta=%d livres=%lu usadas=%lu total=%lu; nenhuma calibracao apagada",storageOK,(unsigned long)nvsFree,(unsigned long)nvsUsed,(unsigned long)nvsTotal);
  if(storageOK&&prefs.getBytesLength("learned23")==sizeof(learned))prefs.getBytes("learned23",&learned,sizeof(learned));
  if(storageOK)learnedPostureKey=prefs.getUInt("learn-post23",0);
  if(learned.magic&&(learned.magic!=GAIT_MAGIC||!validShape(learned.shape)||!isfinite(learned.score)||learned.score<0))learned={};
  if(storageOK){headingEnabled=prefs.getInt("heading-on",1)!=0;headingSign=prefs.getInt("heading-sign",1)== -1?-1:1;}
  if(storageOK){
   squatDepth=constrain(prefs.getInt("squat-depth",50),10,80);walkTrim=constrain(prefs.getInt("walk-trim",-5),-30,30);
   biasZ=prefs.getFloat("imu-z-bias",0);yawCalibrated=prefs.getInt("imu-z-ok",0)!=0;
  }
  if(!isfinite(biasZ)||fabs(biasZ)>=20){biasZ=0;yawCalibrated=false;}
  for(int i=0;i<TRIALS;i++)scores[i]=-1;
  if(storageOK){int v=prefs.getInt("cut39",680);if(v>=640&&v<=760)cut39=v;batteryEnabled=prefs.getInt("bat-on",0)!=0;batteryFactor=prefs.getFloat("bat-factor",1.0f);}
  if(!isfinite(batteryFactor)||batteryFactor<0.8f||batteryFactor>1.2f)batteryFactor=1;
  initBattery();
  useLearned=storageOK&&learned.magic&&prefs.getInt("use-ai",0)!=0;
  if(storageOK)soundEnabled=prefs.getInt("sound",1)!=0;
  if(storageOK)amplitude=constrain(prefs.getInt("amplitude",25),5,100);
  if(storageOK) {int savedSpeed=prefs.getInt("speed",5);if(savedSpeed>=1&&savedSpeed<=100) speedStep=savedSpeed;}
  if(storageOK && prefs.getBytesLength("config")==sizeof(cfg)) {
    Settings saved;
    if(prefs.getBytes("config",&saved,sizeof(saved))==sizeof(saved) && (saved.magic==MAGIC || saved.magic==OLD_MAGIC)) {
      bool valid=true;
      for(int i=0;i<8;i++) if(!validCalibration(saved.servo[i])) valid=false;
      if(valid) {
        if(saved.magic==OLD_MAGIC) {
          for(int i=0;i<8;i++) {saved.servo[i].low=HARD_MIN;saved.servo[i].high=HARD_MAX;}
          saved.magic=MAGIC;markDirty();
        }
        cfg=saved;
      }
    }
  }
  if(storageOK && prefs.getBytesLength("fullconfig")==sizeof(FullSettings)) {
    FullSettings data;
    if(prefs.getBytes("fullconfig",&data,sizeof(data))==sizeof(data) && (data.version==0x4B413201||data.version==0x4B413217||data.version==0x4B413218||data.version==0x4B413219)) {
      bool valid=data.calibration.magic==MAGIC && data.speed>=1 && data.speed<=100 && data.selected>=0 && data.selected<=255 && data.inverted>=0 && data.inverted<=255 && data.focus>=0 && data.focus<8;
      for(int i=0;i<8;i++) if(!validCalibration(data.calibration.servo[i])) valid=false;
      if(valid) {directions17Applied=data.version!=0x4B413201;posture18Applied=data.version==0x4B413218||data.version==0x4B413219;posture19Applied=data.version==0x4B413219;cfg=data.calibration;speedStep=data.speed;selectedMask=data.selected;invertedMask=data.inverted;focusServo=data.focus;dirty=false;}
    }
  }
  loadExtra();
  if(storageOK&&prefs.getBytesLength("motion24")==sizeof(MotionOptions)) {
   MotionOptions saved={};
   if(prefs.getBytes("motion24",&saved,sizeof(saved))==sizeof(saved)&&validMotionOptions(saved))motionOptions=saved;
  }
  if(storageOK) {
   if(prefs.getBytesLength("posture23")==sizeof(posture))prefs.getBytes("posture23",&posture,sizeof(posture));
   if(prefs.getBytesLength("posture-old23")==sizeof(postureBackup))prefs.getBytes("posture-old23",&postureBackup,sizeof(postureBackup));
   if(prefs.getBytesLength("auto-cand23")==sizeof(autoCandidate))prefs.getBytes("auto-cand23",&autoCandidate,sizeof(autoCandidate));
   if(prefs.getBytesLength("auto-job23")==sizeof(autoCheckpoint))prefs.getBytes("auto-job23",&autoCheckpoint,sizeof(autoCheckpoint));
   if(prefs.getBytesLength("train-job23")==sizeof(trainCheckpoint))prefs.getBytes("train-job23",&trainCheckpoint,sizeof(trainCheckpoint));
   if(prefs.getBytesLength("gait-cand23")==sizeof(gaitCandidate))prefs.getBytes("gait-cand23",&gaitCandidate,sizeof(gaitCandidate));
   usePosture=prefs.getInt("posture-on",0)!=0;
  }
  motionOptions.pattern=1; // Importa escalas v24, mas nunca reativa a marcha antiga.
  if(!validPosture(posture)){posture={};usePosture=false;}
  if(!validPosture(postureBackup))postureBackup={};
  if(!validPosture(autoCandidate))autoCandidate={};
  bool autoJobOK=autoCheckpoint.magic==JOB_MAGIC&&validPosture(autoCheckpoint.best)&&validPosture(autoCheckpoint.safe)&&
    autoCheckpoint.round>=0&&autoCheckpoint.round<=3&&autoCheckpoint.index>=0&&autoCheckpoint.index<(autoCheckpoint.round==0?19:13)&&
    autoCheckpoint.leg>=0&&autoCheckpoint.leg<4&&autoCheckpoint.completed>=0&&autoCheckpoint.completed<2000&&
    autoCheckpoint.goal>=5&&autoCheckpoint.goal<=100&&autoCheckpoint.repeat>=0&&autoCheckpoint.repeat<=1&&
    autoCheckpoint.repairMode>=0&&autoCheckpoint.repairMode<=1&&autoCheckpoint.blocked>=0&&autoCheckpoint.blocked<=1&&
    isfinite(autoCheckpoint.bestScore)&&isfinite(autoCheckpoint.validationSum);
  for(int l=0;l<4;l++)if(autoCheckpoint.caps[l]<5||autoCheckpoint.caps[l]>100||autoCheckpoint.valid[l]<0||autoCheckpoint.valid[l]>1||autoCheckpoint.repairs[l]<0||autoCheckpoint.repairs[l]>3||!isfinite(autoCheckpoint.legScores[l]))autoJobOK=false;
  if(!autoJobOK)autoCheckpoint={};
  autoBlocked=autoJobOK&&autoCheckpoint.blocked!=0;autoPaused=autoJobOK&&!autoBlocked;
  if(autoJobOK){autoBest=autoCheckpoint.best;autoSafe=autoCheckpoint.safe;autoGoal=autoCheckpoint.goal;autoCompleted=autoCheckpoint.completed;autoCheckpointSaved=autoCompleted;}
  bool trainJobOK=trainCheckpoint.magic==TRAIN_MAGIC&&validShape(trainCheckpoint.base)&&validShape(trainCheckpoint.best)&&trainCheckpoint.nextTrial>=0&&trainCheckpoint.nextTrial<TRIALS&&
    trainCheckpoint.speed>=1&&trainCheckpoint.speed<=100&&trainCheckpoint.pause>=80&&trainCheckpoint.pause<=500&&trainCheckpoint.step>=4&&trainCheckpoint.step<=24&&
    trainCheckpoint.hasBest>=0&&trainCheckpoint.hasBest<=1&&isfinite(trainCheckpoint.bestScore)&&trainCheckpoint.bestScore>=0;
  for(int i=0;i<TRIALS;i++)if(!isfinite(trainCheckpoint.scores[i])||trainCheckpoint.scores[i]<-3||trainCheckpoint.feedback[i]<0||trainCheckpoint.feedback[i]>3)trainJobOK=false;
  if(!trainJobOK)trainCheckpoint={};
  trainingPaused=trainJobOK;
  if(autoBlocked)autoMessage="Ajuste anterior bloqueado por falta de apoio. Confira o Log e inicie novo ajuste apos corrigir.";
  if(autoPaused)autoMessage="Ajuste anterior pausado. Reposicione e use Retomar; nao reinicia sozinho.";
  if(trainingPaused)trainingMessage="Treino anterior preservado. Retome com a mesma velocidade e configuracoes.";
  bodySupport=storageOK?constrain(prefs.getInt("body-support",60),10,100):60;
  if(!directions17Applied) {
    // Migracao unica: S2, S3, S5, S8. Mantem zero e limites fisicos salvos.
    invertedMask^=0x96;
    learned={};useLearned=false;bestReady=false;
    // Descarta aprendizado anterior antes de gravar a configuracao ja migrada.
    if(storageOK)nvPutBytes("learned23",&learned,sizeof(learned));
    markDirty();
    if(!saveSettings())logLine("Correcoes de sentido aplicadas; salvamento pendente.");
  }
  if(!posture18Applied||!posture19Applied) {
    learned={};useLearned=false;bestReady=false;markDirty();
    if(storageOK)nvPutBytes("learned23",&learned,sizeof(learned));
    if(!saveSettings())logLine("Nova postura de marcha aplicada; salvamento pendente.");
  }
  for(int i=0;i<8;i++) {
    pos[i]=target[i]=cfg.servo[i].zero;
    if(!OTA36::pending&&!OTA36::allow37()&&!enableServo(i)) logPrintf("Falha PWM S%d\n",i+1);
    delay(80);
  }
  WiFi.onEvent(wifiStationJoined,ARDUINO_EVENT_WIFI_AP_STACONNECTED);
  WiFi.onEvent(wifiStationLeft,ARDUINO_EVENT_WIFI_AP_STADISCONNECTED);
  WiFi.mode(WIFI_AP); WiFi.setSleep(false);
  WiFi.softAPConfig(IPAddress(192,168,4,1),IPAddress(192,168,4,1),IPAddress(255,255,255,0));
  String key36=storageOK?prefs.getString("ap36",""):"";
  if(key36.length()!=16){
    char k[17];snprintf(k,sizeof k,"%08lx%08lx",(unsigned long)esp_random(),(unsigned long)esp_random());
    key36=k;if(storageOK)prefs.putString("ap36",key36);
  }
  key36.toCharArray(Face32::key37,sizeof Face32::key37);
  Serial.printf("KANI-ROBOT senha local: %s\n",key36.c_str());
  logLine("Senha do AP: envie ? no Serial ou segure BOOT por 2 s apos iniciar.");
  bool ap=WiFi.softAP(SSID,key36.c_str(),1,false,2);
  OTA36::apOK=ap;
  if(!ap) { stopAll(); logLine("Falha ao criar Wi-Fi. Sinais desligados."); }
  mount29();server.on("/storage30",HTTP_POST,storage30);server.on("/files29",HTTP_POST,files29);
  server.on("/",HTTP_GET,[](){closeHTTPHeaders();server.send_P(200,"text/html; charset=utf-8",PAGE);});
  server.on("/state",HTTP_GET,state);
  server.on("/health",HTTP_GET,health);
  server.on("/cmd",HTTP_POST,command);
  server.onNotFound([](){logPrintf("HTTP 404 rota=%s",server.uri().c_str());closeHTTPHeaders();server.send(404,"text/plain","Nao encontrado");});
  server.begin();OTA36::bootAt=millis();
  initSensors();init40();lastContact=millis();dumpConfiguration("inicializacao");
  logPrintf("Wi-Fi: %s | http://192.168.4.1 | AP: %s\n",SSID,ap?"OK":"FALHA");
}
void updateDiagnosticLog(uint32_t now) {
 static uint32_t checkAt=0,healthAt=0;static int oldBits=-1,oldMotion=-1;
 static const char* oldTrainingMessage=nullptr;static const char* oldSensorMessage=nullptr;
 if((uint32_t)(now-checkAt)<2000)return;checkAt=now;
 int bits=(imuFresh?1:0)|(rangeFresh?2:0)|(batteryValid?4:0)|(gaitTiltLatched?8:0);
 if(bits!=oldBits) {
  logPrintf("Sensores: MPU %s | distancia %s | bateria %s | bloqueio inclinacao %s",imuFresh?"OK":"sem leitura",rangeFresh?"OK":"sem leitura",batteryValid?"OK":"desativada/sem leitura",gaitTiltLatched?"SIM":"nao");oldBits=bits;
 }
 if(motionMode!=oldMotion){logPrintf("Estado: %s",MOTIONS[constrain(motionMode,0,MOTION_LAST)]);oldMotion=motionMode;}
 if(sensorMessage!=oldSensorMessage){logPrintf("MPU: %s",sensorMessage);oldSensorMessage=sensorMessage;}
 if(trainingMessage!=oldTrainingMessage){logPrintf("Aprendizado: %s",trainingMessage);oldTrainingMessage=trainingMessage;}
 if((uint32_t)(now-healthAt)>=15000) {
  noteNvsStats();
  logPrintf("Diag: HTTP estados=%lu comandos=%lu max=%lu ms idadeControle=%lu ms NVS livres=%lu erro=%s MPU falhas=%lu gap=%lu ms",(unsigned long)httpStates,(unsigned long)httpCommands,(unsigned long)httpMaxMs,(unsigned long)(now-lastContact),(unsigned long)nvsFree,esp_err_to_name(nvsLastError),(unsigned long)imuReadFailures,(unsigned long)imuMaxGap);
  healthAt=now;char battery[20];if(batteryValid)snprintf(battery,sizeof(battery),"%.2f V",batteryVoltage);else snprintf(battery,sizeof(battery),"sem leitura");
  logPrintf("Saude: ligado %lu s | heap %lu | minimo %lu | clientes %d | bateria %s | roll %.1f pitch %.1f",(unsigned long)(now/1000),(unsigned long)ESP.getFreeHeap(),(unsigned long)ESP.getMinFreeHeap(),int(WiFi.softAPgetStationNum()),battery,roll,pitch);
 }
}
void loop() {
  OTA36::tick();
  uint32_t loopAt=millis();guardIdleHTTP();uint32_t httpAt=millis();server.handleClient();
  uint32_t now=millis();httpMaxMs=max(httpMaxMs,now-httpAt);
  if(now-httpAt>500)logPrintf("HTTP lento: %lu ms rota=%s",(unsigned long)(now-httpAt),server.uri().c_str());
  drainWiFiDiagnostics();
  static uint32_t diagAt=0;
  static int previousClients=-1;
  if((uint32_t)(now-diagAt)>=1000) {
    diagAt=now;int clients=WiFi.softAPgetStationNum();
    if(clients>max(0,previousClients))Face32::hello=now;
    if(clients!=previousClients){logPrintf("Wi-Fi: %d cliente(s), ligado ha %lu s\n",clients,(unsigned long)(now/1000));previousClients=clients;}
  }
  if(!training && !autoRunning && !autoRecovering && dirty && storageOK && (uint32_t)(now-changedAt)>=800 && (uint32_t)(now-saveAttempt)>=(nvsLastError==ESP_OK?1000UL:30000UL)) {saveAttempt=now;saveSettings();}
  if(explore>=0 && (uint32_t)(now-lastContact)>5000) {
    disableServo(explore);explore=-1;
  }
  if(manual28&&servosSettled())manual28=false;
  if(!custom42&&(playing28||manual28)&&(!controlId[0]||now-ping28>2200)){haltMotion();logLine("Editor parado por perda de contato");}
  checkControlLease(now);
  updateJoystick(now);
  updateBattery(now);
  updateSensors(now);
  energy39(now);
  local40(now);
  scout39(now);
  navTick(now);
  updateTraining(now);
  updateAutoPosture(now);
  updateAutoRecovery(now);
  updateCandidateTest(now);
  if((uint32_t)(now-lastTick)>=20) {
    lastTick=now;
    if(playing28)run28(now);bool editorTick=playing28&&stage31==POSE31;
    bool coordinated=!editorTick&&coordinatedMotion();
    if(coordinated)advanceCoordinatedMotion();
    for(int i=0;i<8;i++) if(enabled[i]&&!coordinated&&!editorTick) {
      if(cycling[i] && pos[i]==target[i]) {
        target[i]=(target[i]==cfg.servo[i].low)?cfg.servo[i].high:cfg.servo[i].low;
      }
      if(pos[i]!=target[i]) {
        int d=target[i]-pos[i];
        int step=servoMotionStep(i);
        pos[i]+=constrain(d,-step,step); pulse(i,pos[i]);
      }
    }
  }
  updateMotion(now);
  updateSound(now);
  Face32::autoAudio35(now);
  updateWiFiChime();
  updateRGB(now);
  updateDiagnosticLog(now);
  Face32::tick(millis());
  loopMaxMs=max(loopMaxMs,millis()-loopAt);
  delay(1);
}
