#include <SoftwareSerial.h>

SoftwareSerial SerialBLE(11, 10); // RX, TX
SoftwareSerial SerialSJ25(4, 3); // RX, TX

// SJ25
#define __ENGINE_START_CMD__ 0x01 // 1
#define __ENGINE_STOP_CMD__ 0x02 // 2
#define __LIGHT_ON_CMD__ 0x03 // 3
#define __LIGHT_OFF_CMD__ 0x04 // 4
#define __LIGHT_BLINKING_CMD__ 0x05 // 5
#define __FIRMWARE_VERSION_CMD__ 0x06 // 6
// BLE
#define __BLE_CONNECT_RESPONSE__ "OK+CONN\r\n"
#define __BLE_DISCONNECT_RESPONSE__ "OK+LOST\r\n"
#define __PASSWD__ "KALASH"

// SJ25
const uint8_t engine_start_payload[9] = {0x46, 0x43, 0x16, 0x61, 0x00, 0x01, 0xF1, 0xF2, 0x8F};
const uint8_t engine_stop_payload[9] = {0x46, 0x43, 0x16, 0x61, 0x00, 0x01, 0xF0, 0xE2, 0xAE};
const uint8_t light_on_payload[9] = {0x46, 0x43, 0x16, 0x12, 0x00, 0x01, 0xF1, 0x2B, 0x26};
const uint8_t light_off_payload[9] = {0x46, 0x43, 0x16, 0x12, 0x00, 0x01, 0xF0, 0x3B, 0x07};
const uint8_t light_blinking_payload[9] = {0x46, 0x43, 0x16, 0x13, 0x00, 0x01, 0xF1, 0x5D, 0x92};
const uint8_t firmware_version_payload[9] = {0x46, 0x43, 0x16, 0x14, 0x00, 0x00, 0x00, 0xC0, 0xB0};

void sendDataToSJ25(const uint8_t *data, const char *msg) {
  int nb = -1;
  int i = -1;
  
  while (++nb < 2) {
    while (++i < 9) {
      SerialSJ25.write((byte)data[i]);
    }
    delay(1000);
  }
  Serial.println(msg);
}

void analyseDataSendCmd(String data) {
  int cmd = atoi(data.c_str());

  switch (cmd) {
      case __ENGINE_START_CMD__:
        sendDataToSJ25(engine_start_payload, "Engine START");
        break;
      case __ENGINE_STOP_CMD__:
        sendDataToSJ25(engine_stop_payload, "Engine STOP");
        break;
      case __LIGHT_ON_CMD__:
        sendDataToSJ25(light_on_payload, "Light ON");
        break;
      case __LIGHT_OFF_CMD__:
        sendDataToSJ25(light_off_payload, "Light OFF");
        break;
      case __LIGHT_BLINKING_CMD__:
        sendDataToSJ25(light_blinking_payload, "Light BLINKING");
        break;
      case __FIRMWARE_VERSION_CMD__:
        sendDataToSJ25(firmware_version_payload, "Firmware VERSION");
        // read SJ25 output
        break;
    }
}

void checkConnectionState(String data, bool *isConnected, bool *isAuthenticated) {
  if (data == __BLE_CONNECT_RESPONSE__) {
    *isConnected = true;
    *isAuthenticated = false;
  } else if (data == __BLE_DISCONNECT_RESPONSE__) {
    *isConnected = false;
    *isAuthenticated = false;
  }
}

void checkPasswd(String data, bool *isAuthenticated) {
  *isAuthenticated = (data == __PASSWD__);
}

void setup() {
  /*Serial.begin(9600);
  while (!Serial) {
    ; // wait for serial port to connect. Needed for native USB port only
  }*/
  SerialBLE.begin(9600);
  SerialSJ25.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  static bool isConnected = false;
  static bool isAuthenticated = false;
  String data;

  // Because we have two ports we have to tell when port should listen
  // https://docs.arduino.cc/tutorials/communication/TwoPortReceive
  SerialBLE.listen();
  if (SerialBLE.available()) {
    data = SerialBLE.readString();
    checkConnectionState(data, &isConnected, &isAuthenticated);
    if (isConnected && !isAuthenticated) {
      checkPasswd(data, &isAuthenticated);
    }
    if (isConnected && isAuthenticated) {
      digitalWrite(LED_BUILTIN, HIGH);
      analyseDataSendCmd(data);
    } else {
      digitalWrite(LED_BUILTIN, LOW);
    }
  }
}
