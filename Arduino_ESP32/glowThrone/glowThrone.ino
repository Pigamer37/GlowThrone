/* Arduino Mega has 6 external interrupt pins: 2, 3, 18, 19, 20, 21
* pins 20 & 21 are not available to use for interrupts while they are used for 
* I2C communication; they also have external pull-ups that cannot be disabled
*/

#define TOM_1_INT_PIN 20  // Select the interrupt pins for each drum
#define TOM_2_INT_PIN 18
#define TOM_3_INT_PIN 19
#define SNARE_INT_PIN 2
#define BASS_INT_PIN 3

#define TOM_1_PIN 56  // Select the LED pins for each drum
#define TOM_2_PIN 57
#define TOM_3_PIN 58
#define SNARE_PIN 59
#define BASS_PIN 60

#define GLOW_POT_PIN 54 // Potentiometer pin for brightness control (A0)
#define DURATION_POT_PIN 55 // Potentiometer pin for duration control (A1)

#define ACTIVATION 10

// use volatile for variables that are accessed from inside and outside ISR
volatile unsigned int tom1Activation=0;
volatile unsigned int tom2Activation=0;
volatile unsigned int tom3Activation=0;
volatile unsigned int snareActivation=0;
volatile unsigned int bassActivation=0;

int brightnessValue = 0;
int durationValue = 0;
/* When using an ESP32, use IRAM_ATTR to place the ISR in the internal RAM
* for faster execution like this: https://esp32.com/viewtopic.php?t=4978
* void IRAM_ATTR handleTom1Hit(); */
void handleTom1Hit();
void handleTom2Hit();
void handleTom3Hit();
void handleSnareHit();
void handleBassHit();

void setup() {
  Serial.begin(9600);
  //Use the built in LED
  pinMode(LED_BUILTIN, OUTPUT);

  // Initialize the GPIO pins as a inputs
  pinMode(TOM_1_INT_PIN, INPUT);
  pinMode(TOM_2_INT_PIN, INPUT);
  pinMode(TOM_3_INT_PIN, INPUT);
  pinMode(SNARE_INT_PIN, INPUT);
  pinMode(BASS_INT_PIN, INPUT);

  pinMode(TOM_1_PIN, OUTPUT);
  pinMode(TOM_2_PIN, OUTPUT);
  pinMode(TOM_3_PIN, OUTPUT);
  pinMode(SNARE_PIN, OUTPUT);
  pinMode(BASS_PIN, OUTPUT);

  pinMode(GLOW_POT_PIN, INPUT);
  pinMode(DURATION_POT_PIN, INPUT);

  // Attach interrupt to the GPIO pin
  attachInterrupt(digitalPinToInterrupt(TOM_1_INT_PIN), handleTom1Hit, RISING);
  attachInterrupt(digitalPinToInterrupt(TOM_2_INT_PIN), handleTom2Hit, RISING);
  attachInterrupt(digitalPinToInterrupt(TOM_3_INT_PIN), handleTom3Hit, RISING);
  attachInterrupt(digitalPinToInterrupt(SNARE_INT_PIN), handleSnareHit, RISING);
  attachInterrupt(digitalPinToInterrupt(BASS_INT_PIN), handleBassHit, RISING);
}

void loop() {
  // Keep reducing the LED intensity until it reaches 0
  if (tom1Activation > 0) {
    tom1Activation--;
  }
  if (tom2Activation > 0) {
    tom2Activation--;
  }
  if (tom3Activation > 0) {
    tom3Activation--;
  }
  if (snareActivation > 0) {
    snareActivation--;
  }
  if (bassActivation > 0) {
    bassActivation--;
  }
  // PWM output to the LEDs, mapping the activation value to a range of 0-255 for analogWrite
  /* It may be better to use a dedicated library for controlling the LEDs, like FastLED or
  * NeoPixel: https://newbiely.com/tutorials/arduino-mega/arduino-mega-ws2812b-led-strip */
  analogWrite(TOM_1_PIN, map(tom1Activation, 0, brightnessValue, 0, 255));
  analogWrite(TOM_2_PIN, map(tom2Activation, 0, brightnessValue, 0, 255));
  analogWrite(TOM_3_PIN, map(tom3Activation, 0, brightnessValue, 0, 255));
  analogWrite(SNARE_PIN, map(snareActivation, 0, brightnessValue, 0, 255));
  analogWrite(BASS_PIN, map(bassActivation, 0, brightnessValue, 0, 255));
  Serial.print("Piezo:");Serial.print(analogRead(TOM_1_INT_PIN));

  // Other code here, like handling the potentiometer for brightness control, etc.
  // Read the potentiometer value for brightness control
  brightnessValue = map(analogRead(GLOW_POT_PIN), 0, 1023, 0, ACTIVATION);
  /* Read the potentiometer value for duration control (does nothing yet, 
  * but we can use it to adjust how quickly the LEDs fade out) */
  durationValue = analogRead(DURATION_POT_PIN);
}

// Interrupt Service Routine (ISR)
void IRAM_ATTR handleTom1Hit() {
  tom1Activation = brightnessValue;
}
// We may need to use the same ISR for the two aerial toms because of the pullup on pin 20
void IRAM_ATTR handleTom2Hit() {
  tom2Activation = brightnessValue;
}
void IRAM_ATTR handleTom3Hit() {
  tom3Activation = brightnessValue;
}
void IRAM_ATTR handleSnareHit() {
  snareActivation = brightnessValue;
}
void IRAM_ATTR handleBassHit() {
  bassActivation = brightnessValue;
}