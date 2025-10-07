//code for Micro-controller and sensors to sense proximity of moving objects(Handy-Cap)
#include <FastLED.h>// library used to control the led ring
 
//Setup the variables for the HC-SR04 ultrasonic sensor
const int trigPin = 11;
const int echoPin = 12;

//Variables for Vibration motor
#define vibOutPin 7
#define vibOutPin1 8


// variables for the NeoPixel ring
#define NUM_LEDS 12 // The number of LEDs in the ring
#define DATA_PIN 6 // The pin NeoPixel's data line connected to
CRGB leds[NUM_LEDS]; // Define the array of leds
 
void setup() {
  // initialize serial communication:
  pinMode(vibOutPin,OUTPUT); 
  
  Serial.begin(9600);// initializing the serial communication 
  FastLED.addLeds<NEOPIXEL, DATA_PIN>(leds, NUM_LEDS);//code for the micro-controller to acknowledge the led ring
}
 
void loop()
{
  // establish variables for duration of the ping, 
  // and the distance result in inches and centimeters:
  long duration, inches, cm;
 
  // The sensor is triggered by a HIGH pulse of 10 or more microseconds.
  // Give a short LOW pulse beforehand to ensure a clean HIGH pulse:
  pinMode(trigPin, OUTPUT);
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
 
  // Read the signal from the sensor: a HIGH pulse whose
  // duration is the time (in microseconds) from the sending
  // of the ping to the reception of its echo off of an object.
  pinMode(echoPin, INPUT);
  duration = pulseIn(echoPin, HIGH);
 
  // convert the time into a distance
  inches = microsecondsToInches(duration);
  cm = microsecondsToCentimeters(duration);
  
  Serial.print(inches);
  Serial.print("in, ");
  Serial.print(cm);
  Serial.print("cm");
  Serial.println();
  
   if (cm <= 200)  {fill_solid( &(leds[0]), NUM_LEDS , CRGB::Red); 
     FastLED.show();
   digitalWrite(vibOutPin,HIGH);
   digitalWrite(vibOutPin1,HIGH);
  delay(100);
 
  digitalWrite(vibOutPin,LOW);
  delay(100);

  digitalWrite(vibOutPin,HIGH);
  digitalWrite(vibOutPin1,LOW);
  delay(1000);

  digitalWrite(vibOutPin,LOW);
  delay(1000);
}
  else if (cm <= 300 ) {fill_solid( &(leds[0]), NUM_LEDS , CRGB::Yellow);
     FastLED.show();
  }
  else if (cm <= 400 ) {fill_solid( &(leds[0]), NUM_LEDS , CRGB::Green);
     FastLED.show();
  }
  else if (cm >= 401 ) {fill_solid( &(leds[0]), NUM_LEDS , CRGB::Black);
     FastLED.show();
  }
  delay(100);
  
}

 
long microsecondsToInches(long microseconds)
{
  // According to Parallax's datasheet for the PING))), there are
  // 73.746 microseconds per inch (i.e. sound travels at 1130 feet per
  // second).  This gives the distance travelled by the ping, outbound
  // and return, so we divide by 2 to get the distance of the obstacle.
  // Source: http://www.parallax.com/dl/docs/prod/acc/28015-PING-v1.3.pdf
  return microseconds / 74 / 2;
}
 
long microsecondsToCentimeters(long microseconds)
{
  // The speed of sound is 340 m/s or 29 microseconds per centimeter.
  // The ping travels out and back, so to find the distance of the
  // object we take half of the distance travelled.
  return microseconds / 29 / 2;
}
