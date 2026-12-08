#include <M5Unified.h>
#include <esp_now.h>
#include <WiFi.h>

// REPLACE WITH YOUR ESP32-CAM MAC ADDRESS
uint8_t broadcastAddress[] = {0x68, 0x09, 0x47, 0x5E, 0xCB, 0xEC};

typedef struct struct_message {
  float gyroX; // Sending Pitch
  float gyroY; // Sending Roll
  float gyroZ; // Sending Yaw (Always 0, no compass on board)
} struct_message;

struct_message gyroData;
esp_now_peer_info_t peerInfo;

// --- DOT VISUAL CONFIG ---
float alpha = 0.2; 
float smoothedTilt = 0;
int lmax = -32767;
int rmax = 28000;
int oldCursorX = 120; 

void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  // Callback logic
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    
    M5.Display.setRotation(3); // Landscape mode
    M5.Display.setBrightness(100);
    M5.Display.fillScreen(BLACK);
    
    WiFi.mode(WIFI_STA);
    if (esp_now_init() != ESP_OK) {
        M5.Display.println("ESP-NOW Init Failed");
        return;
    }
    
    // Core v3.x Callback format
    esp_now_register_send_cb((esp_now_send_cb_t)OnDataSent);
    
    memcpy(peerInfo.peer_addr, broadcastAddress, 6);
    peerInfo.channel = 0;  
    peerInfo.encrypt = false;
    esp_now_add_peer(&peerInfo);
}

void loop() {
    M5.update(); 
    
    // --- 1. POWER BUTTON OFF LOGIC ---
    if (M5.BtnPWR.pressedFor(1500)) {
        M5.Display.fillScreen(RED);
        M5.Display.setCursor(10, 10);
        M5.Display.setTextColor(WHITE);
        M5.Display.setTextSize(2);
        M5.Display.print("POWERING OFF");
        delay(1000);
        M5.Power.powerOff(); 
    }

    // --- 2. GET ACCELEROMETER DATA ---
    float accX, accY, accZ;
    M5.Imu.getAccel(&accX, &accY, &accZ); 

    // --- 3. CALCULATE PITCH AND ROLL (Degrees) ---
    // Convert gravity vectors into angles (-90 to +90 degrees)
    float pitch = atan2(accY, accZ) * 57.29577951; 
    float roll = atan2(-accX, sqrt(accY * accY + accZ * accZ)) * 57.29577951;
    float yaw = 0; // No magnetometer, so yaw is set to 0

    // --- 4. SEND ESP-NOW DATA ---
    
    gyroData.gyroX = pitch;
    gyroData.gyroY = roll;
    gyroData.gyroZ = yaw;
    esp_now_send(broadcastAddress, (uint8_t *) &gyroData, sizeof(gyroData));

    // --- 5. CALCULATE DOT POSITION ---
    // Using 'roll' for steering in landscape mode. 
    // If the dot moves the wrong axis, change 'roll' to 'pitch' here.
    smoothedTilt = (alpha * roll) + ((1.0 - alpha) * smoothedTilt);
    
    // Map the tilt degrees (-90 to +90) to your steering values
    int steerValue = map(smoothedTilt, -90, 90, rmax, lmax);
    steerValue = constrain(steerValue, lmax, rmax);
    
    int cursorX = map(steerValue, lmax, rmax, 230, 10);

    // --- 6. DRAW VISUALS ---
    static unsigned long lastDraw = 0;
    if (millis() - lastDraw > 50) { 
        lastDraw = millis();
        
        if (oldCursorX != cursorX) {
            M5.Display.fillCircle(oldCursorX, 67, 10, BLACK);
        }
        
        M5.Display.fillCircle(cursorX, 67, 10, GREEN);
        oldCursorX = cursorX;
        
        M5.Display.fillRect(0, 0, 120, 20, BLACK); 
        M5.Display.setCursor(5, 5);
        M5.Display.setTextSize(1);
        M5.Display.setTextColor(WHITE);
        M5.Display.printf("Angle: %.1f", smoothedTilt);
    }
    
    delay(10); 
}