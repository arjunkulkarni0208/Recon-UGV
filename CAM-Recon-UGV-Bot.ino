// HC-SR501 PIR Motion Sensor Basic Implementation

const int PIR_PIN = 2;    // HC-SR501 Output pin connected to Arduino D2
const int LED_PIN = 13;   // Using the on-board built-in LED

int current_state = LOW;  // Current read state of the sensor
int previous_state = LOW; // Previous state to track state changes

void setup() {
  pinMode(PIR_PIN, INPUT);    // Set the PIR pin as an INPUT
  pinMode(LED_PIN, OUTPUT);   // Set the LED pin as an OUTPUT
  
  Serial.begin(9600);         // Initialize serial communication
  
  // The sensor needs 30-60 seconds to adapt to ambient IR conditions
  Serial.println("Warming up PIR sensor... please wait.");
  delay(30000);               // 30-second delay for calibration
  Serial.println("PIR sensor is READY!");
}

void loop() {
  current_state = digitalRead(PIR_PIN); // Read the sensor's current voltage level

  if (current_state == HIGH) { 
    digitalWrite(LED_PIN, HIGH);  // Turn the built-in LED ON
    
    // Only print once when motion transitions from LOW to HIGH
    if (previous_state == LOW) {
      Serial.println("Motion detected!");
      previous_state = HIGH;      // Update previous state tracker
    }
  } 
  else {
    digitalWrite(LED_PIN, LOW);   // Turn the built-in LED OFF
    
    // Only print once when motion stops
    if (previous_state == HIGH) {
      Serial.println("Motion stopped.");
      previous_state = LOW;       // Update previous state tracker
    }
  }
  
  delay(100); // Small delay to avoid overloading the serial interface
}
