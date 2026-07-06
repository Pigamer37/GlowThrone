int ledBright = 0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);

  pinMode(LED_BUILTIN, OUTPUT);

  // Initialize the GPIO pins as a inputs
  pinMode(A0, INPUT);
}

void loop() {
  if (ledBright > 0) {
    ledBright-=5;
  }
  if(ledBright<0) ledBright=0;
  analogWrite(LED_BUILTIN, ledBright);

  int piezo = analogRead(A0);
  Serial.print("Piezo:");Serial.println(piezo);
  ledBright = map(piezo, 0, 1023, 0, 255);
}
