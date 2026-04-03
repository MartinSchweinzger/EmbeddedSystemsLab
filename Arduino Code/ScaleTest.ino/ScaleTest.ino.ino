#include "HX711.h"

// Rear Cell
const int LOADCELL_DOUT_PIN_REAR = 2;
const int LOADCELL_SCK_PIN_REAR = 3;
const double CAL_REAR = 995.84535488;

//Front Cell
const int LOADCELL_DOUT_PIN_FRONT= 4;
const int LOADCELL_SCK_PIN_FRONT = 5;
const double CAL_FRONT = 1046.04731679;

HX711 scale_rear;
HX711 scale_front;

void setup() {
  Serial.begin(9600);
  scale_rear.begin(LOADCELL_DOUT_PIN_REAR, LOADCELL_SCK_PIN_REAR);
  scale_front.begin(LOADCELL_DOUT_PIN_FRONT, LOADCELL_SCK_PIN_FRONT);

  while(!scale_rear.is_ready());
  scale_rear.set_scale();  
  scale_rear.tare();
  Serial.println("Rear Cell Tared");

  while(!scale_front.is_ready());
  scale_front.set_scale();  
  scale_front.tare();
  Serial.println("Front Cell Tared");
}

void loop() {

  if (scale_rear.is_ready()) {
      
    long reading = scale_rear.get_units(10)/CAL_REAR;
    Serial.print("Rear Weight (g): ");
    Serial.println(reading);
  } 
  else {
    Serial.println("Rear HX711 not found.");
  }
  if (scale_front.is_ready()) {
    scale_front.set_scale();    
    long reading = scale_front.get_units(10)/CAL_FRONT;
    Serial.print("Front Weight (g): ");
    Serial.println(reading);
  } 
  else {
    Serial.println("Front HX711 not found.");
  }


  delay(1000);
}

//calibration factor will be the (reading)/(known weight)