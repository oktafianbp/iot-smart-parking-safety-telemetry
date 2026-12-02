#define BLYNK_PRINT Serial

#define BLYNK_TEMPLATE_ID "YOUR_BLYNK_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Sistem Tertanam"
#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_AUTH_TOKEN"

#include <SoftwareSerial.h>
#include <BlynkSimpleEsp8266.h>
#include <ESP8266WiFi.h>

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";

BlynkTimer timer;

SoftwareSerial NodeMCU(14, 12);

int berhasil;
//Program Pengambilan Data dan Pengiriman Data ke Blynk
void sending() {
  if (NodeMCU.available() > 0) {
    berhasil = NodeMCU.parseInt();
    if (NodeMCU.read() == '\n') {
      Serial.println(berhasil);
      if (berhasil >= 1000 && berhasil <= 1999) {
        int kegelapan = berhasil;
        kegelapan = kegelapan - 1000;
        Serial.print("kegelapan : ");
        Serial.println(kegelapan);
        Blynk.virtualWrite(V0, kegelapan);
      }
      if (berhasil >= 200 && berhasil <= 299) {
        int suhu = berhasil;
        suhu = suhu - 200;
        Serial.print("suhu: ");
        Serial.println(suhu);
        Blynk.virtualWrite(V2, suhu);
      }
      if (berhasil >= 300 && berhasil <= 399) {
        int getaran = berhasil;
        getaran = getaran - 300;
        Serial.print("getaran: ");
        Serial.println(getaran);
        Blynk.virtualWrite(V3, getaran);
      }
      if (berhasil >= 2000) {
        int IRvalueA = berhasil;
        IRvalueA = IRvalueA - 2000;
        Serial.print("Jarak Analog : ");
        Serial.println(IRvalueA);
        Blynk.virtualWrite(V1, IRvalueA);
      }
    }
  }
}

void setup() {
  Serial.begin(115200);
  NodeMCU.begin(9600);

  pinMode(14, INPUT);
  pinMode(12, OUTPUT);

  Blynk.begin(auth, ssid, pass,"blynk.cloud", 80);
  timer.setInterval(1000L, sending);

}
void loop() {
  Blynk.run();
  timer.run();
  sending();
}
