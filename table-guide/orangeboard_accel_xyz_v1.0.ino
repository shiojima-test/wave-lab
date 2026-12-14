/*
  作業台ガイド用　オレンジボード＋加速度センサー　v1.0（2026-12-14）

  加速度の x,y,z（単位 g）を、1行に「x,y,z」で USB シリアルに送る。
  作業台ガイドの「ボード接続（USB）」で受け取り、ノコギリを引いた回数などを数える。

  つなぎ方：加速度センサーをボードの左上に差す
  通信速度：115200（作業台ガイドの通信速度も 115200 にする）
  送る間隔：20ミリ秒ごと（1秒に約50行）
  測れる幅：±16g（12/10 のブルーボードと同じ設定。ノコギリを強く引いても振り切れにくい）

  センサーの読み方は、スクーミーブロックエディタが出す加速度センサーのコードと同じ。
*/
#include <SchooMyUtilities.h>
#include <Wire.h>
SchooMyUtilities scmUtils = SchooMyUtilities();

#define MPU6050_ADDR 0x68
#define ACCEL_LSB_PER_G 2048.0   // ±16g のとき 1g = 2048
#define SEND_INTERVAL 20         // 送る間隔（ミリ秒）

unsigned long lastSendMs = 0;

void writeReg(byte reg, byte data) {
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(reg);
  Wire.write(data);
  Wire.endTransmission();
}

// 加速度を読む（単位 g）。読めなかったときは false
bool readAccel(float &ax, float &ay, float &az) {
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU6050_ADDR, 6, true);
  if (Wire.available() < 6) return false;
  int16_t rx = Wire.read() << 8 | Wire.read();
  int16_t ry = Wire.read() << 8 | Wire.read();
  int16_t rz = Wire.read() << 8 | Wire.read();
  ax = rx / ACCEL_LSB_PER_G;
  ay = ry / ACCEL_LSB_PER_G;
  az = rz / ACCEL_LSB_PER_G;
  return true;
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Wire.begin();
  writeReg(0x6B, 0x01);   // スリープを解いて動かす
  writeReg(0x1C, 0x18);   // 測れる幅を ±16g にする
}

void loop() {
  if (millis() - lastSendMs < SEND_INTERVAL) return;
  lastSendMs = millis();
  float ax, ay, az;
  if (!readAccel(ax, ay, az)) return;
  Serial.print(ax, 2);
  Serial.print(",");
  Serial.print(ay, 2);
  Serial.print(",");
  Serial.println(az, 2);
}
