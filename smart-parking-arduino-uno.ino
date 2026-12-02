#include <SoftwareSerial.h>
#include "DHT.h"

#define DHTPIN 6
#define DHTTYPE DHT22
#define sensor1 14
#define getar 7
#define ledgetar 11
#define led 10
#define led2 9
#define led3 8
#define buzer 12

const int pinIRd = 6;
const int pinIRa = A1;

int kegelapan;
float suhu;
int kelembaban;
int getaran;
int IRvalueA = 0;

int kirim_kegelapan;
int kirim_getaran;
int kirim_suhu;
int kirim_jarak;

SoftwareSerial ArduinoUno(3, 2);
DHT dht(DHTPIN, DHTTYPE);
void setup() {
  Serial.begin(9600);
  ArduinoUno.begin(9600);

  pinMode(getar, INPUT);
  pinMode(pinIRd, INPUT);
  pinMode(pinIRa, INPUT);
  pinMode(ledgetar, OUTPUT);
  pinMode(buzer, OUTPUT);
  pinMode(led, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);

  digitalWrite(ledgetar, LOW);
  digitalWrite(buzer, LOW);
  digitalWrite(led, LOW);
  digitalWrite(led2, LOW);
  digitalWrite(led3, LOW);
  dht.begin();
}
void loop() {
  int kegelapan = analogRead(sensor1);
  Serial.print("Kegelapan :");
  Serial.println(kegelapan);

  if (kegelapan >=600){
    digitalWrite(led2, HIGH);
  }else{
    digitalWrite(led2, LOW);
  }
  kirim_kegelapan = kegelapan +1000;
  ArduinoUno.print(kirim_kegelapan);
  ArduinoUno.println("\n");

  //DHT22
  suhu = dht.readTemperature();
  kelembaban = dht.readHumidity();
  Serial.print("Temperature : ");
  Serial.println(suhu);
  Serial.print("Kelembaban : ");
  Serial.println(kelembaban);
  
  if(suhu >= 32){ // NOTE: presentation slide states ">35°C" for fire warning - actual firmware threshold is 32°C. Verify which is correct before publishing.
    digitalWrite(led3, HIGH);
    
  }else{
    digitalWrite(led3, LOW);
  }
  kirim_suhu = suhu +200;
  ArduinoUno.print(kirim_suhu);
  ArduinoUno.println("\n");


  int getaran = digitalRead(getar);         
  if (getaran == 1) {
    digitalWrite(ledgetar, HIGH);
    digitalWrite(buzer, HIGH);
    delay(1000);         
  }else{
    digitalWrite(ledgetar,LOW);
    digitalWrite(buzer, LOW);         
  }
  kirim_getaran = getaran + 300;
  ArduinoUno.print(kirim_getaran);
  ArduinoUno.println("\n");


  IRvalueA = analogRead(pinIRa);
  if (IRvalueA <= 850) {
    digitalWrite(led, HIGH);
    
  }
  else {
    digitalWrite(led, LOW);
    digitalWrite(buzer, LOW);
}
  kirim_jarak = IRvalueA + 2000;
  ArduinoUno.print(kirim_jarak);
  ArduinoUno.println("\n");

Serial.print("Analog Reading Jarak=");
Serial.println(IRvalueA);
delay(1000);
}
