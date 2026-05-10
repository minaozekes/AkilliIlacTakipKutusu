#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <RTClib.h>

#define BUZZER_PIN   2
#define REED_PIN     4

LiquidCrystal_I2C lcd(0x27, 16, 2);
RTC_DS3231 rtc;

const int ALARM_SAYISI = 1;
int alarmSaatler[ALARM_SAYISI]   = {15};
int alarmDakikalar[ALARM_SAYISI] = {59};

const unsigned long BEKLEME_SURESI = 30000UL;
const int BEEEP_SURE   = 400;
const int BEEEP_ARALIK = 300;

bool alarmAktif        = false;
bool kutucAcildi       = false;
bool buzzerCalisiyor   = false;
int  aktifAlarmIndeks  = -1;
bool alarmCaldi[ALARM_SAYISI] = {false};

unsigned long alarmBaslangic = 0;
unsigned long sonBeeep       = 0;
bool buzzerDurumu            = false;

void setup() {
  Serial.begin(9600);

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  pinMode(REED_PIN, INPUT_PULLUP);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Ilac Kutusu");
  lcd.setCursor(0, 1);
  lcd.print("Baslatiliyor...");
  delay(2000);
  lcd.clear();

  if (!rtc.begin()) {
    lcd.setCursor(0, 0);
    lcd.print("RTC BULUNAMADI!");
    Serial.println("RTC bulunamadi!");
    while (1);
  }

  // BU SATIR KAPALI OLMALI - sadece ilk saat ayarinda ac, yukle, tekrar kapat
  //rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));

  Serial.println("Sistem hazir.");
}

void loop() {
  DateTime simdi = rtc.now();
  int saat   = simdi.hour();
  int dakika = simdi.minute();
  int saniye = simdi.second();

  // Serial Monitor'da saati goster (kontrol icin)
  static unsigned long sonYazma = 0;
  if (millis() - sonYazma >= 1000) {
    sonYazma = millis();
    Serial.print("RTC saati: ");
    Serial.print(saat); Serial.print(":");
    if (dakika < 10) Serial.print("0");
    Serial.print(dakika); Serial.print(":");
    if (saniye < 10) Serial.print("0");
    Serial.println(saniye);
  }

  if (saat == 0 && dakika == 0 && saniye < 2) {
    for (int i = 0; i < ALARM_SAYISI; i++) {
      alarmCaldi[i] = false;
    }
  }

  bool kutucAcik = (digitalRead(REED_PIN) == LOW);

  // saniye == 0 yerine dakika eslesmesi yeterli, 60 saniye pencere
  if (!alarmAktif) {
    for (int i = 0; i < ALARM_SAYISI; i++) {
      if (!alarmCaldi[i]
          && saat   == alarmSaatler[i]
          && dakika == alarmDakikalar[i]) {
        alarmAktif       = true;
        kutucAcildi      = false;
        aktifAlarmIndeks = i;
        alarmBaslangic   = millis();
        buzzerCalisiyor  = true;
        sonBeeep         = millis();
        buzzerDurumu     = false;
        Serial.print("ALARM TETIKLENDI -> ");
        Serial.print(alarmSaatler[i]);
        Serial.print(":");
        Serial.println(alarmDakikalar[i]);
        break;
      }
    }
  }

  if (alarmAktif) {

    if (kutucAcik && !kutucAcildi) {
      kutucAcildi = true;
    }

    if (kutucAcildi) {
      alarmKapat();
      alarmCaldi[aktifAlarmIndeks] = true;
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Ilac alindi!");
      lcd.setCursor(0, 1);
      lcd.print("Saglikli kalin!");
      delay(3000);
      return;
    }

    unsigned long gecen = millis() - alarmBaslangic;
    if (gecen >= BEKLEME_SURESI) {
      alarmKapat();
      alarmCaldi[aktifAlarmIndeks] = true;
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("ILAC ALMADINIZ!");
      lcd.setCursor(0, 1);
      lcd.print("Lutfen alin!");
      delay(5000);
      return;
    }

    if (buzzerCalisiyor) {
      unsigned long simdiMs = millis();
      int sure = buzzerDurumu ? BEEEP_SURE : BEEEP_ARALIK;
      if (simdiMs - sonBeeep >= (unsigned long)sure) {
        buzzerDurumu = !buzzerDurumu;
        digitalWrite(BUZZER_PIN, buzzerDurumu ? HIGH : LOW);
        sonBeeep = simdiMs;
      }
    }

    int kalanSaniye = (BEKLEME_SURESI - (millis() - alarmBaslangic)) / 1000;
    lcd.setCursor(0, 0);
    lcd.print("ILAC ZAMANI!    ");
    lcd.setCursor(0, 1);
    lcd.print("Kalan: ");
    if (kalanSaniye < 10) lcd.print("0");
    lcd.print(kalanSaniye);
    lcd.print("s    ");

  } else {
    lcdSaatGoster(saat, dakika, saniye);
  }

  delay(100);
}

void alarmKapat() {
  alarmAktif      = false;
  buzzerCalisiyor = false;
  digitalWrite(BUZZER_PIN, LOW);
  aktifAlarmIndeks = -1;
}

void lcdSaatGoster(int s, int d, int sn) {
  lcd.setCursor(0, 0);
  lcd.print("Saat: ");
  if (s  < 10) lcd.print("0"); lcd.print(s);  lcd.print(":");
  if (d  < 10) lcd.print("0"); lcd.print(d);  lcd.print(":");
  if (sn < 10) lcd.print("0"); lcd.print(sn);
  lcd.print("  ");

  lcd.setCursor(0, 1);
  int sonraki = sonrakiAlarm(s, d);
  if (sonraki >= 0) {
    lcd.print("Ilac: ");
    if (alarmSaatler[sonraki]   < 10) lcd.print("0");
    lcd.print(alarmSaatler[sonraki]);
    lcd.print(":");
    if (alarmDakikalar[sonraki] < 10) lcd.print("0");
    lcd.print(alarmDakikalar[sonraki]);
    lcd.print("       ");
  } else {
    lcd.print("Bugun tamam!    ");
  }
}

int sonrakiAlarm(int saat, int dakika) {
  for (int i = 0; i < ALARM_SAYISI; i++) {
    if (!alarmCaldi[i]) {
      if (alarmSaatler[i] > saat ||
         (alarmSaatler[i] == saat && alarmDakikalar[i] > dakika)) {
        return i;
      }
    }
  }
  return -1;
}