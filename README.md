# # Akıllı İlaç Takip Kutusu 💊

Arduino tabanlı bu proje, ilaç saatlerini takip etmekte zorlanan kullanıcılar için geliştirilmiş akıllı bir ilaç kutusudur. Sistem, belirlenen saatlerde sesli ve görsel uyarı vererek kullanıcıyı bilgilendirir.

## 🚀 Özellikler
- RTC modülü ile gerçek zaman takibi
- Buzzer ile sesli alarm
- LED ile görsel uyarı
- Reed switch ile kutu açılma algılama
- 16x2 I2C LCD ekran desteği
- Çoklu ilaç saati desteği

## 🛠️ Kullanılan Teknolojiler
- Arduino Uno R3
- C++ (Arduino)
- DS3231 RTC
- LiquidCrystal_I2C
- RTClib

## ⚙️ Kurulum
1. Arduino IDE kur
2. `LiquidCrystal_I2C` ve `RTClib` kütüphanelerini yükle
3. Proje kodunu Arduino’ya yükle

```bash
git clone https://github.com/minaozekes/AkilliIlacTakipKutusu.git
