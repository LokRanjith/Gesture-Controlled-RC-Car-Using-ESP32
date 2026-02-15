// RLR INVENTIONS

#include <Wire.h>
#include <WiFi.h>
#include <esp_now.h>

#define MPU_ADDR 0x68

uint8_t receiverMAC[] = {0xC0, 0xCD, 0xD6, 0x84, 0x71, 0x10}; // receiver MAC : C0:CD:D6:84:71:10

int16_t ax, ay, az;
float pitch, roll;

typedef struct {
  char cmd;
  uint8_t speed;
} ControlData;

ControlData data;

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);

  WiFi.mode(WIFI_STA);
  esp_now_init();

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, receiverMAC, 6);
  peer.encrypt = false;
  esp_now_add_peer(&peer);

  Serial.println("Transmitter Ready");
}

void loop() {
  readMPU();
  calculateAngles();
  decideCommand();
  esp_now_send(receiverMAC, (uint8_t*)&data, sizeof(data));
  delay(40);
}

void readMPU() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 6, true);

  ax = Wire.read() << 8 | Wire.read();
  ay = Wire.read() << 8 | Wire.read();
  az = Wire.read() << 8 | Wire.read();
}

void calculateAngles() {
  roll = atan2(ax, sqrt(ay * ay + az * az)) * 180 / PI;
  pitch  = atan2(ay, sqrt(ax * ax + az * az)) * 180 / PI;
}

void decideCommand() {
  data.cmd = 'S';
  float angleMag = 0;

  if (pitch > 15) {
    data.cmd = 'B';
    angleMag = pitch;
  }
  else if (pitch < -15) {
    data.cmd = 'F';
    angleMag = abs(pitch);
  }
  else if (roll > 15) {
    data.cmd = 'R';
    angleMag = roll;
  }
  else if (roll < -15) {
    data.cmd = 'L';
    angleMag = abs(roll);
  }

  angleMag = constrain(angleMag, 15, 45);
  data.speed = map(angleMag, 15, 45, 80, 255);

  Serial.print("CMD: ");
  Serial.print(data.cmd);
  Serial.print(" Speed: ");
  Serial.println(data.speed);
}
