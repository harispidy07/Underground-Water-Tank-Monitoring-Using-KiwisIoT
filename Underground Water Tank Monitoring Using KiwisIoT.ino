#include <ESP8266WiFi.h>
#include <KiwisIoT.h>

// Wi-Fi Credentials
const char* ssid = "YOUR_WIFI_NAME";
const char* pass = "YOUR_WIFI_PASSWORD";

// KiwisIoT Topic ID
const char* topic = "YOUR_TOPIC_ID";

// KiwisIoT Object
KiwisIoT kiwisiot(ssid, pass, topic);

// Ultrasonic Sensor Pins
#define TRIG_PIN D5
#define ECHO_PIN D6

// Tank Calibration
// Update these values according to actual installation
const float EMPTY_DISTANCE_CM = 150.0;
const float FULL_DISTANCE_CM = 20.0;

// Timing
unsigned long lastMeasurementTime = 0;
unsigned long lastSendTime = 0;

const unsigned long measurementInterval = 1000;
const unsigned long sendInterval = 5000;

// Water Level
int waterLevelPercentage = 0;

// Distance
float measuredDistance = 0.0;

// Tank Status
String tankStatus = "SENSOR ERROR";

// Sensor Validity
bool sensorValid = false;

// Measure Ultrasonic Distance
float measureDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  // Timeout after 30 milliseconds
  unsigned long duration = pulseIn(
    ECHO_PIN,
    HIGH,
    30000
  );

  // No valid echo received
  if (duration == 0) {
    return -1.0;
  }

  // Calculate distance in centimetres
  float distance = duration * 0.0343 / 2.0;

  return distance;
}

// Calculate Water Level
void calculateWaterLevel() {

  measuredDistance = measureDistance();

  // Validate sensor measurement
  if (measuredDistance < FULL_DISTANCE_CM ||
      measuredDistance > EMPTY_DISTANCE_CM) {

    sensorValid = false;
    tankStatus = "SENSOR ERROR";

    Serial.println("Invalid Distance Measurement");

    return;
  }

  sensorValid = true;

  // Calculate water level percentage
  float level = (
    (EMPTY_DISTANCE_CM - measuredDistance) /
    (EMPTY_DISTANCE_CM - FULL_DISTANCE_CM)
  ) * 100.0;

  // Restrict percentage between 0 and 100
  level = constrain(level, 0.0, 100.0);

  // Convert to integer
  waterLevelPercentage = (int)(level + 0.5);

  // Determine tank status
  if (waterLevelPercentage <= 0) {

    tankStatus = "EMPTY";

  }
  else if (waterLevelPercentage < 25) {

    tankStatus = "LOW";

  }
  else if (waterLevelPercentage < 50) {

    tankStatus = "MEDIUM";

  }
  else if (waterLevelPercentage < 90) {

    tankStatus = "HIGH";

  }
  else {

    tankStatus = "FULL";

  }

  // Serial Monitor
  Serial.println();
  Serial.println("------ UNDERGROUND WATER TANK ------");

  Serial.print("Distance: ");
  Serial.print(measuredDistance, 2);
  Serial.println(" cm");

  Serial.print("Water Level: ");
  Serial.print(waterLevelPercentage);
  Serial.println(" %");

  Serial.print("Tank Status: ");
  Serial.println(tankStatus);

  Serial.println("------------------------------------");
}

// Send Data to KiwisIoT
void sendToKiwisIoT() {

  // Do not send invalid measurements
  if (!sensorValid) {

    // Channel 1: String status
    kiwisiot.send("1", tankStatus);

    Serial.println("Sensor Error Sent to KiwisIoT");

    return;
  }

  // Channel 0: Integer water level percentage
  kiwisiot.send("0", waterLevelPercentage);

  // Channel 1: String tank status
  kiwisiot.send("1", tankStatus);

  Serial.println("KiwisIoT Data Transmission");

  Serial.print("Channel 0 - Water Level: ");
  Serial.print(waterLevelPercentage);
  Serial.println(" %");

  Serial.print("Channel 1 - Tank Status: ");
  Serial.println(tankStatus);
}

void setup() {

  Serial.begin(115200);

  // Configure sensor pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);

  // Initialize KiwisIoT
  kiwisiot.begin();

  Serial.println();
  Serial.println("Underground Water Tank Monitoring");
  Serial.println("System Started");
}

void loop() {

  // Maintain KiwisIoT communication
  kiwisiot.run();

  unsigned long currentMillis = millis();

  // Measure water level every second
  if (currentMillis - lastMeasurementTime >=
      measurementInterval) {

    lastMeasurementTime = currentMillis;

    calculateWaterLevel();
  }

  // Send monitoring data every five seconds
  if (currentMillis - lastSendTime >=
      sendInterval) {

    lastSendTime = currentMillis;

    sendToKiwisIoT();
  }
}