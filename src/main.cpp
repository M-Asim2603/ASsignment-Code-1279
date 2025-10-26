
// Task 2 code hai 
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define BTN 27
#define LEDPIN 18
#define BUZZER 2

// OLED Pins define karta hoon
#define SDA_PIN 21
#define SCL_PIN 22

Adafruit_SSD1306 oled(128, 64, &Wire, -1);

void showSimple(String s) {
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setCursor(0,0);
  oled.println(s);
  oled.display();
}

void setup() {
  pinMode(BTN, INPUT_PULLUP);
  pinMode(LEDPIN, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  
  // OLED start karte waqt SDA, SCL pins specify karta hoon
  Wire.begin(SDA_PIN, SCL_PIN);
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  showSimple("Ready: Press button");
}

void loop() {
  if (digitalRead(BTN) == LOW) {
    delay(30); // debounce
    if (digitalRead(BTN) != LOW) return;

    // Long press check using delay
    delay(500); // Wait for 0.5 seconds
    
    if (digitalRead(BTN) == LOW) {
      // Long press - Buzzer ON
      showSimple("Long press -> BUZZER");
      digitalWrite(BUZZER, HIGH);
      delay(700);
      digitalWrite(BUZZER, LOW);
      
      // Wait for button release
      while (digitalRead(BTN) == LOW) {
        delay(10);
      }
    } else {
      // Short press - LED toggle
      if (digitalRead(LEDPIN) == LOW) {
        digitalWrite(LEDPIN, HIGH);
        showSimple("Short press -> LED ON");
      } else {
        digitalWrite(LEDPIN, LOW);
        showSimple("Short press -> LED OFF");
      }
    }
    
    delay(300);
    showSimple("Ready: Press button");
  }
  delay(10);
}