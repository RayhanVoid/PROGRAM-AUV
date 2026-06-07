#include <Servo.h>
#include <PID_v1.h>
#include <Wire.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>
#include <Arduino.h>


// UI
String lastCommandGUI = "CMD_STOP";
String currentCommandGUI = "CMD_STOP";
unsigned long lastSendTime = 0;
String cmdgui;

enum GerakanState {
  IDLE,
  MAJU_STATE,
  KANAN_STATE,
  KIRI_STATE,
  SWAY_KANAN_STATE,
  SWAY_KIRI_STATE,
  NYELAMDIAM_STATE,
  MAJUR_STATE,
  NONE_STATE,
  MAJUL_STATE
};

int STATE_AUTO = 0;

// ---------------- PRESSURE ----------------
// khusus untuk regresi
const float M_REG = 0.9910f;
const float C_REG = -1.0946f;


volatile bool reqZeroPressure = false;
const int   analogPinn   = PA4;
const int   ZERO_BTN_PIN = 0;
const int   RST = PA3;

const float ADC_VREF  = 3.2f;      // Vref ADC
const int   ADC_MAX   = 4095;      // 12-bit ADC
int depth_cm_final = 0;
float depth_cm_raw = 0.0f;

const float V_DIVIDER = 1.0f;      // 1.0 jika pin langsung ke sensor
float v_sensor = 0.0f;

// Fisika fluida
const float RHO_WATER = 997.0f;    // kg/m^3 (air tawar)
const float GRAVITY   = 9.80665f;  // m/s^2

// Model sensor linier:
float V_PER_BAR = 0.25f;           // 0.5–4.5 V = 0–16 bar ≈ 0.25 V/bar

// =====================================================
//  FILTER KALMAN (UNTUK ADC)
// =====================================================
float Q  = 0.01f;   // process noise
float Rk = 50.0f;   // measurement noise
float P  = 1.0f;
float Kf = 0.0f;
float Z  = 0.0f;    // state (ADC counts)

const int WINDOW = 23;  // jumlah sampel untuk moving average
float maBuf[WINDOW];
int   maIdx = 0;
int   maCount = 0;

bool  isZeroSet = false;
float V_ZERO    = 0.0f;     // tegangan baseline @ 0 m (Volt)

float X_adc    = 0.0f;  // ADC terfilter (Kalman + MA)
float depth_m  = 0.0f;
int   depth_cm = 0;

const unsigned long DEBOUNCE_MS = 50;
bool lastBtnStable   = HIGH;
bool lastBtnReading  = HIGH;
unsigned long lastDebounceTime = 0;

// Moving Average sederhana
float movingAverage(float v) {
  maBuf[maIdx] = v;
  maIdx = (maIdx + 1) % WINDOW;
  if (maCount < WINDOW) maCount++;
  float s = 0;
  for (int i = 0; i < maCount; i++) {
    s += maBuf[i];
  }
  return s / maCount;
}

// Baca ADC dengan averaging dan buang bacaan pertama (settling)
int readADC_Avg(uint8_t pin, uint8_t n = 16) {
  (void)analogRead(pin); // dummy read (settling)
  int32_t sum = 0;
  for (uint8_t i = 0; i < n; i++) {
    sum += analogRead(pin);
  }
  return (int)(sum / n);
}
// === Thruster ===
Servo thrusterR;
Servo thrusterL;
Servo thrusterRXD;
Servo thrusterLXD;
Servo thrusterDR;
Servo thrusterDL;
Servo thrusterBR;
Servo thrusterBL;

// === PIN Thruster ===
const int escPinR = PB6;     // Thruster X BELAKANG KANAN
const int escPinL = PB9;     // Thruster X BELAKANG KIRI
const int escPinRXD = PB7;     // Thruster X DEPAN KANAN
const int escPinLXD = PB8;     // Thruster X DEPAN KIRI
const int escPinDR = PB1;     // Thruster Z DEPAN KANAN
const int escPinDL = PB0;     // Thruster Z DEPAN KIRI
const int escPinBR = PA6;     // Thruster Z BELAKANG KANAN
const int escPinBL = PA7;     // Thruster Z BELAKANG KIRI

// === PIN SPEED ===
const int UPSPEED = 0;         // Naik speed
const int DOWNSPEED = 0;         // Turun speed
const int AUTO = PA5;         // Tombol ARM (aktifkan thruster)


// =================== BATEARAI MONITORING ===================
//const int adcPin = 0;
//int iB = 0;
//float Vadc = 0;
//const float R1B = 24000.0;    // ohm (resistor atas)
//const float R2B = 10000.0;    // ohm (resistor bawah)
//const float VREF = 5.0;      // Volt (default AVcc)
//const int NUM_SAMPLES = 10;// Jumlah sampel untuk averaging
//const float KOREKSI = 0.980331899;  // koreksi 2% lebih tinggi
//int tes = 900;               // contoh variabel tambahan
//float adcVal = 0.0;          // untuk menyimpan rata-rata nilai ADC
//float Vbat = 0.0;            // untuk menyimpan hasil tegangan baterai
//long SUM = 0;                // untuk akumulasi nilai ADC

// Ultrasonic
//unsigned char buffer_RTT[4] = {0};
//uint8_t CS;
//#define COM 0x55

float Distance = 0.0;
float LastDistance = 0.0;
float OutputDistance = 0.0;
float FilteredDistance = 0.0;
int Distance_mm = 0;

// === Variabel Kalman ultrasonic ===
//float PU = 1.0;
//float QU = 0.1;   // Process noise (semakin kecil = lebih halus)
//float RU = 3.0;    // Measurement noise (semakin besar = lebih stabil)
//float KU = 0.0;
//float XU = 0.0;    // Estimasi jarak

// === PIN Sensor ETC ===
const int hallPinR = PB12;
const int hallPinL = PB13;
const int hallPinRXD = PB15;
const int hallPinLXD = PB14;

// === Lokalisasi ===
float yf = 0;
float mf = 0.05;
float xf = 0;
float cf = 0;

float yb = 0;
float mb = 0.05;
float xb = 0;
float cb = 0;

float yr = 0;
float mr = 0.05;
float xr = 0;
float cr = 0;

float yl = 0;
float ml = 0.05;
float xl = 0;
float cl = 0;

int fwd = 0;
int backw = 0;
int sright = 0;
int sleft = 0;

int prevforward = 0;
int prevback = 0;
int prevsright = 0;
int prevsleft = 0;

float XL = 0;
float YL = 0;

int maju1 = 0;
int maju2 = 0;
int mundur1 = 0;
int mundur2 = 0;
int kanan1 = 0;
int kanan2 = 0;
int kiri1 = 0;
int kiri2 = 0;

int nilF = 0;
int nilB = 0;
int nilR = 0;
int nilL = 0;

bool MajuL = false;
bool MOVFAST = false;
bool MOVSLOW = false;
bool MOVSLOW1 = false;
bool MundurL = false;
bool KananL = false;
bool KiriL = false;
bool MajuSR = false;
bool MajuSL = false;
volatile bool reqZeroAll = false;


//counter//
bool mode_autonomous = false;
bool autoStarted = false;
unsigned long tAutoStart = 0;
byte task = 0;
bool autoMode = false;
GerakanState currentState = IDLE;
unsigned long stateStartTime = 0;
int elapsed = 0;

// === Variabel Pulse Sensor ===
volatile unsigned int pulseCountR = 0;
volatile unsigned int pulseCountL = 0;
volatile unsigned int pulseCountRXD = 0;
volatile unsigned int pulseCountLXD = 0;
volatile unsigned int pulseCountR_PPS = 0;
volatile unsigned int pulseCountL_PPS = 0;
volatile unsigned int pulseCountRXD_PPS = 0;
volatile unsigned int pulseCountLXD_PPS = 0;
volatile unsigned int pulseCountBR = 0;
volatile unsigned int pulseCountBL = 0;
volatile unsigned long lastPressTime = 0;
unsigned long t = 0;

//timer distance
float speed_mps;   // hasil kalibrasi kolam
float speed_mps_actual;
float jarak;
int t2 = 6101;
int t4 = 12301;
int t6 = 18701;
int t8 = 24401;
int t10 = 30401;


unsigned long lastCalcTime = 0;
const unsigned long interval = 1000;  // 1 detik
int currentCommand = 0;
char cmd = '\0'; // deklarasi global atau di awal loop

//=====TRIM THRUSTER===
int TRIMDR  = +0;
int TRIMDL  = 0;
int TRIMBR  = 0;
int TRIMBL  = 0;
int TRIMRXD = 0;
int TRIMLXD = 0;
int TRIMR   = 0;
int TRIML   = 0;


// === PID PPS ===
double SetpointR, InputR, OutputR;
double KpR = 2.0, KiR = 3.0, KdR = 0.0;
PID pidR(&InputR, &OutputR, &SetpointR, KpR, KiR, KdR, DIRECT);

// === PID PPS ===
double SetpointRXD, InputRXD, OutputRXD;
double KpRXD = 2.0, KiRXD = 3.0, KdRXD = 0.0;
PID pidRXD(&InputRXD, &OutputRXD, &SetpointRXD, KpRXD, KiRXD, KdRXD, DIRECT);

// === PID PPS ===
double SetpointL, InputL, OutputL;
double KpL = 2.0, KiL = 3.0, KdL = 0.0;
PID pidL(&InputL, &OutputL, &SetpointL, KpL, KiL, KdL, DIRECT);

// === PID PPS ===
double SetpointLXD, InputLXD, OutputLXD;
double KpLXD = 2.0, KiLXD = 3.0, KdLXD = 0.0;
PID pidLXD(&InputLXD, &OutputLXD, &SetpointLXD, KpLXD, KiLXD, KdLXD, DIRECT);

// === PID IMU YAW PPS===
double SetpointYAWPPS = 0, InputYAWPPS, OutputYAWPPS;
double KpYAWPPS = 0.5, KiYAWPPS = 0.0, KdYAWPPS = 0.0;
PID pidYAWPPS(&InputYAWPPS, &OutputYAWPPS, &SetpointYAWPPS, KpYAWPPS, KiYAWPPS, KdYAWPPS, DIRECT);

// === PID IMU YAW ERROR===
double SetpointYAWERR, InputYAWERR, OutputYAWERR;
double KpYAWERR = 1.0, KiYAWERR = 0.0, KdYAWERR = 0.0;
PID pidYAWERR(&InputYAWERR, &OutputYAWERR, &SetpointYAWERR, KpYAWERR, KiYAWERR, KdYAWERR, DIRECT);

// === PID IMU YAW ===
double SetpointYAW , InputYAW, OutputYAW;
double KpYAW = 1.5, KiYAW = 0.0, KdYAW = 0.7;
PID pidYAW(&InputYAW, &OutputYAW, &SetpointYAW, KpYAW, KiYAW, KdYAW, DIRECT);

// === PID IMU PITCH ===
double SetpointPITCH = 0, InputPITCH, OutputPITCH;
double KpPITCH = 0.6, KiPITCH = 0.0, KdPITCH = 0.05;
PID pidPITCH(&InputPITCH, &OutputPITCH, &SetpointPITCH, KpPITCH, KiPITCH, KdPITCH, DIRECT);

// === PID IMU PITCH ERROR ===
double SetpointPITCHERR, InputPITCHERR, OutputPITCHERR;
double KpPITCHERR = 3.0, KiPITCHERR = 0.0, KdPITCHERR = 0.0;
PID pidPITCHERR(&InputPITCHERR, &OutputPITCHERR, &SetpointPITCHERR, KpPITCHERR, KiPITCHERR, KdPITCHERR, DIRECT);

// === PID IMU ROLL ===
double SetpointROLL, InputROLL, OutputROLL;
double KpROLL = 1.2, KiROLL = 0.0, KdROLL = 0.0;
PID pidROLL(&InputROLL, &OutputROLL, &SetpointROLL, KpROLL, KiROLL, KdROLL, DIRECT);

// === PID IMU NYELAM ===
double SetpointNYELAM , InputNYELAM, OutputNYELAM;
double KpNYELAM = 1.0 , KiNYELAM = 0.0 , KdNYELAM = 0.0;
PID pidNYELAM(&InputNYELAM, &OutputNYELAM, &SetpointNYELAM, KpNYELAM, KiNYELAM, KdNYELAM, DIRECT);

// === Variabel Lain ===
float freqR = 0;
float freqL = 0;
float freqRXD = 0;
float freqLXD = 0;
float nilYAW = 0;
float nilPITCH = 0;
float nilROLL = 0;
float nilDEPTH = 0;
float nilX2 = 0;
float nilX = 1500;
float nilY = 0;
float m = 0, c = 0;
float speedR = 0;
float speedL = 0;
float speedRXD = 0;
float speedLXD = 0;
float speedDR = 0;
float speedDL = 0;
float speedBR = 0;
float speedBL = 0;
float OutPITCH = 0;
int dmaju;
unsigned long lastUpdate = 0;
int zona = 1;
unsigned long prevMillis = 0;
const unsigned long intervalLOOP = 20; // 1 ms
bool ZeroZ = false;

// ====== Definisi Toleransi ======
const float toleranceZ = 0.0;       // toleransi kedalaman
const float tolerancePitch = 8.0;   // toleransi derajat pitch
const float toleranceRoll = 8.0;    // toleransi derajat roll
const float toleranceYaw = 0.5;     // toleransi derajat yaw
const float toleranceYAWPPS = 2.0;   // toleransi yaw (derajat)
const float toleranceR   = 0.0;   // toleransi sensor kecepatan kanan (jika ada)
const float toleranceL   = 0.0;   // toleransi sensor kecepatan kiri (jika ada)

// ====== Hitung Error ======
float errorZ     = 0;
float errorPitch = 0;
float errorRoll  = 0;
float errorYaw   = 0;
float errorYAWPPS = 0;
float errorR   = 0;
float errorL   = 0;


// ===== Variabel global =====
float Vbat_thruster = 16.8;
float Vbat_system   = 16.2;
unsigned long lastUpdateDummy = 0;
float Vbat_system_noisy;
float Vbat_thruster_noisy;
float noiseThruster;
float noiseSystem;

bool thrusterActive = false;  // Status PB3
bool start1 = false;

// === I2C2 (PB10 = SCL, PB11 = SDA) untuk IMU BNO055 ===
TwoWire WIRE1(2, I2C_FAST_MODE);  // I2C2 default: PB10 (SCL), PB11 (SDA)
Adafruit_BNO055 bno = Adafruit_BNO055(55, 0x28, &WIRE1);


float yaw = 0, pitch = 0, roll = 0, yawl = 0, pitchl = 0, orientation = 0;
float yaw_offset = 0.0;   // Offset yaw (titik nol)
float yaw_raw = 0.0;

// === Alamat I2C dan register reset ===
//#define BNO055_ADDRESS 0x28
//#define BNO055_OPR_MODE_ADDR 0x3D
////#define OPERATION_MODE_CONFIG 0x00
////#define OPERATION_MODE_IMUPLUS 0x08

#define BNO055_ADDRESS        0x28
#define BNO055_OPR_MODE_ADDR  0x3D

#define OPERATION_MODE_CONFIG 0x00
#define OPERATION_MODE_IMU    0x08   // gyro + accel (tanpa magnetometer)


// === SETUP ===
void setup() {
  Serial.begin(115200);
  Serial2.begin(115200);

  // === Inisialisasi IMU ===
  //    Serial.println("Inisialisasi BNO055 (I2C2 via PB10/PB11)...");
  //      if (!bno.begin()) {
  //    Serial.println("Gagal mendeteksi BNO055! Cek kabel I2C.");
  //    while (1);
  //  }

  Serial.println("Inisialisasi BNO055...");
  if (!bno.begin()) {
    Serial.println("BNO055 tidak terdeteksi!");
    while (1);
  }
  delay(1000);                 // biarkan sensor stabil
  bno.setExtCrystalUse(true);  // <-- TARUH DI SINI

  // MASUK CONFIG
  writeBNO055Mode(OPERATION_MODE_CONFIG);
  delay(50);

  // MODE IMU (gyro + accel)
  writeBNO055Mode(OPERATION_MODE_IMU);
  delay(50);

  // KALIBRASI (ROBOT DIAM)
  calibrateIMU();

  // SET YAW = 0 (TITIK AWAL)
  yaw_offset = getYawRaw();
  yaw = 0;

  Serial.println("IMU READY — YAW = 0");


  // --- Thruster ---
  thrusterR.attach(escPinR);
  thrusterL.attach(escPinL);
  thrusterRXD.attach(escPinRXD);
  thrusterLXD.attach(escPinLXD);
  thrusterDR.attach(escPinDR);
  thrusterDL.attach(escPinDL);
  thrusterBR.attach(escPinBR);
  thrusterBL.attach(escPinBL);

  thrusterR.writeMicroseconds(1500);
  thrusterL.writeMicroseconds(1500);
  thrusterRXD.writeMicroseconds(1500);
  thrusterLXD.writeMicroseconds(1500);
  thrusterDR.writeMicroseconds(1500);
  thrusterDL.writeMicroseconds(1500);
  thrusterBR.writeMicroseconds(1500);
  thrusterBL.writeMicroseconds(1500);


  pinMode(UPSPEED, INPUT_PULLUP);
  pinMode(DOWNSPEED, INPUT_PULLUP);
  pinMode(AUTO, INPUT_PULLUP);
  pinMode(hallPinR, INPUT_PULLUP);
  pinMode(hallPinL, INPUT_PULLUP);
  pinMode(hallPinRXD, INPUT_PULLUP);
  pinMode(hallPinLXD, INPUT_PULLUP);
  pinMode(analogPinn, INPUT);   // analogRead akan set mode analog
  pinMode(ZERO_BTN_PIN, INPUT_PULLUP);
  pinMode(RST, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(hallPinR), countPulseR, RISING);
  attachInterrupt(digitalPinToInterrupt(hallPinL), countPulseL, RISING);
  attachInterrupt(digitalPinToInterrupt(hallPinRXD), countPulseRXD, RISING);
  attachInterrupt(digitalPinToInterrupt(hallPinLXD), countPulseLXD, RISING);
  attachInterrupt(digitalPinToInterrupt(UPSPEED), countPulseUp, RISING);
  attachInterrupt(digitalPinToInterrupt(DOWNSPEED), countPulseDown, RISING);
  attachInterrupt(digitalPinToInterrupt(AUTO), toggleThruster, RISING);


  // --- PID setup R ---
  pidR.SetMode(AUTOMATIC);
  pidR.SetOutputLimits(-200, 200);

  // --- PID setup RXD ---
  pidRXD.SetMode(AUTOMATIC);
  pidRXD.SetOutputLimits(-200, 200);

  // --- PID setup L ---
  pidL.SetMode(AUTOMATIC);
  pidL.SetOutputLimits(-200, 200);

  // --- PID setup LXD ---
  pidLXD.SetMode(AUTOMATIC);
  pidLXD.SetOutputLimits(-200, 200);

  // --- PID setup YAW PPS ---
  pidYAWPPS.SetMode(AUTOMATIC);
  pidYAWPPS.SetOutputLimits(-200, 200);

  // --- PID setup YAW ERROR ---
  pidYAWERR.SetMode(AUTOMATIC);
  pidYAWERR.SetOutputLimits(-500, 500);

  // --- PID setup YAW ---
  pidYAW.SetMode(AUTOMATIC);
  pidYAW.SetOutputLimits(-70, 70);

  // --- PID setup PITCH ---
  pidPITCH.SetMode(AUTOMATIC);
  pidPITCH.SetOutputLimits(-50, 50);

  // --- PID setup PITCH ERROR---
  pidPITCHERR.SetMode(AUTOMATIC);
  pidPITCHERR.SetOutputLimits(-300, 300);

  // --- PID setup ROLL ---
  pidROLL.SetMode(AUTOMATIC);
  pidROLL.SetOutputLimits(-50, 50);

  // --- PID setup NYELAM ---
  pidNYELAM.SetMode(AUTOMATIC);
  pidNYELAM.SetOutputLimits(-50, 50);

  // init buffer MA
  for (int i = 0; i < WINDOW; i++) {
    maBuf[i] = 0.0f;
  }

  Serial.println("Menunggu arming (tekan PB3 untuk aktifkan thruster)...");
  //  delay(3000);

}

// === LOOP ===
void loop() {
  unsigned long currentMillis = millis();
  static unsigned long prevMillis20 = 0;
  static unsigned long prevMillis100 = 0;

  if (currentMillis - prevMillis20 >= 10) {
    prevMillis20 = currentMillis;

    //  Vbat = baterai();
    bacaIMU();
    //  PPS();
    //  ultrasonic();
    Lokalisasi();
    //  dummy();
    pressure2();
    // dummybaterai();
  }
  //
  if (currentMillis - prevMillis100 >= 100) {
    prevMillis100 = currentMillis;
    //  monitor1();
    datagui();
    SerialGUI();
  }

}

void countPulseR() {

  pulseCountR_PPS++;

  if (MajuL) {
    maju1++;
  }
  else if (KananL) {
    //    kanan2++;
  }
  else if (KiriL) {
    kiri1++;
  }
  else if (MundurL) {
    //    mundur1++;
  }

}
void countPulseL() {

  pulseCountL_PPS++;

  if (MajuL) {
    maju2++;
  }
  else if (KananL) {
    kanan1++;
  }
  else if (KiriL) {
    //    kiri1++;
  }
  else if (MundurL) {
    //    mundur1++;
  }

}
void countPulseRXD() {

  pulseCountRXD_PPS++;

  if (MajuL) {
    //    maju1++;
  }
  else if (KananL) {
    //    kanan2++;
  }
  else if (KiriL) {
    kiri2++;
  }
  else if (MundurL) {
    //    mundur1++;
  }

}
void countPulseLXD() {

  pulseCountLXD_PPS++;

  if (MajuL) {
    //    maju1++;
  }
  else if (KananL) {
    kanan2++;
  }
  else if (KiriL) {
    //    kiri1++;
  }
  else if (MundurL) {
    //    mundur1++;
  }
}
void hitungSpeed() {

  float seg1 = (t4 - t2) / 1000.0; //4-2
  float seg2 = (t6 - t4) / 1000.0; //6-4
  float seg3 = (t8 - t6) / 1000.0; //8-6
  float seg4 = (t10 - t8) / 1000.0; //10-8
  float ratio = 16.8 / 16.8 ; //tegangan_sekarang / tegangan_normal;
  float avgTime2m = (seg1 + seg2 + seg3 + seg4) / 4.0;

  speed_mps = 2.0 / avgTime2m;
  speed_mps_actual = speed_mps * ratio;

  //  Serial.print("Speed stabil: ");
  //  Serial.println(speed_mps_actual, 3);
}
void setState(GerakanState newState) {
  if (currentState != newState) {
    currentState = newState;
    stateStartTime = millis();  // RESET TIMER KE 0
  }
}
