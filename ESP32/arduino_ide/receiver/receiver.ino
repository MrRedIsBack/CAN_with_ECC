#define RX_PIN 4

volatile uint32_t edges = 0;
void IRAM_ATTR onEdge() { edges++; }

void setup() {
  Serial.begin(115200);
  delay(500);
  pinMode(RX_PIN, INPUT);
  attachInterrupt(digitalPinToInterrupt(RX_PIN), onEdge, CHANGE);
  Serial.println("edge counter on GPIO4");
}

void loop() {
  Serial.printf("edges=%lu  level=%d\n", (unsigned long)edges, digitalRead(RX_PIN));
  delay(1000);
}