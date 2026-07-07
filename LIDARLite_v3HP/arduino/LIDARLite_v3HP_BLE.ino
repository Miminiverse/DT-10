 /**ISSUE:
 There is a known issue with the wire library and the LIDARLite_v3HP.cpp.
 Before running this test, please apply the following fix to the LIDAR-Lite library:
 Add #define LEGACY_I2C into LIDARLite_v3HP.cpp file in the LIDAR-Lite library and remove the broken LIDARLite_v4LED.cpp file.
*/

#include <Wire.h>
#include <LIDARLite.h>
#include <ArduinoBLE.h>

const char* deviceServiceUuid = "19B10000-E8F2-537E-4F6C-D104768A1214";
const char* lidarCharacteristicUuid = "19B10001-E8F2-537E-4F6C-D104768A1214";

BLEService lidarService(deviceServiceUuid);
// Use BLEUnsignedIntCharacteristic because distance fits easily in a 16-bit or 32-bit integer
BLEUnsignedIntCharacteristic distanceCharacteristic(lidarCharacteristicUuid, BLERead | BLENotify);

LIDARLite lidarLite;
int cal_cnt = 0;
unsigned long lastUpdate = 0;

void setup() {
  Serial.begin(9600);

  // Initialize LiDAR-Lite
  lidarLite.begin(0, true);
  lidarLite.configure(0);

  // Initialize BLE
  if (!BLE.begin()) {
    Serial.println("Starting BLE failed!");
    while (1);
  }

  BLE.setLocalName("Lidar_long");
  BLE.setAdvertisedService(lidarService);
  
  lidarService.addCharacteristic(distanceCharacteristic);
  BLE.addService(lidarService);
  
  // Start advertising
  BLE.advertise();
  Serial.println("BLE LiDAR Device Active, waiting for connections...");
}

void loop() {
  BLEDevice central = BLE.central();

  if (central) {
    Serial.print("Connected to central: ");
    Serial.println(central.address());

    // Give macOS/CoreBluetooth a brief moment to discover services 
    // before throwing data down the line
    delay(200); 

    while (central.connected()) {
      unsigned long currentMillis = millis();
      
      if (currentMillis - lastUpdate >= 10) {
        lastUpdate = currentMillis;
        
        int dist;
        if (cal_cnt == 0) {
          dist = lidarLite.distance();
        } else {
          dist = lidarLite.distance(false);
        }

        cal_cnt = (cal_cnt + 1) % 100;

        // Ensure we only write if still connected
        if (central.connected()) {
          distanceCharacteristic.writeValue((uint32_t)dist);
        }
      }
    }

    Serial.print("Disconnected from central: ");
    Serial.println(central.address());
  }
}