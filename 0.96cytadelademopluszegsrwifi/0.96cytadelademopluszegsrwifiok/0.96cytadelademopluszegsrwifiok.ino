// Demo "cytadela" plus zegar wifi różne style zegara
// płytka esp32 S3  S32 S3 dev module flash mode DIO 80 MH psram Disabled
// wyświetlacz oled 0.96" najlepij żółto niebieski :)
// piny SDA 8 , SCL 9
// wejściw w tryb zegara i zmiana stlów przycisk boot




#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <math.h>

// ---BIBLIOTEKI DO WIFI I ZEGARA ---
#include <WiFi.h>
#include "time.h"

// --- KONFIGURACJA S32 
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define SDA_PIN 8  
#define SCL_PIN 9  

//  BOOT sluzacy do przelaczania miedzy animacja a trybami zegara
#define BTN_PIN 0

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// --- KONFIGURACJA WIFI  ---
const char* ssid_dom = "";  // sieć wifi
const char* pass_dom = "";  // hasło wifi
const char* ssid_praca = ""; 
const char* pass_praca = ";

// --- MASZYNA STANOW  ---
// 0 = Cytadela, 1 = Zegar 1, 2 = Zegar 2, 3 = Zegar HUD, 4 = Zegar Slot, 5 = Zegar 3D Big, 6 = Zegar 3D Latajacy
int currentMode = 0; 
bool btnStatePrev = HIGH;

// Dni tygodnia 
const char* dni_tygodnia_kr[] = {"ND", "PN", "WT", "SR", "CZ", "PT", "SB"};

// LOGO WILKA (128x64)
const unsigned char PROGMEM wolf_logo [] = {
0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xcf, 0xff, 0xff, 0xff, 0xff, 0xc7, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0x83, 0xff, 0xff, 0xff, 0xff, 0x87, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0x81, 0xff, 0xff, 0xff, 0xff, 0x07, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xc0, 0x3f, 0xff, 0xff, 0xf3, 0x0f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xdc, 0x1f, 0xf8, 0x5f, 0xf6, 0xef, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0x8e, 0x17, 0x00, 0x03, 0xc1, 0xc7, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xc3, 0x00, 0x00, 0x20, 0x01, 0x8f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xe3, 0x80, 0x00, 0x00, 0x03, 0x8f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xf3, 0x80, 0x00, 0x00, 0x03, 0x8f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xfb, 0xc0, 0x00, 0x00, 0x07, 0xbf, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xeb, 0xc0, 0x00, 0x00, 0x07, 0x2f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xfc, 0xc0, 0x10, 0x00, 0x04, 0x77, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xe8, 0x00, 0x02, 0x80, 0x04, 0x67, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xc1, 0x06, 0x00, 0x00, 0x00, 0x0f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xc7, 0x00, 0x40, 0x00, 0x01, 0x8f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xe2, 0x02, 0x00, 0x00, 0x84, 0x9f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xe0, 0x00, 0x00, 0x00, 0x10, 0x1f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xe0, 0x03, 0x20, 0x19, 0x00, 0x0f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xe0, 0x1f, 0xf8, 0x3f, 0xf2, 0x1f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xc1, 0x1f, 0xf8, 0x7f, 0xf2, 0x0f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xe1, 0x0f, 0xf8, 0x7f, 0xe1, 0x1f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xc0, 0x01, 0x70, 0x3c, 0x00, 0x07, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xc1, 0x69, 0xa0, 0x1b, 0xcc, 0x0b, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xc2, 0xcd, 0x85, 0x86, 0x45, 0x07, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xc6, 0xcf, 0x9e, 0xf7, 0xed, 0xc7, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0x9e, 0xe4, 0x1c, 0xf1, 0xcc, 0xe3, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0x0e, 0x70, 0x1e, 0xf0, 0x3c, 0xe1, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0x1f, 0x7e, 0xec, 0xdc, 0xff, 0xc1, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0x1d, 0xff, 0xf8, 0x3e, 0xfb, 0x63, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0x0f, 0xff, 0xff, 0xdf, 0xfb, 0x61, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0x1b, 0xab, 0xe3, 0x9f, 0x67, 0x21, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0x8b, 0xdd, 0xe0, 0x1e, 0x27, 0x35, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0x83, 0xc9, 0xe0, 0x0f, 0x2f, 0x83, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0x87, 0xf9, 0x68, 0x3c, 0x7f, 0x83, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0x83, 0xf8, 0xf2, 0xbe, 0x3f, 0x03, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0x82, 0x38, 0x78, 0x3c, 0x7a, 0x07, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0x40, 0x3c, 0x00, 0x00, 0x78, 0x07, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xc0, 0x1e, 0x62, 0xc8, 0xf0, 0x07, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xd0, 0x0e, 0x4c, 0x0c, 0xe0, 0x0f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xa0, 0x87, 0x56, 0xed, 0xc6, 0x0f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xbc, 0xc3, 0x50, 0x09, 0x86, 0x7f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xf8, 0xc2, 0x00, 0x03, 0x0a, 0x1f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xf0, 0x41, 0x20, 0x10, 0x02, 0x1f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xfa, 0x00, 0x84, 0x40, 0x04, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xfe, 0x40, 0x14, 0x50, 0x04, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xff, 0x40, 0x94, 0x64, 0x0f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xff, 0x50, 0x44, 0x40, 0x1f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xff, 0xf0, 0x5a, 0xac, 0x2b, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xff, 0xe8, 0x4b, 0x28, 0x3f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xff, 0xfc, 0x00, 0x08, 0x7f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xff, 0xfc, 0x28, 0x60, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xff, 0xff, 0xb0, 0x07, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xff, 0xff, 0xb8, 0x6f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xff, 0xff, 0xf7, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xff, 0xff, 0xf8, 0x7f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xff, 0xff, 0xfe, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff
};

const char* storyLines[] = {
  "fragmenty pamietnika", "znalezionego przy", "zwlokach drugiego", "pilota scoutea 01,", "8.06.2035:", "", 
  "... to juz drugi", "miesiac odkad", "opuscilismy ziemie", "950 zolnierzy i 120", "czlonkow zalogi", 
  "-wszyscy zamknieci w", "naszym tymczasowym", "domu: X16 -", "olbrzymim,", "nadprzestrzennym", 
  "statku bojowym", "uzywanym jako baza", "dla grup", "desantowych. takich", "jak nasza. Cel", 
  "wyprawy, jak dotad", "trzymany w scislej", "tajemnicy ukazal sie", "wczoraj na ekranach", 
  "- niewielka planeta,", "figurujaca na mapach", "gwiezdnych jako", "B104-GS12... ", "", 
  "dopiero dzisiaj", "dowiedzielismy sie", "ze,pod powierzchnia", "B104-GS12 znajduje", 
  "sie olbrzymi kompleks", "tajnych wojskowych", "labolatoriow, przede", "wszystkim", "biologicznych i", 
  "genetycznych- znany", "wsrod", "wtajemniczonych jako", "\"cytadela\" do pracy", "i wielu badan", 
  "wykorzystywani sa", "skazancy ze", "znajdujacej sie tam", "niewielkiej kolonii", "karnej.", 
  "jakies trzy miesiace", "temu nagle", "calkowicie urwal sie", "kontakt z cytadela po", "naradzie wojska rada", 
  "galaktyczna", "zdecydowala sie", "wyslac zbrojny zwiad", "-czyli nas-aby", "wyjasnic sytuacje", 
  "Tymczasem cytadela", "wciaz milczy...", "", "...ze wzgledu na", "range prowadzonych w", "cytadeli badan nasz", 
  "cel zostal jasno", "sprecyzowany-", "przywrocic lacznosc w", ", razie jakichkolwiek", "klopotow przywrocic w", 
  "bazie porzadek", "w ostatecznosci", "nawet zniszczyc", "obiekt. na pokladzie", "trwaja ostatnie", 
  "przygotowania do", "desantu , treningi,", "czyszczenie i", "przeglad broni,", "przeglad i", "tankowanie", 
  "boasterow", "podprzestrzannych-", "mysliwcow i scoutow", "malych jednostek", "zwiadowczych i znow", 
  "treningi ...", " ...nagle nawalil", "komputerowy system", "lacznosci i obrony.", "jestesmy zupelnie", 
  "bezbronni...", "", "...informatycy i", "spece od sprzetu", "staraja sie", "przywrocic chociazby", 
  "funkcjonowanie", "naszego systemu", "obronnego. bez niego", "stanowimy znakomity", "cel do ataku-jestesmy", 
  "slepi i glusi na to,", "co dzieje sie na", "zewnatrz.", "tymczasem zapadla", "decyzja wyslania na", 
  "B104-GS12", "zwiadowczego scotea.", "mam leciec jako drugi", "pilot, pierwszego", "pilota w ogole nie", 
  "znam- w koncu trudno", "znac wszystkich z", "ponad 1000 osob.", "podobno to jakis", "straszny narwaniec...", 
  "musze sie", "przygotowac, za pol", "godziny odlot...", "", "...no i startujemy", "-ja i pierwszy pilot,", 
  "nawet sie nie", "przedstawil, naszym", "zadaniem jest wejsc", "na bardzo niska", "orbite i okrazyc", 
  "kilkukrotnie planete,", "dokonujac zdjec i", "pomiarow, nastepnie", "mamy ewentualnie", "wejsc w atmosfere i", 
  "z bliska dokonac", "obserwacji i zdjec", "cytadeli,", "umieszczonej w jednym", "z licznych kraterow", 
  "na powierzchni.", "ostrzezono nas, przed", "automatycznym", "systemem obronnym", "cytadeli-zwykle", 
  "wylaczonym, ale w", "ciagu ostatnich", "trzech miesiecy wiele", "moglo sie zmienic.", "obejrzymy to sobie z", 
  "bliska...", "", "...nie moge", "powiedziec, ze sie", "nie denerwuje. misje", "rekonesansowe, nie", 
  "naleza do", "najbezpieczniejszych.", "zostawiamy za soba", "X16-nasza ruchoma", "fortece, chociaz", 
  "aktualnie calkiem", "bezbronna. A to co?!", "...obaj dostrzeglismy", "na bocznym ekranie", "jakis podluzny", 
  "obiekt, ktory", "przemknol obok nas w", "kierunku X16...", "czyzby...rakieta?!...", "", "...pustka...cisza...", 
  "samotnosc... ...nie", "moge w to uwierzyc...", "jestesmy zdani", "wylacznie na siebie.", "dziesiatki lat", 
  "swietlnych od ziemi-", "to nieskonczonosc-bez", "mozliwosci powrotu.", "...tyko...my i", "cytadela. wroga,", 
  "grozna nie zdobyta .", "nasza ostatnia", "szansa. konczy nam", "sie paliwo. bedziemy", "zmuszeni ladowac...", 
  "", "po wejsciu w", "atmosfere planety", "scout 01 zostal", "uszkodzony przez", "system automatycznej", 
  "obrony cytadeli.", "podczas dosc", "gwaltownego", "ladowania zginol", "drugi pilot. pierwszy", 
  "pilot wyszedl", "natomiast z", "katastrofy bez", "szwanku. samotny i", "bezbronny na wrogiej", 
  "planecie. powoli", "ruszyl ku znajdujacemu", "sie nie daleko", "awaryjnemu wejsciu do", "kompleksu", 
  "zdesperowany i gotowy", "na wszystko.", " Tylko on...i", "cytadela."
};
const int lineCount = 209;
unsigned long startTime;
int scrollY = 64;
unsigned long lastScroll = 0;
#define MATRIX_COLS 32
int matrixY[MATRIX_COLS];

// ZMIENNE EFEKTOW OUTRA
unsigned long outroStartTime = 0;
int bloodY = -10;
bool shotFired = false;

// --- ZMIENNE NOWEJ FAZY 7: DEMO GEOMETRYCZNE ---
unsigned long demoStartTime = 0;
float cubeAngleX = 0;
float cubeAngleY = 0;
float cubeAngleZ = 0;

// Struktura dla wierzcholkow szescianu
struct Point3D { float x, y, z; };
Point3D cubeVertices[8] = {
  {-1, -1, -1}, {1, -1, -1}, {1, 1, -1}, {-1, 1, -1},
  {-1, -1, 1},  {1, -1, 1},  {1, 1, 1},  {-1, 1, 1}
};
// Krawedzie laczace wierzcholki
int cubeEdges[12][2] = {
  {0,1}, {1,2}, {2,3}, {3,0},
  {4,5}, {5,6}, {6,7}, {7,4},
  {0,4}, {1,5}, {2,6}, {3,7}
};

void resetSystem() {
  startTime = millis();
  scrollY = 64;
  lastScroll = 0;
  outroStartTime = 0;
  demoStartTime = 0;
  bloodY = -10;
  shotFired = false;
  for (int i = 0; i < MATRIX_COLS; i++) matrixY[i] = random(-100, 0);
}

// --- FUNKCJA TLA: OBSLUGA WIFI ---
void handleWiFi() {
  static unsigned long lastWifiCheck = 0;
  static int wifiStage = 0;
  
  if (WiFi.status() != WL_CONNECTED) {
    if (millis() - lastWifiCheck > 10000 || lastWifiCheck == 0) {
      if (wifiStage == 0) {
        WiFi.begin(ssid_dom, pass_dom);
        wifiStage = 1;
      } else {
        WiFi.begin(ssid_praca, pass_praca);
        wifiStage = 0;
      }
      lastWifiCheck = millis();
    }
  }
}

// ---  FUNKCJA RYSOWANIA 6 ZEGARÓW  ---
void displayClock(int style) {
  display.clearDisplay();
  
  struct tm ti;
  // Jesli brak czasu NTP (np. brak WiFi)
  if (!getLocalTime(&ti, 50)) {
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(10, 25);
    display.print("Czekam na czas...");
    display.setCursor(10, 40);
    display.print("WiFi: ");
    display.print(WiFi.status() == WL_CONNECTED ? "OK" : "Brak");
    display.display();
    return;
  }
  
  char timeBuff[10];
  sprintf(timeBuff, "%02d:%02d", ti.tm_hour, ti.tm_min);
  char secBuff[5];
  sprintf(secBuff, "%02d", ti.tm_sec);
  
  display.setTextColor(SSD1306_WHITE);

  if (style == 1) {
      // --- STYL 1: KLASYCZNY DUŻY ---
      display.setTextSize(3);
      display.setCursor(10, 30);
      display.print(timeBuff);
      display.setTextSize(2);
      display.setCursor(100, 37);
      display.print(secBuff);
  }
  else if (style == 2) {
      // --- STYL 2: RETRO / HACKER RAMKI ---
      display.drawRoundRect(2, 22, 124, 38, 5, SSD1306_WHITE);
      display.setTextSize(3);
      display.setCursor(10, 30);
      display.print(timeBuff);
      display.setTextSize(1);
      display.setCursor(102, 30);
      display.print("SEC");
      display.setCursor(102, 42);
      display.print(secBuff);
  }
  else if (style == 3) {
      // --- STYL 3: CYBER HUD (Paski Postepu) ---
      display.setTextSize(2);
      char timeFull[10];
      sprintf(timeFull, "%02d:%02d:%02d", ti.tm_hour, ti.tm_min, ti.tm_sec);
      display.setCursor(16, 20); 
      display.print(timeFull);

      int barW = 120;
      int barX = 4;
      
      // Pasek Godzin (Y=40)
      int hW = (ti.tm_hour * barW) / 23;
      display.drawRect(barX, 40, barW, 4, SSD1306_WHITE);
      display.fillRect(barX, 40, hW, 4, SSD1306_WHITE);
      
      // Pasek Minut (Y=48)
      int mW = (ti.tm_min * barW) / 59;
      display.drawRect(barX, 48, barW, 4, SSD1306_WHITE);
      display.fillRect(barX, 48, mW, 4, SSD1306_WHITE);
      
      // Pasek Sekund (Y=56)
      int sW = (ti.tm_sec * barW) / 59;
      display.drawRect(barX, 56, barW, 4, SSD1306_WHITE);
      display.fillRect(barX, 56, sW, 4, SSD1306_WHITE);
  }
  else if (style == 4) {
      // --- STYL 4: ANIMOWANY  ---
      static int animOffset = 0;
      static int oldH = -1, oldM = -1, oldS = -1;
      static int currH = -1, currM = -1, currS = -1;

      if (currH == -1) {
          currH = ti.tm_hour; currM = ti.tm_min; currS = ti.tm_sec;
          oldH = currH; oldM = currM; oldS = currS;
      }

      if (ti.tm_sec != currS) {
          oldH = currH; oldM = currM; oldS = currS;
          currH = ti.tm_hour; currM = ti.tm_min; currS = ti.tm_sec;
          animOffset = 24; 
      }
      
      if (animOffset > 0) animOffset -= 3; 
      if (animOffset < 0) animOffset = 0;

      int mainY = 30; 
      int secY = 37;  
      int secOffset = (animOffset * 16) / 24; 

      display.setTextSize(3);
      
      if (oldH != currH && animOffset > 0) {
          char buffNew[5], buffOld[5];
          sprintf(buffNew, "%02d", currH); sprintf(buffOld, "%02d", oldH);
          display.setCursor(10, mainY - animOffset); display.print(buffNew);
          display.setCursor(10, mainY + 24 - animOffset); display.print(buffOld);
      } else {
          char buff[5]; sprintf(buff, "%02d", currH);
          display.setCursor(10, mainY); display.print(buff);
      }
      
      display.setCursor(46, mainY); display.print(":");
      
      if (oldM != currM && animOffset > 0) {
          char buffNew[5], buffOld[5];
          sprintf(buffNew, "%02d", currM); sprintf(buffOld, "%02d", oldM);
          display.setCursor(64, mainY - animOffset); display.print(buffNew);
          display.setCursor(64, mainY + 24 - animOffset); display.print(buffOld);
      } else {
          char buff[5]; sprintf(buff, "%02d", currM);
          display.setCursor(64, mainY); display.print(buff);
      }
      
      display.setTextSize(2);
      if (oldS != currS && animOffset > 0) {
          char buffNew[5], buffOld[5];
          sprintf(buffNew, "%02d", currS); sprintf(buffOld, "%02d", oldS);
          display.setCursor(100, secY - secOffset); display.print(buffNew);
          display.setCursor(100, secY + 16 - secOffset); display.print(buffOld);
      } else {
          char buff[5]; sprintf(buff, "%02d", currS);
          display.setCursor(100, secY); display.print(buff);
      }
  }
  else if (style == 5) {
      // --- STYL 5: DUŻY ZEGAR 3D (BEZ DATY) ---
      display.setTextSize(4); //  wielka czcionka
      int tw = 5 * 24;        // Szerokosc pieciu znakow
      int tx = (128 - tw) / 2; // Centrowanie
      if (tx < 0) tx = 0;
      int ty = 16;            // Opuszczenie, aby zegar zajął caly ekran

      // Generowanie bloku 3D przez przesuniecia
      for(int i = 5; i >= 0; i--) {
          if (i == 0) display.setTextColor(SSD1306_WHITE);       // Przod
          else if (i == 1) display.setTextColor(SSD1306_BLACK);  // Obrys przedni
          else display.setTextColor(SSD1306_WHITE);              // Tlo / cien 3D
          
          display.setCursor(tx + i, ty + i);
          display.print(timeBuff);
      }
  }
  else if (style == 6) {
      // --- STYL 6: LATAJACY ZEGAR 3D (BEZ DATY) ---
      display.setTextSize(2);
      int tw = 5 * 12; // Szerokosc mniejszego zegara
      int th = 16;     // Wysokosc czcionki Size 2

      // Zmienne statyczne do zachowania pozycji i wektorow odbijania
      static float fx = 10.0;
      static float fy = 10.0;
      static float dx = 1.6;
      static float dy = 1.1;

      fx += dx;
      fy += dy;

      // Matematyka fizyki odbijania sie od krawedzi (z uwzglednieniem cienia 3D)
      if (fx <= 0) { fx = 0; dx = -dx; }
      if (fx + tw + 4 >= 128) { fx = 128 - tw - 4; dx = -dx; }
      if (fy <= 0) { fy = 0; dy = -dy; }
      if (fy + th + 4 >= 64) { fy = 64 - th - 4; dy = -dy; }

      // Rysowanie poruszajacego sie bloku 3D
      for(int i = 3; i >= 0; i--) {
          if (i == 0) display.setTextColor(SSD1306_WHITE);
          else if (i == 1) display.setTextColor(SSD1306_BLACK);
          else display.setTextColor(SSD1306_WHITE);
          
          display.setCursor((int)fx + i, (int)fy + i);
          display.print(timeBuff);
      }
  }

  // --- ZÓŁTY PASEK Z DATĄ (TYLKO DLA STYLÓW 1-4) ---
  if (style <= 4) {
      // 
      display.fillRect(0, 0, 128, 17, SSD1306_BLACK); 

      display.setTextColor(SSD1306_WHITE);
      char dateBuff[16];
      sprintf(dateBuff, "%s %02d.%02d", dni_tygodnia_kr[ti.tm_wday], ti.tm_mday, ti.tm_mon+1);
      
      display.setTextSize(2);
      int textW = strlen(dateBuff) * 12;
      int startX = (128 - textW) / 2;
      if (startX < 0) startX = 0;
      
      display.setCursor(startX, 1); 
      display.print(dateBuff);
      
      // Cienka linia oddzielajaca sekcje żółtą od niebieskiej na samym koncu
      display.drawFastHLine(0, 16, 128, SSD1306_WHITE);
  }
  
  display.display();
}

// --- ORYGINALNA FUNKCJA ANIMACJI CYTADELI ---
void runAnimation() {
  unsigned long elapsed = millis() - startTime;

  // --- FAZA 7: - DEMO GEOMETRYCZNE (30 SEKUND) ---
  if (demoStartTime > 0) {
      unsigned long demoElapsed = millis() - demoStartTime;
      display.clearDisplay();
      
      // Konczymy demo po 30 sekundach i  reset
      if (demoElapsed > 30000) {
          resetSystem();
          return;
      }
      
      // Napisy Radaru
      display.setTextColor(WHITE);
      display.setTextSize(1);
      display.setCursor(2, 2); display.print("S32 GEOMETRY CORE");
      display.setCursor(2, 54); display.print("RENDERING...");

      // Pulsujacy okrag radaru
      int pulseR = (demoElapsed / 50) % 30;
      display.drawCircle(32, 32, pulseR, WHITE);
      display.drawCircle(32, 32, 30, WHITE);
      display.drawFastHLine(2, 32, 60, WHITE);
      display.drawFastVLine(32, 2, 60, WHITE);
      
      // Obracajacy sie Szescian (Wireframe 3D) z prawej strony
      cubeAngleX += 0.05;
      cubeAngleY += 0.03;
      cubeAngleZ += 0.04;
      
      int cubeSize = 18;
      int cx = 96; 
      int cy = 32; 
      
      // Projektowanie 3D na 2D
      Point3D projected[8];
      for (int i = 0; i < 8; i++) {
          float x = cubeVertices[i].x;
          float y = cubeVertices[i].y;
          float z = cubeVertices[i].z;
          
          // Obrot X
          float xy = x * cos(cubeAngleX) - y * sin(cubeAngleX);
          float yy = x * sin(cubeAngleX) + y * cos(cubeAngleX);
          x = xy; y = yy;
          
          // Obrot Y
          float xz = x * cos(cubeAngleY) - z * sin(cubeAngleY);
          float zz = x * sin(cubeAngleY) + z * cos(cubeAngleY);
          x = xz; z = zz;
          
          // Obrot Z
          float yz = y * cos(cubeAngleZ) - z * sin(cubeAngleZ);
          float zzz = y * sin(cubeAngleZ) + z * cos(cubeAngleZ);
          y = yz; z = zzz;
          
          // Rzutowanie perspektywiczne na ekran (Z-scale)
          float distance = 3.0; 
          float zScale = 1.0 / (distance - z);
          
          projected[i].x = x * zScale * cubeSize + cx;
          projected[i].y = y * zScale * cubeSize + cy;
      }
      
      // Rysowanie krawedzi szescianu
      for (int i = 0; i < 12; i++) {
          int p1 = cubeEdges[i][0];
          int p2 = cubeEdges[i][1];
          display.drawLine(projected[p1].x, projected[p1].y, projected[p2].x, projected[p2].y, WHITE);
      }
      
      display.display();
      return;
  }

  // --- LOGIKA OUTRA (ZAKONCZENIE) ---
  if (outroStartTime > 0) {
    unsigned long oElapsed = millis() - outroStartTime;
    display.clearDisplay();
    display.setTextColor(WHITE);
    display.setTextSize(1);
    if (oElapsed < 4000) { 
      display.setCursor(30, 20); display.print("END PROJECT");
      if (oElapsed > 2000) { display.setCursor(30, 40); display.print("NEW PROJECT..."); }
    }
    else if (oElapsed < 8000) { 
      if (oElapsed < 6500) {
        display.setCursor(0, 15); display.print("LOADING NEW ASSETS...");
        int bar = map(oElapsed, 4000, 6500, 0, 100);
        display.drawRect(14, 35, 100, 10, WHITE);
        display.fillRect(14, 35, bar, 10, WHITE);
      } else {
        if (!shotFired) { display.fillScreen(WHITE); display.display(); delay(40); shotFired = true; }
        for (int i = 0; i < 128; i += 4) {
          int d = (sin(i + bloodY * 0.4) * 6) + bloodY;
          display.fillRect(i, 0, 3, d, WHITE);
        }
        bloodY += 2;
        display.setTextSize(2); display.setCursor(20, 25); display.setTextColor(BLACK, WHITE);
        display.print("CRITICAL");
      }
    }
    else if (oElapsed < 10500) {
      int s = map(oElapsed, 8000, 10500, 60, 0);
      display.fillCircle(64, 32, s, WHITE);
    } else { 
      //  Po zakonczeniu krwawego outra, Faza 7 - DEMO!
      demoStartTime = millis();
    }
    display.display();
    return;
  }

  // --- FAZA 1: DOSTRAJANIE (0 - 2.5s) ---
  if (elapsed < 2500) {
    display.clearDisplay();
    if (random(0, 10) > 2) {
      for (int i = 0; i < 20; i++) display.drawFastHLine(random(0,128), random(0,64), random(10,50), WHITE);
      for (int i = 0; i < 50; i++) display.drawPixel(random(0,128), random(0,64), WHITE);
    }
    display.display();
  }
  // --- FAZA 2: LOGO WILKA (2.5 - 8.5s) ---
  else if (elapsed < 8500) {
    display.clearDisplay();
    display.drawBitmap(random(-1, 2), random(-1, 2), wolf_logo, 128, 64, WHITE);
    display.setTextColor(BLACK, WHITE);
    display.setCursor(35, 54); display.print("Szymon Wilk");
    display.display();
  }
  // --- FAZA 3: MATRIX (8.5 - 13.5s) ---
  else if (elapsed < 13500) {
    display.clearDisplay();
    display.setTextColor(WHITE);
    for (int i = 0; i < MATRIX_COLS; i++) {
      display.setCursor(i * 4, matrixY[i]); display.print((char)random(33, 90));
      matrixY[i] += 6; if (matrixY[i] > 64) matrixY[i] = random(-20, 0);
    }
    display.display();
  }
  // --- FAZA 4: BLAD I WYKRZACZENIE (13.5 - 22s) ---
  else if (elapsed < 22000) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
    
    // Normalne napisy do momentu wybuchu bledu
    if (elapsed < 21000) {
      display.setCursor(0, 0);
      display.println("> INIT: PROJECT_88");
      if (elapsed > 15500) display.println("> RAM TEST: NOK");
      if (elapsed > 17000) display.println("> S32 CORE: ERR 404");
      
      int progress = map(elapsed, 13500, 19000, 0, 70);
      if (progress > 70) progress = 70;
      display.drawRect(0, 45, 100, 8, WHITE);
      display.fillRect(0, 45, progress, 8, WHITE);
      
      if (elapsed > 19500) {
        display.fillRect(0, 15, 128, 35, WHITE);
        display.setTextColor(BLACK);
        display.setCursor(10, 25); display.setTextSize(2);
        display.print("SYS ERROR");
      }
    } 
    // EFEKT WYKRZACZENIA (Glitche przed zniknieciem)
    else if (elapsed < 21800) {
      for (int i = 0; i < 64; i+=2) {
        display.drawFastHLine(random(-10, 10), i, 128, WHITE); // Linie skacza w boki
      }
    }
    // CZARNY EKRAN (21.8s - 22s) - Chwila ciszy przed Rebootem
    else {
      display.clearDisplay(); 
    }
    display.display();
  }
  // --- FAZA 5: NOWY DOBRY PROJEKT (REBOOT) (22 - 30s) ---
  else if (elapsed < 30000) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0, 0);
    display.println("> EMERGENCY REBOOT");
    if (elapsed > 24000) display.println("> S32 CORE: ACTIVE");
    if (elapsed > 26000) display.println("> CODE 88-123: OK");
    int p = map(elapsed, 27000, 29500, 0, 100);
    display.drawRect(0, 50, 100, 7, WHITE);
    display.fillRect(0, 50, constrain(p, 0, 100), 7, WHITE);
    display.display();
  }
  // --- FAZA 6: HISTORIA ---
  else {
    display.clearDisplay();
    display.setTextColor(WHITE);
    display.setTextSize(2); display.setCursor(10, 0); display.print("CYTADELA");
    display.drawFastHLine(0, 16, 128, WHITE);
    display.setTextSize(1, 2); // Wydluzony tekst
    for (int i = 0; i < lineCount; i++) {
      int ly = scrollY + (i * 18);
      if (ly > 18 && ly < 64) { display.setCursor(0, ly); display.print(storyLines[i]); }
    }
    if (millis() - lastScroll > 100) { scrollY--; lastScroll = millis(); }
    
    // Zakonczenie historii i przejscie do Outro
    if (scrollY < -(lineCount * 18)) { outroStartTime = millis(); }
    display.display();
  }
}

void setup() {
  pinMode(BTN_PIN, INPUT_PULLUP);
  
  //  I2C konfigurowane na nowych pinach 8 i 9!
  Wire.begin(SDA_PIN, SCL_PIN);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  
  // Od razu czyscimy ekran przed startem
  display.clearDisplay();
  display.display();
  
  // Plynnie konfigurujemy siec WiFi na starcie
  WiFi.mode(WIFI_STA);
  configTzTime("CET-1CEST,M3.5.0,M10.5.0/3", "pl.pool.ntp.org");
  
  resetSystem();
}

void loop() {
  //  Obsluga WiFi dyskretnie w tle
  handleWiFi();
  
  //  Inteligentne przelaczanie 7 trybow (0 = Cytadela, 1-6 = Zegary)
  int btnState = digitalRead(BTN_PIN);
  if (btnState == LOW && btnStatePrev == HIGH) {
    currentMode++;
    if (currentMode > 6) { //  Zwiekszone do 6, by obsluzyc dwa nowe style 3D!
        currentMode = 0;
        resetSystem(); // Restartuje Cytadele przy powrocie do trybu 0
    }
    display.clearDisplay();
    display.display();
  }
  btnStatePrev = btnState;

  // Przelaczanie ekranow w glownej petli
  if (currentMode > 0) {
    displayClock(currentMode);
    delay(20); // Lekkie opoznienie dla plynnosci animowanego zegara i latajacego 3D!
  } else {
    runAnimation();
  }
}