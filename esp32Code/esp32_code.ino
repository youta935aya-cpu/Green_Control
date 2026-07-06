#include <DHT.h>

// === DHT22 ===
#define DHTPIN 23
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// === Capteurs ===
#define solAO 34       // AO humidité sol
#define solDO 26       // DO humidité sol
#define pluieAO 35     // AO pluie
#define pluieDO 27     // DO pluie
#define waterDO 25     // DO water level
#define ldrAO 32       // AO LDR
#define ldrDO 33       // DO LDR

// === Pompe / L298N ===
#define IN1 5
#define IN2 18
#define ENA 19

void setup() {
  Serial.begin(115200);
  dht.begin();

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(solDO, INPUT);
  pinMode(pluieDO, INPUT);
  pinMode(waterDO, INPUT);
  pinMode(ldrDO, INPUT);

  Serial.println(" Système complet prêt ");
  Serial.println("Temp | Air | Sol | Pluie | Eau | Lumière | Pompe");
  Serial.println("----------------------------------------------------------------");
}

void pompeOn() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA,255);
  Serial.println(" Pompe ACTIVÉE !");
}

void pompeOff() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  Serial.println(" Pompe ARRÊTÉE !");
  analogWrite(ENA,0);
}

void loop() {
  // --- DHT22 ---
  float tempC = dht.readTemperature();
  float humAir = dht.readHumidity();

  // --- Humidité sol ---
  int solVal = analogRead(solAO);
  float humSol = map(solVal, 4095, 0, 0, 100); // 0 sec → 100 mouillé
  int solDigital = digitalRead(solDO);

  // --- Pluie ---
  int pluieVal = analogRead(pluieAO);
  float pluiePercent = map(pluieVal, 3000, 500, 0, 100);
  pluiePercent = constrain(pluiePercent, 0, 100);
  int pluieDigital = digitalRead(pluieDO);

  // --- Water sensor ---
  int waterVal = digitalRead(waterDO);
  String waterState = (waterVal == 0) ? " Eau OK" : " Réservoir vide";

  // --- Lumière ---
  int ldrAnalog = analogRead(ldrAO);
  float ldrPercent = map(ldrAnalog, 0, 3000, 0, 100);
  ldrPercent = constrain(ldrPercent, 0, 100);
  int ldrDigital = digitalRead(ldrDO);
  String lumiere = (ldrDigital == 0) ? " Fort" : " Faible";

  // --- Affichage ---
  Serial.println(" Système complet prêt ");
  Serial.println("Temp | Air | Sol | Pluie | Eau | Lumière | Pompe");
  Serial.print(tempC); Serial.print("°C | ");
  Serial.print(humAir); Serial.print("% | ");
  Serial.print(humSol); Serial.print("% | ");
  Serial.print(pluiePercent); Serial.print("% | ");
  Serial.print(waterState); Serial.print(" | ");
  Serial.print(ldrPercent); Serial.print("%("); Serial.print(lumiere); Serial.print(") | ");

  // --- Logique Pompe intelligente ---
  if (waterVal == 1) {
    pompeOff();
    Serial.print(" Pas d’eau !");
  } else if (humSol < 35 && pluiePercent < 40) {
    pompeOn(); // sol sec et pas de pluie
  } else if (humSol > 70 || pluiePercent > 60) {
    pompeOff(); // sol humide ou pluie
  } else {
    pompeOff();
  }

  Serial.println();
  Serial.println("----------------------------------------------------------------");
  delay(4000);
}