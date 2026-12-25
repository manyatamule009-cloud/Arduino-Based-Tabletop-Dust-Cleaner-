#define ENA 5
#define IN1 6
#define IN2 7
#define IN3 9
#define IN4 10
#define ENB 11

#define IR_SENSOR 2   // Single IR sensor D2 par

int motorSpeed = 100;     // Aage aur peeche dono ki same speed
int turnSpeed = 140;      // Turn lene ke liye speed (agar kam power lage toh 150-160 kar dena)

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(IR_SENSOR, INPUT);
  Serial.begin(9600);
}

void forward() {
  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward() {
  analogWrite(ENA, motorSpeed);   // Ab forward wali hi same speed
  analogWrite(ENB, motorSpeed);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void right() {
  analogWrite(ENA, turnSpeed);
  analogWrite(ENB, turnSpeed);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void stopCar() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void loop() {
  int irState = digitalRead(IR_SENSOR);

  if (irState == HIGH) {
    Serial.println("Edge mila! Peeche aur thoda turn...");
    stopCar();
    delay(200);

    backward();
    delay(600);

    right();
    delay(700);       // Turn kam kar diya (900 se 500)

    stopCar();
    delay(200);
  } else {
    forward();
  }
}