#define BLYNK_TEMPLATE_ID "TMPL2D5C7fpRi"
#define BLYNK_TEMPLATE_NAME "BandaTransportadoraa"
#define BLYNK_AUTH_TOKEN "ByY7ItGfSCHTUnp1eHdE4RuCPzXK8bmu"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <ESP32Servo.h>

// WIFI
char ssid[] = "USTA_Estudiantes";
char pass[] = "#soytomasino";

// =====================
// MOTOR
// =====================
#define IN1 26
#define IN2 13
#define ENA 27

int vel_lenta  = 150;
int vel_media  = 190;
int vel_rapida = 230;

bool sentido = true;

// =====================
// SERVOS
// =====================
Servo servo1; // MEDIANO → pin 22
Servo servo2; // PEQUEÑO → pin 14

#define SERVO1_PIN 22
#define SERVO2_PIN 14

// =====================
// SENSORES
// =====================
#define S_PEQUENO 32
#define S_MEDIANO 33
#define S_GRANDE  34

// =====================
// CONTADORES
// =====================
int contPeq = 0;
int contMed = 0;
int contGra = 0;
int contTotal = 0;

// =====================
// DETECCION
// =====================
bool detectando = false;
bool vioPeq = false;
bool vioMed = false;
bool vioGra = false;

// =====================
// BLOQUEOS
// =====================
bool bloqueoGrande = false;
bool bloqueoMediano = false;

unsigned long tBloqueoGrande = 0;
unsigned long tBloqueoMediano = 0;

// =====================
// CONTROL SERVOS
// =====================
bool servo1Activo = false;
bool servo2Activo = false;

unsigned long tServo1 = 0;
unsigned long tServo2 = 0;

// =====================
// MOTOR FUNCIONES
// =====================
void moverMotor(int velocidad) {

  if (sentido) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
  }

  analogWrite(ENA, velocidad);
}

void detenerMotor() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 0);
}

// =====================
// CONTROL SERIAL
// =====================
void controlSerial() {

  if (Serial.available()) {
    char c = Serial.read();

    switch(c) {
      case '1': moverMotor(vel_lenta); Serial.println("SERIAL → LENTO"); break;
      case '2': moverMotor(vel_media); Serial.println("SERIAL → MEDIO"); break;
      case '3': moverMotor(vel_rapida); Serial.println("SERIAL → RAPIDO"); break;
      case '0': detenerMotor(); Serial.println("SERIAL → STOP"); break;
      case '4': sentido = !sentido; Serial.println("SERIAL → CAMBIO SENTIDO"); break;
    }
  }
}

// =====================
// BLYNK BOTONES
// =====================
BLYNK_WRITE(V6){ if(param.asInt()) moverMotor(vel_lenta); }
BLYNK_WRITE(V7){ if(param.asInt()) moverMotor(vel_media); }
BLYNK_WRITE(V8){ if(param.asInt()) moverMotor(vel_rapida); }
BLYNK_WRITE(V5){ if(param.asInt()) detenerMotor(); }

BLYNK_WRITE(V9){
  if(param.asInt()){
    sentido = !sentido;
    Serial.println("BLYNK → CAMBIO SENTIDO");
  }
}

// =====================
// SETUP
// =====================
void setup() {

  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);

  pinMode(S_PEQUENO, INPUT);
  pinMode(S_MEDIANO, INPUT);
  pinMode(S_GRANDE, INPUT);

  servo1.setPeriodHertz(50);
  servo2.setPeriodHertz(50);

  servo1.attach(SERVO1_PIN, 500, 2400);
  servo2.attach(SERVO2_PIN, 500, 2400);

  servo1.write(0);
  servo2.write(0);

  // WIFI + BLYNK
  WiFi.begin(ssid, pass);

  unsigned long t = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t < 5000) {
    delay(200);
  }

  if (WiFi.status() == WL_CONNECTED) {
    Blynk.config(BLYNK_AUTH_TOKEN);
    Blynk.connect();
    Serial.println("WiFi conectado ✅");
  } else {
    Serial.println("WiFi no conectado ⚠️");
  }

  Serial.println("Sistema completo listo ✅");
}

// =====================
// LOOP
// =====================
void loop() {

  Blynk.run();
  controlSerial();

  bool s1 = digitalRead(S_PEQUENO) == LOW;
  bool s2 = digitalRead(S_MEDIANO) == LOW;
  bool s3 = digitalRead(S_GRANDE)  == LOW;

  // LIBERAR BLOQUEOS
  if (bloqueoGrande && millis() - tBloqueoGrande >= 2000) bloqueoGrande = false;
  if (bloqueoMediano && millis() - tBloqueoMediano >= 2000) bloqueoMediano = false;

  // REGRESO SERVOS
  if (servo1Activo && millis() - tServo1 >= 3000) {
    servo1.write(0);
    servo1Activo = false;
    Serial.println("Servo MEDIANO regresó");
  }

  if (servo2Activo && millis() - tServo2 >= 5000) {
    servo2.write(0);
    servo2Activo = false;
    Serial.println("Servo PEQUEÑO regresó");
  }

  // DETECCION INICIO
  if ((s1 || s2 || s3) && !detectando) {
    detectando = true;
    vioPeq = vioMed = vioGra = false;
    Serial.println("Limón entrando...");
  }

  // DURANTE
  if (detectando) {
    if (s1) vioPeq = true;
    if (s2) vioMed = true;
    if (s3) vioGra = true;
  }

  // FIN DETECCION
  if (!s1 && !s2 && !s3 && detectando) {

    detectando = false;
    Serial.println("Limón salió");

    // GRANDE
    if (vioGra) {
      contGra++;
      contTotal++;
      Serial.println("LIMON GRANDE");

      bloqueoGrande = true;
      tBloqueoGrande = millis();
    }

    // MEDIANO
    else if (vioMed && !bloqueoGrande) {
      contMed++;
      contTotal++;
      Serial.println("LIMON MEDIANO");

      bloqueoMediano = true;
      tBloqueoMediano = millis();

      servo1.write(140);
      servo1Activo = true;
      tServo1 = millis();
    }

    // PEQUEÑO
    else if (vioPeq && !bloqueoGrande && !bloqueoMediano) {
      contPeq++;
      contTotal++;
      Serial.println("LIMON PEQUEÑO");

      servo2.write(140);
      servo2Activo = true;
      tServo2 = millis();
    }

    // ENVIO BLYNK
    Blynk.virtualWrite(V0, contPeq);
    Blynk.virtualWrite(V1, contMed);
    Blynk.virtualWrite(V2, contGra);
    Blynk.virtualWrite(V3, contTotal);

    // SERIAL COMPLETO
    Serial.println("------");
    Serial.print("Pequeños: "); Serial.println(contPeq);
    Serial.print("Medianos: "); Serial.println(contMed);
    Serial.print("Grandes: "); Serial.println(contGra);
    Serial.print("TOTAL: "); Serial.println(contTotal);
    Serial.println("------");
  }
}