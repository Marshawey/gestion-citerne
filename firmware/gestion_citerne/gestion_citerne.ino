// Gestion citerne - ESP32-S3
// Programme ecrit par Claude (Anthropic).

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const uint8_t PIN_N1     = 2;
const uint8_t PIN_N2     = 41;
const uint8_t PIN_N3     = 40;
const uint8_t PIN_P1     = 1;
const uint8_t PIN_P2     = 42;
const uint8_t PIN_ALARME = 5;
const uint8_t PIN_SDA    = 8;
const uint8_t PIN_SCL    = 9;

const uint8_t LCD_ADRESSE = 0x27;
const unsigned long PERIODE_LECTURE_MS = 50;
const unsigned int  FREQUENCE_BUZZER_HZ = 2000;
const unsigned long PERIODE_ALARME_MS  = 200;
const unsigned long PERIODE_CLIGNOT_MS = 600;

enum EtatCiterne { NIVEAU_0, NIVEAU_1, NIVEAU_2, NIVEAU_CRITIQUE, ERREUR_NIVEAU };

LiquidCrystal_I2C lcd(LCD_ADRESSE, 20, 4);

bool n1 = false, n2 = false, n3 = false;
EtatCiterne etat = NIVEAU_0;
bool premierAffichage = true;
bool pompe1 = false, pompe2 = false, alarme = false;
bool alarmeActive = false;
unsigned long derniereLecture = 0;

bool seuilAtteint(uint8_t broche) {
  return digitalRead(broche) == LOW;
}

const char* texteOnOff(bool v) { return v ? "ON" : "OFF"; }

const char* texteEtat(EtatCiterne e) {
  switch (e) {
    case NIVEAU_0:        return "Niveau 0 (bas)";
    case NIVEAU_1:        return "Niveau 1";
    case NIVEAU_2:        return "Niveau 2";
    case NIVEAU_CRITIQUE: return "Niveau critique";
    default:              return "ERREUR NIVEAU";
  }
}

EtatCiterne determinerEtat(bool a, bool b, bool c) {
  if (!a && !b && !c) return NIVEAU_0;
  if ( a && !b && !c) return NIVEAU_1;
  if ( a &&  b && !c) return NIVEAU_2;
  if ( a &&  b &&  c) return NIVEAU_CRITIQUE;
  return ERREUR_NIVEAU;
}

void calculerSorties(EtatCiterne e) {
  switch (e) {
    case NIVEAU_0:        pompe1 = false; pompe2 = false; alarme = false; break;
    case NIVEAU_1:        pompe1 = true;  pompe2 = false; alarme = false; break;
    case NIVEAU_2:        pompe1 = true;  pompe2 = true;  alarme = false; break;
    case NIVEAU_CRITIQUE:
      pompe1 = true; pompe2 = true;
      alarme = (millis() / PERIODE_ALARME_MS) % 2;
      break;
    case ERREUR_NIVEAU:
      pompe1 = true; pompe2 = true;
      alarme = (millis() / PERIODE_CLIGNOT_MS) % 2;
      break;
  }
}

void appliquerSorties() {
  digitalWrite(PIN_P1,     pompe1 ? HIGH : LOW);
  digitalWrite(PIN_P2,     pompe2 ? HIGH : LOW);
  if (alarme != alarmeActive) {
    if (alarme) {
      tone(PIN_ALARME, FREQUENCE_BUZZER_HZ);
    } else {
      noTone(PIN_ALARME);
      digitalWrite(PIN_ALARME, LOW);
    }
    alarmeActive = alarme;
  }
}

void afficherLCD() {
  char ligne[3][21];

  switch (etat) {
    case NIVEAU_0:        strcpy(ligne[0], "CITERNE : NIVEAU 0"); break;
    case NIVEAU_1:        strcpy(ligne[0], "CITERNE : NIVEAU 1"); break;
    case NIVEAU_2:        strcpy(ligne[0], "CITERNE : NIVEAU 2"); break;
    case NIVEAU_CRITIQUE: strcpy(ligne[0], "!! NIVEAU CRITIQUE !"); break;
    default:              strcpy(ligne[0], "!! ERREUR NIVEAU !!"); break;
  }
  snprintf(ligne[1], sizeof(ligne[1]), "P1:%-3s   P2:%-3s", texteOnOff(pompe1), texteOnOff(pompe2));
  if (etat == NIVEAU_CRITIQUE)
    strcpy(ligne[2], "VOYANT+SIRENE: ON");
  else if (etat == ERREUR_NIVEAU)
    strcpy(ligne[2], "VERIFIER CAPTEUR");
  else
    strcpy(ligne[2], "ALARME: OFF");

  lcd.clear();
  for (uint8_t i = 0; i < 3; i++) {
    lcd.setCursor(0, i);
    lcd.print(ligne[i]);
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(PIN_N1, INPUT_PULLUP);
  pinMode(PIN_N2, INPUT_PULLUP);
  pinMode(PIN_N3, INPUT_PULLUP);
  pinMode(PIN_P1, OUTPUT);
  pinMode(PIN_P2, OUTPUT);
  pinMode(PIN_ALARME, OUTPUT);
  appliquerSorties();

  Wire.begin(PIN_SDA, PIN_SCL);
  lcd.init();
  lcd.backlight();
}

void loop() {
  if (millis() - derniereLecture >= PERIODE_LECTURE_MS) {
    derniereLecture = millis();

    n1 = seuilAtteint(PIN_N1);
    n2 = seuilAtteint(PIN_N2);
    n3 = seuilAtteint(PIN_N3);

    EtatCiterne nouvelEtat = determinerEtat(n1, n2, n3);
    bool changement = (nouvelEtat != etat) || premierAffichage;
    etat = nouvelEtat;

    calculerSorties(etat);
    appliquerSorties();

    if (changement) {
      Serial.printf("N1N2N3=%d%d%d -> %s\n", n1, n2, n3, texteEtat(etat));
      afficherLCD();
      premierAffichage = false;
    }
  }
}
