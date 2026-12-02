const int voltagePin = A0;
const int currentPin = A1;
const int indicatorPin = LED_BUILTIN;
const bool TEST_MODE = true;

const float ADC_REFERENCE = 5.0;
const float VOLTAGE_RATIO = 2.0;
const float CURRENT_ZERO = 2.5;
const float CURRENT_SENSITIVITY = 0.185;

bool running = false;
bool automaticMode = true;
unsigned long lastReading = 0;
String command = "";

void setup() {
  Serial.begin(115200);
  pinMode(indicatorPin, OUTPUT);
  digitalWrite(indicatorPin, LOW);
}

void handleCommand(String value) {
  value.trim();
  if (value == "START") running = true;
  else if (value == "STOP") running = false;
  else if (value == "MODE:AUTOMATIC") automaticMode = true;
  else if (value == "MODE:MANUAL") automaticMode = false;
  digitalWrite(indicatorPin, running ? HIGH : LOW);
}

float readADC(int pin) {
  long sum = 0;
  for (int i = 0; i < 20; i++) sum += analogRead(pin);
  return (sum / 20.0) * ADC_REFERENCE / 1023.0;
}

void sendReading() {
  float voltage;
  float current;
  if (TEST_MODE) {
    voltage = readADC(voltagePin) / ADC_REFERENCE * 6.0;
    current = running ? readADC(currentPin) / ADC_REFERENCE * 0.5 : 0.0;
  } else {
    voltage = readADC(voltagePin) * VOLTAGE_RATIO;
    current = max(0.0f, (readADC(currentPin) - CURRENT_ZERO) / CURRENT_SENSITIVITY);
  }

  Serial.print("{\"voltage\":");
  Serial.print(voltage, 3);
  Serial.print(",\"current\":");
  Serial.print(current, 3);
  Serial.print(",\"running\":");
  Serial.print(running ? "true" : "false");
  Serial.print(",\"mode\":\"");
  Serial.print(automaticMode ? "automatic" : "manual");
  Serial.println("\"}");
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n') {
      handleCommand(command);
      command = "";
    } else if (c != '\r' && command.length() < 80) {
      command += c;
    }
  }
  if (millis() - lastReading >= 1000) {
    lastReading = millis();
    sendReading();
  }
}
