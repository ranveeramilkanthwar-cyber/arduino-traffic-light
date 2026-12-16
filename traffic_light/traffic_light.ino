const uint8_t RED_PIN = 8;
const uint8_t YELLOW_PIN = 10;
const uint8_t GREEN_PIN = 12;

void setup()
{
  pinMode(RED_PIN, OUTPUT);
  pinMode(YELLOW_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);

  // Ensure all LEDs start OFF
  digitalWrite(RED_PIN, LOW);
  digitalWrite(YELLOW_PIN, LOW);
  digitalWrite(GREEN_PIN, LOW);

  Serial.begin(9600);
  Serial.println("Traffic Light Controller Ready");
}

void loop()
{
  // 1. Red light ON for 3 seconds
  Serial.println("State: RED");
  digitalWrite(RED_PIN, HIGH);
  delay(3000);

  // 2. Red + Yellow ON for 1 second (prepare to go)
  Serial.println("State: RED + YELLOW");
  digitalWrite(YELLOW_PIN, HIGH);
  delay(1000);

  // 3. Red and Yellow OFF, Green light ON for 3 seconds
  digitalWrite(RED_PIN, LOW);
  digitalWrite(YELLOW_PIN, LOW);
  Serial.println("State: GREEN");
  digitalWrite(GREEN_PIN, HIGH);
  delay(3000);

  // 4. Blink Green light 3 times before Yellow
  Serial.println("State: GREEN BLINK");
  for (int i = 0; i < 3; i++)
  {
    digitalWrite(GREEN_PIN, LOW);
    delay(500);
    digitalWrite(GREEN_PIN, HIGH);
    delay(500);
  }
  digitalWrite(GREEN_PIN, LOW);

  // 5. Yellow light ON for 1.5 seconds (warning before Red)
  Serial.println("State: YELLOW");
  digitalWrite(YELLOW_PIN, HIGH);
  delay(1500);
  digitalWrite(YELLOW_PIN, LOW);
}
