 // pin connect to pushbutton
const int BTN_PIN = 2; 
// pin connect to slideswitch
const int SW_PIN = 3; 
// pin connect to LED
const int LED_PIN = 13; 

// when button is press which change inside ISR
volatile bool buttonPressed = false; 

// LED state which is ON if true and false is OFF
bool LED_STATE = false;

// interrupt service routine
// run when the button pin detect is Falling
void buttonISR() {
  buttonPressed = true;
}

void setup() {
  
  //Configure button pin as input with pull-up resistor
  pinMode(BTN_PIN, INPUT_PULLUP);
  
  //Configure switch pin as input with pull-up resistor
  pinMode(SW_PIN, INPUT_PULLUP);
  
  //Configure LED pin as output
  pinMode(LED_PIN, OUTPUT);
  
  Serial.begin(9600);

  // attach interrupt to button pin
  attachInterrupt(digitalPinToInterrupt(BTN_PIN), buttonISR, FALLING);
}

void loop() {
  //switch ON if LOW
  bool switchOn = (digitalRead(SW_PIN) == LOW); 
  if (buttonPressed) {
     //clear the flag
    buttonPressed = false;

    if (switchOn) {
      LED_STATE= !LED_STATE;
      digitalWrite(LED_PIN, LED_STATE ? HIGH : LOW);

      Serial.print("Button pressed and switch ON. LED is now ");
      Serial.println(LED_STATE ? "ON" : "OFF");
    } else {
      Serial.println("Button pressed but switch is OFF. No change.");
    }
  }

  delay(50);
}