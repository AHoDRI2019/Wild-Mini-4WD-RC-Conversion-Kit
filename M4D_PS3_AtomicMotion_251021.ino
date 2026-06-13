/**
 * @file DriverSample.ino
 * @author SeanKwok (shaoxiang@m5stack.com)
 * @brief Atomic Motion Test
 * @version 0.1
 * @date 2024-01-24
 *
 *
 * @Hardwares: M5AtomS3 + Atomic Motion
 * @Platform Version: Arduino M5Stack Board Manager v2.0.9
 * @Dependent Library:
 * M5GFX: https://github.com/m5stack/M5GFX
 * M5Unified: https://github.com/m5stack/M5Unified
 * M5AtomicMotion: https://github.com/m5stack/M5Atomic-Motion
 */

#include "M5Unified.h"
#include "M5GFX.h"
#include "M5AtomicMotion.h"

#include "Ps3Controller.h"

M5AtomicMotion AtomicMotion;

int i;

float input_THROTTLE;
float input_STEER;

void onConnect(){
    Serial.println("Connected.");
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);

    M5.Display.setTextColor(GREEN);
    M5.Display.setTextDatum(middle_center);
    M5.Display.setTextSize(2);
    M5.Display.drawString("Atomic Init", M5.Display.width() / 2,
                          M5.Display.height() / 2);

    m5::board_t board = M5.getBoard();

    uint8_t sda, scl;

    if (board == m5::board_t::board_M5AtomS3) {
        sda = 38;
        scl = 39;
    } else {
        sda = 25;
        scl = 21;
    }

    while (!AtomicMotion.begin(&Wire, M5_ATOMIC_MOTION_I2C_ADDR, sda, scl,
                               100000)) {
        M5.Display.clear();
        M5.Display.drawString("Init Fail", M5.Display.width() / 2,
                              M5.Display.height() / 2);
        Serial.println("Atomic Motion begin failed");
        delay(1000);
    }

    M5.Display.clear();
    M5.Display.drawString("Motion", M5.Display.width() / 2,
                          M5.Display.height() / 2);

    Serial.println("Atomic Motion Test");
      //PS3コントローラ接続（固有のBluetooth MAC Addressを使用）
  Ps3.attachOnConnect(onConnect);
  Ps3.begin("94:B9:7E:AD:2A:72");//"94:B9:7E:AD:AC:9E"
  Serial.begin(115200);

  // ペアリング待ち
  while (!Ps3.isConnected()){
    delay(1000);
  }

  i = 1;

  delay(1000);
}

void loop() {
    //PS3コントローラからの値読み込み
    input_THROTTLE = 0.75 * Ps3.data.analog.stick.ly;//default:0.65, 十分に充電してあれば0.90まではいけるがバックが少し遅くなる感じ？, 1.00にすると前進指令時にも後退してしまう
    input_STEER = 0.15 * Ps3.data.analog.stick.rx;

    AtomicMotion.setMotorSpeed(0, - input_THROTTLE);
    AtomicMotion.setServoAngle(0, 30 + input_STEER);

    delay(10);

    i = i + 1;
    
    if (i % 5 == 1) {
      Serial.print(input_THROTTLE);   Serial.print("\t");
      Serial.print(input_STEER);   Serial.print("\t");   
      Serial.print("\n");
    }
}
