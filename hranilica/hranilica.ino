#include <Wire.h>                // I2C komunikacija za OLED zaslon
#include <Adafruit_GFX.h>        // graficka biblioteka za tekst i crteze
#include <Adafruit_SSD1306.h>    // driver za SSD1306 OLED zaslon
#include <ESP32Servo.h>          // servo biblioteka optimizirana za ESP32

// definiranje dimenzija OLED zaslona
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// kreiranje objekta za OLED zaslon 
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// definiranje pinova za HC-SR04
const int trigPin = 5;    // trigger pin
const int echoPin = 18;   // echo pin

// definiranje pina za MG996R
const int servoPin = 26;

// kreiranje objekta za MG996R
Servo servo;

// pozicije servo motora u stupnjevima
const int closedPos = 88;
const int openPos = 34;

// varijable za cooldown mehanizam
unsigned long lastDispense = 0;        // vrijeme zadnjeg hranjenja
const unsigned long cooldown = 5000;   // minimalna pauza između hranjenja (5 sekundi)

void setup() {
  // inicijalizacija serijske komunikacije za debugging
  Serial.begin(115200);

  // INICIJALIZACIJA OLED ZASLONA
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);      // I2C adresa 0x3C za SSD1306
  display.clearDisplay();                         // obrisi sadržaj zaslona
  display.setTextSize(2);                         // postavi velicinu teksta
  display.setTextColor(WHITE);                    // bijeli tekst na crnoj pozadini
  display.setCursor(0, 0);                        // pozicioniraj kursor na vrh lijevo
  display.print("Ready");                         // pocetna poruka sustava
  display.display();                              // prikazi na zaslonu

  // INICIJALIZACIJA ULTRAZVUČNOG SENZORA
  pinMode(trigPin, OUTPUT);                       // trigger pin kao izlaz
  pinMode(echoPin, INPUT);                        // echo pin kao ulaz

  // INICIJALIZACIJA SERVO MOTORA
  pinMode(servoPin, OUTPUT);                      // servo pin kao izlaz
  digitalWrite(servoPin, LOW);                    // osiguraj da je pin na LOW prije spajanja
  delay(50);                                      // kratka pauza za stabilizaciju
  servo.attach(servoPin, 500, 2400);              // spoji servo s podešenim PWM rasponom
  servo.write(closedPos);                         // postavi servo u zatvorenu poziciju pri pokretanju
}

// funkcija za mjerenje udaljenosti pomoću HC-SR04 senzora
float getDistance() {
  // pripremi trigger pin
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  // posalji ultrazvučni impuls
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // izmjeri trajanje povratnog signala
  long duration = pulseIn(echoPin, HIGH, 20000);

  // pretvori vrijeme u udaljenost u cm
  // udaljenost = (vrijeme * brzina_zvuka) / 2
  // brzina zvuka ≈ 343 m/s = 0.0343 cm/μs
  return duration * 0.034 / 2;
}

void loop() {
  unsigned long now = millis();                  // trenutno vrijeme u milisekundama

  // provjera jel cooldown prosao
  if (now - lastDispense >= cooldown) {
    float distance = getDistance();

    // provjeri je li ljubimac blizu (manje od 15cm)
    if (distance > 0 && distance < 15) {
      // AKTIVACIJA HRANJENJA
      display.clearDisplay();
      display.setCursor(0, 0);
      display.print("Dispensing");
      display.display();

      // otvori mehanizam za doziranje
      servo.write(openPos);
      delay(500);

      // zatvori mehanizam za doziranje
      servo.write(closedPos);

      // azuriraj vrijeme zadnjeg hranjenja
      lastDispense = now;
    }
  }

  // PRIKAZ STANJA SUSTAVA
  if (now - lastDispense < cooldown) {
    // tijekom cooldown perioda prikazi preostalo vrijeme
    int secondsLeft = (cooldown - (now - lastDispense)) / 1000;
    display.clearDisplay();
    display.setCursor(0, 0);
    display.setTextSize(2);
    display.print(secondsLeft);                 // broj sekundi do sljedeceg moguceg hranjenja
    display.print("s");
    display.display();
    delay(500);                                 // azuriraj svakih pola sekunde
  } else {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.setTextSize(2);
    display.print("Ready");                     // sustav spreman
    display.display();
    delay(200);                                 // kraci delay kada je spreman
  }
}