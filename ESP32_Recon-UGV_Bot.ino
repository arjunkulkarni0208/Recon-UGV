#include <esp_now.h>
#include <WiFi.h>
#include <math.h>

// --- HARDWARE FIX: Changed 34/35 to valid OUTPUT pins (26/27) ---
#define L1 26 
#define L2 27
#define PWM 32
#define R1 33
#define R2 25

typedef struct struct_message {
  float gyroX;
  float gyroY;
  float gyroZ;
} struct_message;

float x, y;
struct_message incomingData;

void OnDataRecv(const esp_now_recv_info_t *esp_now_info, const uint8_t *incomingDataPtr, int len) {
  memcpy(&incomingData, incomingDataPtr, sizeof(incomingData));
  
  if(fabsf(incomingData.gyroX) < 63.74) x = incomingData.gyroX;
  y = incomingData.gyroY;

  int turn_val = 4 * y;
  int forw_val = -4 * x;

  Serial.print("Forward: "); Serial.println(forw_val);
  Serial.print("Turn: "); Serial.println(turn_val);
  Serial.println("--------------------");

  // --- LOGIC FIX: Properly chained if/else if/else ---
  if (turn_val > 150) {
    right();
  } 
  else if (turn_val < -150) {
    left();
  } 
  else {
    // --- PWM FIX: Constrain maximum speed to 255 ---
    if (forw_val > 60) {
      forward(constrain(forw_val, 0, 255));
    } 
    else if (forw_val < -60) {
      backward(constrain(-forw_val, 0, 255));
    } 
    else {
      stop();
    }
  }
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);

  if(esp_now_init() != ESP_OK){
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  esp_now_register_recv_cb(OnDataRecv);
  Serial.println("ESP32 Ready to receive Gyro data...");

  // motor pins
  pinMode(L1, OUTPUT);
  pinMode(L2, OUTPUT);
  pinMode(R1, OUTPUT);
  pinMode(R2, OUTPUT);
  pinMode(PWM, OUTPUT);
  
  // Assuming pin 12 is for a second PWM channel if using L298N
  pinMode(12, OUTPUT); 
}

void loop() {
  // Empty, ESP-NOW runs in the background
}

void right(){
  digitalWrite(R1, HIGH);
  digitalWrite(R2, LOW);
  digitalWrite(L1, LOW);
  digitalWrite(L2, HIGH);
  analogWrite(PWM, 255);
}

void left(){
  digitalWrite(R1, LOW);
  digitalWrite(R2, HIGH);
  digitalWrite(L1, HIGH);
  digitalWrite(L2, LOW);
  analogWrite(PWM, 255);
}

void forward(int v){
  digitalWrite(R1, HIGH);
  digitalWrite(R2, LOW);
  digitalWrite(L1, HIGH);
  digitalWrite(L2, LOW);
  analogWrite(PWM, v);
}

void backward(int v){
  digitalWrite(R1, LOW);
  digitalWrite(R2, HIGH);
  digitalWrite(L1, LOW);
  digitalWrite(L2, HIGH);
  analogWrite(PWM, v);
}

void stop(){
  digitalWrite(R1, LOW);
  digitalWrite(R2, LOW);
  digitalWrite(L1, LOW);
  digitalWrite(L2, LOW);
  analogWrite(PWM, 0); // Changed from 255 to 0 to cut power completely
}