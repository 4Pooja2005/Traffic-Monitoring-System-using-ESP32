#define BLYNK_TEMPLATE_ID    "TMPL30_BQTOFk"
#define BLYNK_TEMPLATE_NAME  "TRAFFIC MONITOR"
#define BLYNK_AUTH_TOKEN     "HOwKR5GUvywn5qpYkMQFAqz_UDjnM3Vu"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// Blynk Auth Token
char auth[] = "HOwKR5GUvywn5qpYkMQFAqz_UDjnM3Vu";

// WiFi credentials
char ssid[] = "userid";
char pass[] = "password";

// Ultrasonic sensor pins
#define TRIG1 2
#define ECHO1 4
#define TRIG2 5
#define ECHO2 18
#define TRIG3 19
#define ECHO3 21
#define TRIG4 22
#define ECHO4 23

// LED pins
#define LED1 25
#define LED2 26
#define LED3 27
#define LED4 14

void setup() {
  Serial.begin(115200);
  Blynk.begin(auth, ssid, pass);

  // Sensor pin setup
  pinMode(TRIG1, OUTPUT); pinMode(ECHO1, INPUT);
  pinMode(TRIG2, OUTPUT); pinMode(ECHO2, INPUT);
  pinMode(TRIG3, OUTPUT); pinMode(ECHO3, INPUT);
  pinMode(TRIG4, OUTPUT); pinMode(ECHO4, INPUT);

  // LED setup
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);
  pinMode(LED4, OUTPUT);
}

void loop() {
  Blynk.run();

  // --- Lane 1 ---
  digitalWrite(LED1, HIGH);
  int dist1 = getDistance(TRIG1, ECHO1);
  int time1 = calculateWaitTime(dist1);
  display(1, dist1, time1);
  delay(time1 * 1000);
  digitalWrite(LED1, LOW);

  // --- Lane 2 ---
  digitalWrite(LED2, HIGH);
  int dist2 = getDistance(TRIG2, ECHO2);
  int time2 = calculateWaitTime(dist2);
  display(2, dist2, time2);
  delay(time2 * 1000);
  digitalWrite(LED2, LOW);

  // --- Lane 3 ---
  digitalWrite(LED3, HIGH);
  int dist3 = getDistance(TRIG3, ECHO3);
  int time3 = calculateWaitTime(dist3);
  display(3, dist3, time3);
  delay(time3 * 1000);
  digitalWrite(LED3, LOW);

  // --- Lane 4 ---
  digitalWrite(LED4, HIGH);
  int dist4 = getDistance(TRIG4, ECHO4);
  int time4 = calculateWaitTime(dist4);
  display(4, dist4, time4);
  delay(time4 * 1000);
  digitalWrite(LED4, LOW);
}

// =================== FUNCTION DEFINITIONS ===================

int getDistance(int trigpin, int echopin) {
  digitalWrite(trigpin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigpin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigpin, LOW);

  long duration = pulseIn(echopin, HIGH, 30000); // 30 ms timeout
  int distance = duration * 0.034 / 2;  // convert to cm

  if (distance <= 0 || distance > 400) return 400;
  return distance;
}

int calculateWaitTime(int distance) {
  if (distance < 5) return 30;
  else if (distance < 10) return 20;
  else if (distance < 15) return 15;
  else if (distance < 20) return 12;
  else if (distance < 25) return 10;
  else if (distance < 30) return 8;
  else if (distance < 35) return 5;
  else if (distance < 40) return 3;
  else return 1;
}

void display(int lane, int dist, int time) {
  Serial.print("Lane "); Serial.print(lane);
  Serial.print(" | Distance: "); Serial.print(dist); Serial.print(" cm");
  Serial.print(" | Wait Time: "); Serial.print(time); Serial.println(" sec");

  Blynk.virtualWrite(V0 + lane - 1, dist);      // V0-V3 for distances
  Blynk.virtualWrite(V4 + lane - 1, time);      // V4-V7 for times
}