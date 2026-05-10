#include <Wire.h>

void setup() {
  Serial.begin(9600);
  Wire.begin();
  Serial.println("I2C Tarama basliyor...");
  
  for (byte adres = 1; adres < 127; adres++) {
    Wire.beginTransmission(adres);
    byte hata = Wire.endTransmission();
    if (hata == 0) {
      Serial.print("Cihaz bulundu! Adres: 0x");
      if (adres < 16) Serial.print("0");
      Serial.println(adres, HEX);
    }
  }
  Serial.println("Tarama bitti.");
}

void loop() {}