const int MOT_L = 10;
const int MOT_R = 9;
const int MOT_EN = 12;


void setup() {
  Serial.begin(9600);
  pinMode(MOT_L, OUTPUT);
  pinMode(MOT_R, OUTPUT);
  pinMode(MOT_EN, OUTPUT);
}

void loop() {
  setPump(255);
  delay(2000);
  offPump();
  while(true);
}



void setPump(byte pwm) {
  Serial.print("setting Motor ");
  Serial.print(pwm);
  Serial.println(" ...");
  digitalWrite(MOT_EN, HIGH);
  digitalWrite(MOT_R, LOW);
  analogWrite(MOT_L, pwm);
}

void offPump() {
  Serial.println("Motor off");
  digitalWrite(MOT_EN, LOW);
  digitalWrite(MOT_R, LOW);
  digitalWrite(MOT_L, LOW);
}