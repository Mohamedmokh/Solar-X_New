#include <Servo.h> //  library

Servo motor;

int servoPin = 6;
int ledPin = 7;
int buttonPin = 2;
int lightPin = A0;

int lightLimit = 500; // the lumination limit

int angle = 0; // the current angle of the servo motor
int direction = 1; // either up (towards angle = 0) or down (towards angle = 180)
int speedServo = 30;

int ledCounter = 0; // defines the blinking rate
bool ledState = LOW; // saves the led state we are writing to the led

bool stopped = false; // this boolian variable checks if the button was pressed or lumination is not ok
int lastButton = HIGH; // remebers the last state of the button to check if it changed state to know if it was actually pressed

void setup() { // this defines the initial state of the circuit
  motor.attach(servoPin); 

  pinMode(ledPin, OUTPUT); 
  pinMode(buttonPin, INPUT_PULLUP);

  motor.write(0);
  digitalWrite(ledPin, LOW);
}

void loop() {
  int button = digitalRead(buttonPin);

  if (lastButton == HIGH && button == LOW) { //if button was pressed
    stopped = !stopped; // change state

    if (stopped == false) {
      digitalWrite(ledPin, LOW); //if it actually pressed then turn off the led

      while (angle > 0) { // start decreasing the angle till zero
        angle--;
        motor.write(angle);
        delay(speedServo);
      }

      direction = 1; // the direction becomes toward positive angles (down in my simulation)
    }

    delay(300);
  }

  lastButton = button; // save the last state of the button

  if (stopped == true) { // if it was stopped then we turn off the led
    digitalWrite(ledPin, LOW);
    return;
  }

  int lightValue = analogRead(lightPin); // read the light lumination

  if (lightValue > lightLimit) { // if the lumination was ok
    angle = angle + direction; // turn towards the current direction

    if (angle >= 180) { // if we reached the bottom (angle 180) then we switch the direction up
      angle = 180;
      direction = -1;
    }

    if (angle <= 0) { // if we reached the top (angle 0) then we switch direction down
      angle = 0;
      direction = 1;
    }

    motor.write(angle); // turn to the new angle value

    ledCounter++;

    if (ledCounter >= 6) { // this threshold defines how much the light blinks 
      ledCounter = 0;
      ledState = !ledState; // if was turned on then turn it off and the opposite
      digitalWrite(ledPin, ledState);
    }

    delay(speedServo);
  } 
  else { // if the lumination wasnt ok
    digitalWrite(ledPin, LOW); // turn off the led
    ledState = LOW;
    ledCounter = 0;

    if (angle > 0) { // come back to angle = 0 (top)
      angle--;
      motor.write(angle);
      delay(speedServo);
    }
  }
}