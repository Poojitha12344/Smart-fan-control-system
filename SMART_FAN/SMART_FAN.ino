  #include <DHT.h>
#include <SoftwareSerial.h>

// DHT setup
#define DHTPIN 8
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// Bluetooth RX, TX
SoftwareSerial BT(2, 3);

// Relay pin
int relayPin = 7;

// Mode variable
String mode = "AUTO";

void setup() {
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, LOW); // Fan OFF initially

  Serial.begin(9600);
  BT.begin(9600);
  dht.begin();
}

void loop() {

  // 🔵 Read Bluetooth command
  if (BT.available()) {
    String cmd = BT.readString();
    cmd.trim();

    if (cmd == "AUTO") {
      mode = "AUTO";
    }
    else if (cmd == "ON") {
      mode = "MANUAL";
      digitalWrite(relayPin, HIGH); // Fan ON
    }
    else if (cmd == "OFF") {
      mode = "MANUAL";
      digitalWrite(relayPin, LOW);  // Fan OFF
    }
  }

  // 🟢 AUTO MODE (Temp + Humidity)
  if (mode == "AUTO") {

    float temp = dht.readTemperature();
    float hum  = dht.readHumidity();

    if (!isnan(temp) && !isnan(hum)) {

      // 🔥 Condition: BOTH must be high
      if (temp > 30 || hum > 65) {
        digitalWrite(relayPin, HIGH); // Fan ON
      } 
      else {
        digitalWrite(relayPin, LOW);  // Fan OFF
      }

      // 📲 Send data to mobile app
      BT.print("Temp:");
      BT.print(temp);
      BT.print("C  Hum:");
      BT.print(hum);
      BT.println("%");
    }
  }

  delay(2000); // Required for DHT11 stability
}
