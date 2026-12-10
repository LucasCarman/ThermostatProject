#include <Arduino.h>
#include <Adafruit_AHTX0.h>
#include <ESP32Encoder.h>

Adafruit_AHTX0 aht;

#define COLD_OUT 18
#define HOT_OUT 19
#define FAN_OUT 23

const int PIN_CLK = 25;
const int PIN_DT  = 26;
const int PIN_SW  = 27;

int targetTemp = 25; // Default target temperature
ESP32Encoder encoder;

// Menu Configuration
const char* menuItems[] = {
  "1. Set Target Temp",
  "2. Fan Mode: AUTO",
  "3. System Info",
  "4. Exit Menu"
};

const int MENU_COUNT = sizeof(menuItems) / sizeof(menuItems[0]);

int currentMenuIndex = 0;
long lastEncoderPos = 0;
unsigned long lastButtonPress = 0;

void printMenu() {
  Serial.println("\n--- MENU ---");
  for (int i = 0; i < MENU_COUNT; i++) {
    if (i == currentMenuIndex) {
      Serial.print(" > "); // Highlight selected row
    } else {
      Serial.print("   ");
    }
    Serial.println(menuItems[i]);
  }
}

void executeSelection(int index) {
  Serial.print("\n[SELECTED]: ");
  Serial.println(menuItems[index]);
  // Add your custom logic or sub-menu state changes here
  while (digitalRead(PIN_SW) == LOW) {
    // Wait for button release to avoid multiple triggers
    delay(10);
  }
}



void setup() {
  Serial.begin(115200);
  Serial.println("Adafruit AHT10/AHT20 demo!");

  if (!aht.begin()) {
    Serial.println("Could not find AHT? Check wiring");
    while (1)
      delay(10);
  }
  Serial.println("AHT10 or AHT20 found");

  pinMode(COLD_OUT, OUTPUT);
  pinMode(HOT_OUT, OUTPUT);
  pinMode(FAN_OUT, OUTPUT);

    // Enable internal pull-ups and attach encoder
  ESP32Encoder::useInternalWeakPullResistors = puType::up;
  encoder.attachHalfQuad(PIN_DT, PIN_CLK);
  encoder.setCount(0);

  // Configure push button
  pinMode(PIN_SW, INPUT_PULLUP);

  printMenu();
}

void loop() {
  sensors_event_t humidity, temp;
  aht.getEvent(&humidity,
               &temp); // populate temp and humidity objects with fresh data
    digitalWrite(COLD_OUT, LOW);
    digitalWrite(HOT_OUT, LOW);
    digitalWrite(FAN_OUT, LOW);
  //Serial.print("Humidity: ");
  //Serial.print(humidity.relative_humidity);
  //Serial.println("% rH");
    if (temp.temperature > 30) {
    digitalWrite(COLD_OUT, HIGH);
    //Serial.print("Cooling down, temperature is: ");
    //Serial.println(temp.temperature);
    }
    if (temp.temperature < 20) {
    digitalWrite(HOT_OUT, HIGH);
    //Serial.print("Heating up, temperature is: ");
    //Serial.println(temp.temperature);
    }
    if (temp.temperature >= 20 && temp.temperature <= 30) {
    digitalWrite(FAN_OUT, HIGH);
    //Serial.print("Maintaining temperature, temperature is: ");
    //Serial.println(temp.temperature);
    }
  //delay(2000);
  
  // 1. Check Rotation (divide by 2 because most encoders produce 2 counts per detent/click)
  long newPos = encoder.getCount() / 2;
  
  if (newPos != lastEncoderPos) {
    int direction = (newPos > lastEncoderPos) ? 1 : -1;
    lastEncoderPos = newPos;

    // Update menu index with wrap-around
    currentMenuIndex = (currentMenuIndex + direction + MENU_COUNT) % MENU_COUNT;
    printMenu();
  }

  // 2. Check Button Press (Active LOW + 250ms debounce)
  if (digitalRead(PIN_SW) == LOW) {
    if (millis() - lastButtonPress > 250) {
      lastButtonPress = millis();
      executeSelection(currentMenuIndex);
    }
  }
}

