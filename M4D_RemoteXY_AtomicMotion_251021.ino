#include <Wire.h>
#include "M5Unified.h"
#include "M5GFX.h"
#include "M5AtomicMotion.h"
#include <BLEDevice.h>

M5AtomicMotion AtomicMotion;

int i;
float input_THROTTLE;
float input_STEER;

//////////////////////////////////////////////
//        RemoteXY include library          //
//////////////////////////////////////////////

#define REMOTEXY_MODE__ESP32CORE_BLE

// RemoteXY connection settings 
#define REMOTEXY_BLUETOOTH_NAME "AHoDRI-test"

#include <RemoteXY.h>

// RemoteXY GUI configuration  
#pragma pack(push, 1)  
uint8_t RemoteXY_CONF[] =   // 35 bytes
  { 255,2,0,0,0,28,0,19,0,0,0,65,72,111,68,82,73,0,31,1,
  106,200,1,1,1,0,5,23,69,60,60,0,2,26,31 };
  
// this structure defines all the variables and events of your control interface 
struct {

    // input variables
  int8_t joystick_01_x; // from -100 to 100
  int8_t joystick_01_y; // from -100 to 100

    // other variable
  uint8_t connect_flag;  // =1 if wire connected, else =0

} RemoteXY;   
#pragma pack(pop)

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
 
  RemoteXY_Init(); 
  Wire.begin();
  Serial.begin(115200);
  i = 1;
  delay(1000);
}

void loop() {
    RemoteXY_Handler();
    input_THROTTLE = 1.00 * RemoteXY.joystick_01_y;//0.80
    input_STEER = 0.20 * RemoteXY.joystick_01_x;

    AtomicMotion.setMotorSpeed(0, input_THROTTLE);
    AtomicMotion.setServoAngle(0, 25 + input_STEER);

    delay(10);

    i = i + 1;
    
    if (i % 5 == 1) {
      Serial.print(input_THROTTLE);   Serial.print("\t");
      Serial.print(input_STEER);   Serial.print("\t");   
      Serial.print("\n");
    }
}
