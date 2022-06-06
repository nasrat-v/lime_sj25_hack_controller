#include <SoftwareSerial.h>

SoftwareSerial SerialBLE(11, 10); // RX, TX
//SoftwareSerial SerialSJ25(03, 02); // RX, TX

// SJ25
#define __ENGINE_START_CMD__ 0x31 // '1'
#define __ENGINE_STOP_CMD__ 0x32 // '2'
#define __LIGHT_ON_CMD__ 0x33 // '3'
#define __LIGHT_OFF_CMD__ 0x34 // '4'
#define __LIGHT_BLINKING_CMD__ 0x35 // '5'
#define __FIRMWARE_VERSION_CMD__ 0x36 // '6'
// BLE
#define __BLE_CONNECT_STATE__ 0x01 // 1
#define __BLE_DISCONNECT_STATE__ 0xFFFF // -1

// SJ25
const uint8_t engine_start_payload[9] = {0x46, 0x43, 0x16, 0x61, 0x00, 0x01, 0xF1, 0xF2, 0x8F};
const uint8_t engine_stop_payload[9] = {0x46, 0x43, 0x16, 0x61, 0x00, 0x01, 0xF0, 0xE2, 0xAE};
const uint8_t light_on_payload[9] = {0x46, 0x43, 0x16, 0x12, 0x00, 0x01, 0xF1, 0x2B, 0x26};
const uint8_t light_off_payload[9] = {0x46, 0x43, 0x16, 0x12, 0x00, 0x01, 0xF0, 0x3B, 0x07};
const uint8_t light_blinking_payload[9] = {0x46, 0x43, 0x16, 0x13, 0x00, 0x01, 0xF1, 0x5D, 0x92};
const uint8_t firmware_version_payload[9] = {0x46, 0x43, 0x16, 0x14, 0x00, 0x00, 0x00, 0xC0, 0xB0};
// BLE
const uint8_t ble_connected_payload[9] = {0x4F, 0x4B, 0x2B, 0x43, 0x4F, 0x4E, 0x4E, 0x0D, 0x0A};
const uint8_t ble_disconnected_payload[9] = {0x4F, 0x4B, 0x2B, 0x4C, 0x4F, 0x53, 0x54, 0x0D, 0x0A};

void sendDataToSJ25(const uint8_t *data, const char *msg) {
  int i = -1;
  while (++i < 9)
    //SerialSJ25.write((byte)data[i]);
    Serial.println((byte)data[i]);
  Serial.println(msg);
}

void analyseDataSendCmd(int data) {
  Serial.println("hey");
  switch (data) {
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
      default:
        //Serial.println("Unknown CMD");
        //Serial.println(data);
        break;
    }
}

int checkBLEConnectionState(bool isBLEConnected, int data) {
  static int indexConnect = 0;
  static int indexDisconnect = 0;

  if (indexConnect == 8) {
    Serial.println("BLE Connected");
    digitalWrite(LED_BUILTIN, HIGH);
    indexConnect = 0;
    return (1);
  } else if (indexDisconnect == 8) {
    Serial.println("BLE Disconnected");
    digitalWrite(LED_BUILTIN, LOW);
    indexDisconnect = 0;
    return (-1);
  }
  if (!isBLEConnected && isDataRelativeToBLEState(data, ble_connected_payload[indexConnect]))
      indexConnect++;
  else
      indexConnect = 0;
  if (isBLEConnected && isDataRelativeToBLEState(data, ble_disconnected_payload[indexDisconnect]))
      indexDisconnect++;
  else
      indexDisconnect = 0;
  return (0);
}

inline bool isDataRelativeToBLEState(int data, uint8_t hexState) {
  return (data == hexState);
}

void setup() {
  SerialBLE.begin(9600);
  //SerialSJ25.begin(9600);
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.println("Setup");
}

void loop() {
  int data;
  int bleState = 0;
  static bool isBLEConnected = false;
  
  if (SerialBLE.available()) {
    data = SerialBLE.read();
    Serial.println("Data received");
    if ((bleState = checkBLEConnectionState(isBLEConnected, data)) == __BLE_CONNECT_STATE__)
      isBLEConnected = true;
    else if (bleState == __BLE_DISCONNECT_STATE__)
      isBLEConnected = false;
    if (isBLEConnected)
      analyseDataSendCmd(data);
  }
}
