// RLR INVENTIONS

#include <WiFi.h>
#include <esp_now.h>

#define IN1 12
#define IN2 14
#define IN3 27
#define IN4 26
#define ENA 25
#define ENB 33

unsigned long lastPacketTime = 0;
const unsigned long FAILSAFE_TIME = 500;

typedef struct {
  char cmd;
  uint8_t speed;
} ControlData;

ControlData received;

void stopMotors();

void onReceive(const esp_now_recv_info *info, const uint8_t *data, int len) {
  memcpy(&received, data, sizeof(received));
  lastPacketTime = millis();

  Serial.print("CMD: ");
  Serial.print(received.cmd);
  Serial.print(" Speed: ");
  Serial.println(received.speed);
}

void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  stopMotors();

  WiFi.mode(WIFI_STA);
  esp_now_init();
  esp_now_register_recv_cb(onReceive);

  Serial.println("Receiver Ready");
}

void loop() {
  if (millis() - lastPacketTime > FAILSAFE_TIME) {
    stopMotors();   // FAIL SAFE
    return;
  }

  analogWrite(ENA, received.speed);
  analogWrite(ENB, received.speed);

  switch (received.cmd) {
    case 'F': forward(); break;
    case 'B': backward(); break;
    case 'L': left(); break;
    case 'R': right(); break;
    default: stopMotors();
  }
}

void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void left() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void right() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}
