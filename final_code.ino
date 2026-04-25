// Flow Sensor YF-S401 with Arduino
// Measures Flow Rate (L/min) and Total Volume (Liters)

volatile int pulseCount;  

// Pin where sensor is connected
const int flowPin = 2;  

// Calibration factor (pulses per liter)
// For YF-S401 datasheet: ~7.5 pulses per second per L/min
float calibrationFactor = 7.5;

float flowRate;
unsigned int flowMilliLitres;
unsigned long totalMilliLitres;
unsigned long oldTime;

void pulseCounter() {
  // Increment the pulse count
  pulseCount++;
}

void setup() {
  Serial.begin(9600);
  
  pinMode(flowPin, INPUT_PULLUP);
  pulseCount = 0;
  flowRate = 0.0;
  flowMilliLitres = 0;
  totalMilliLitres = 0;
  oldTime = 0;

  // Attach interrupt for pin 2 (interrupt 0 on UNO)
  attachInterrupt(digitalPinToInterrupt(flowPin), pulseCounter, FALLING);
}

void loop() {
  // Every second, calculate flow rate and volume
  if ((millis() - oldTime) > 1000) {   
    detachInterrupt(digitalPinToInterrupt(flowPin));

    // Flow rate in L/min
    flowRate = ((1000.0 / (millis() - oldTime)) * pulseCount) / calibrationFactor;

    oldTime = millis();
    pulseCount = 0;

    // Convert to mL
    flowMilliLitres = (flowRate / 60) * 1000;  // per second
    totalMilliLitres += flowMilliLitres;

    // Display on Serial Monitor
    Serial.print("Flow rate: ");
    Serial.print(flowRate);
    Serial.print(" L/min\t");

    Serial.print("Current Flow: ");
    Serial.print(flowMilliLitres);
    Serial.print(" mL/s\t");

    Serial.print("Total: ");
    Serial.print(totalMilliLitres);
    Serial.println(" mL");

    attachInterrupt(digitalPinToInterrupt(flowPin), pulseCounter, FALLING);
  }
}


