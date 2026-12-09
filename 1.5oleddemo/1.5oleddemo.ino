/*
 * PROJEKT 88: ULTIMATE 3D DEMO
 * Platforma: ESP32-S3 + 1.5" OLED SH1107 (128x128)
 * Piny: SDA=9, SCL=8 | I2C: 1MHz
 * Silnik: Proceduralny 3D (Real-time Math)
 */

#include <U8g2lib.h>
#include <Wire.h>
#include <Arduino.h>
#include <math.h>

// --- KONFIGURACJA EKRANU ---
#define PIN_SDA 9
#define PIN_SCL 8

// Sterownik SEEED (Sprawdzony)
U8G2_SH1107_SEEED_128X128_F_HW_I2C display(U8G2_R0, U8X8_PIN_NONE, PIN_SCL, PIN_SDA);

// --- ZMIENNE SILNIKA 3D ---
float ax = 0, ay = 0, az = 0; // Kąty obrotu
unsigned long sceneTimer = 0;
int currentScene = 0;
#define SCENE_DURATION 8000   // Czas trwania sceny (ms)

struct Point3D { float x, y, z; };
struct Point2D { int x, y; };

// Bufor gwiazd (do sceny Warp)
#define NUM_STARS 60
Point3D stars[NUM_STARS];
bool starsInit = false;

// Bufor Matrixa
int matrixDrops[16];

// ==========================================
// === MATEMATYKA 3D (Projection) ===
// ==========================================
Point2D project(float x, float y, float z, float scale) {
    // Obrót X
    float ty = y * cos(ax) - z * sin(ax);
    float tz = y * sin(ax) + z * cos(ax);
    y = ty; z = tz;
    
    // Obrót Y
    float tx = x * cos(ay) - z * sin(ay);
    tz = x * sin(ay) + z * cos(ay);
    x = tx; z = tz;
    
    // Obrót Z
    tx = x * cos(az) - y * sin(az);
    ty = x * sin(az) + y * cos(az);
    x = tx; y = ty;

    // Perspektywa
    float fov = 200.0;
    float dist = 300.0;
    float z_inv = fov / (dist + z);
    
    return { 
      (int)(64 + x * z_inv * scale), 
      (int)(64 + y * z_inv * scale) 
    };
}

void setup() {
  Serial.begin(115200);
  
  // Start I2C Turbo
  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.setClock(1000000); // 1 MHz - niezbędne dla 3D!

  display.begin();
  display.setContrast(255);
  
  // Inicjalizacja losowych gwiazd
  for(int i=0; i<NUM_STARS; i++) {
    stars[i] = {(float)random(-150,150), (float)random(-150,150), (float)random(10,200)};
  }
  // Inicjalizacja Matrixa
  for(int i=0; i<16; i++) matrixDrops[i] = random(-50, 0);

  sceneTimer = millis();
}

// ==========================================
// === SCENA 1: HYPER CUBE ===
// ==========================================
void drawCube() {
    ax += 0.04; ay += 0.03; az += 0.01;
    float size = 35;
    
    // Wierzchołki
    float v[8][3]; int n=0;
    for(int i=-1;i<=1;i+=2) for(int j=-1;j<=1;j+=2) for(int k=-1;k<=1;k+=2)
      { v[n][0]=i*size; v[n][1]=j*size; v[n][2]=k*size; n++; }

    Point2D p[8];
    for(int i=0;i<8;i++) p[i] = project(v[i][0], v[i][1], v[i][2], 1.2);

    // Krawędzie
    int e[12][2]={{0,1},{1,3},{3,2},{2,0},{4,5},{5,7},{7,6},{6,4},{0,4},{1,5},{2,6},{3,7}};
    for(int i=0;i<12;i++) display.drawLine(p[e[i][0]].x, p[e[i][0]].y, p[e[i][1]].x, p[e[i][1]].y);
    
    // Mały sześcian w środku
    for(int i=0;i<8;i++) p[i] = project(v[i][0], v[i][1], v[i][2], 0.5);
    for(int i=0;i<12;i++) display.drawLine(p[e[i][0]].x, p[e[i][0]].y, p[e[i][1]].x, p[e[i][1]].y);

    display.setCursor(35, 125); display.print("HYPER CUBE");
}

// ==========================================
// === SCENA 2: SPHERE (KULA) ===
// ==========================================
void drawSphere() {
    ax += 0.02; ay += 0.05;
    float r = 45;
    
    // Rysujemy równoleżniki i południki
    for (int i = 0; i < 180; i += 20) { // Szerokość
        float lat = i * PI / 180;
        for (int j = 0; j < 360; j += 20) { // Długość
            float lon = j * PI / 180;
            
            float x = r * sin(lat) * cos(lon);
            float y = r * sin(lat) * sin(lon);
            float z = r * cos(lat);
            
            Point2D p = project(x, y, z, 1.0);
            display.drawPixel(p.x, p.y);
        }
    }
    // Rysuj kilka linii
    display.setCursor(45, 125); display.print("SPHERE");
}

// ==========================================
// === SCENA 3: PYRAMID ===
// ==========================================
void drawPyramid() {
    ax += 0.03; ay -= 0.04;
    float s = 40;
    
    float v[4][3] = {{0, -s, 0}, {-s, s, -s}, {s, s, -s}, {0, s, s}}; // Szczyt + podstawa
    Point2D p[4];
    for(int i=0;i<4;i++) p[i] = project(v[i][0], v[i][1], v[i][2], 1.0);
    
    // Rysuj
    display.drawLine(p[0].x, p[0].y, p[1].x, p[1].y);
    display.drawLine(p[0].x, p[0].y, p[2].x, p[2].y);
    display.drawLine(p[0].x, p[0].y, p[3].x, p[3].y);
    display.drawLine(p[1].x, p[1].y, p[2].x, p[2].y);
    display.drawLine(p[2].x, p[2].y, p[3].x, p[3].y);
    display.drawLine(p[3].x, p[3].y, p[1].x, p[1].y);
    
    display.setCursor(40, 125); display.print("PYRAMID");
}

// ==========================================
// === SCENA 4: WARP SPEED ===
// ==========================================
void drawWarp() {
    for(int i=0; i<NUM_STARS; i++) {
        stars[i].z -= 5;
        if(stars[i].z <= 1) {
            stars[i].x = random(-150, 150);
            stars[i].y = random(-150, 150);
            stars[i].z = 200;
        }
        
        float scale = 200.0 / stars[i].z;
        int sx = 64 + stars[i].x * scale;
        int sy = 64 + stars[i].y * scale;
        
        if(sx > 0 && sx < 128 && sy > 0 && sy < 128) {
            int size = (200 - stars[i].z) / 40;
            if(size < 1) display.drawPixel(sx, sy);
            else display.drawBox(sx, sy, size, size);
            
            // Smuga
            int prev_x = 64 + stars[i].x * (200.0 / (stars[i].z + 10));
            int prev_y = 64 + stars[i].y * (200.0 / (stars[i].z + 10));
            display.drawLine(sx, sy, prev_x, prev_y);
        }
    }
    display.setCursor(35, 125); display.print("WARP DRIVE");
}

// ==========================================
// === SCENA 5: TORUS (DONUT) ===
// ==========================================
void drawTorus() {
    ax += 0.04; ay += 0.02;
    float R1 = 30; // Promień duży
    float R2 = 12; // Promień rury
    
    for (int i = 0; i < 360; i += 20) {
        float theta = i * PI / 180;
        float cx = R1 * cos(theta);
        float cy = R1 * sin(theta);
        
        for (int j = 0; j < 360; j += 40) {
            float phi = j * PI / 180;
            float x = (R1 + R2 * cos(phi)) * cos(theta);
            float y = (R1 + R2 * cos(phi)) * sin(theta);
            float z = R2 * sin(phi);
            
            Point2D p = project(x, y, z, 1.0);
            display.drawPixel(p.x, p.y);
        }
    }
    display.setCursor(45, 125); display.print("TORUS");
}

// ==========================================
// === SCENA 6: DNA ===
// ==========================================
void drawDNA() {
    ay += 0.06;
    for (int i = -12; i < 12; i++) {
        float y = i * 6;
        float t = millis() * 0.003;
        float x1 = sin(i * 0.4 + t) * 25; float z1 = cos(i * 0.4 + t) * 25;
        float x2 = sin(i * 0.4 + t + PI) * 25; float z2 = cos(i * 0.4 + t + PI) * 25;
        
        Point2D p1 = project(x1, y, z1, 1.2);
        Point2D p2 = project(x2, y, z2, 1.2);
        
        display.drawDisc(p1.x, p1.y, 2);
        display.drawDisc(p2.x, p2.y, 2);
        if(i%2==0) display.drawLine(p1.x, p1.y, p2.x, p2.y);
    }
    display.setCursor(30, 125); display.print("DNA SEQUENCE");
}

// ==========================================
// === SCENA 7: MATRIX ===
// ==========================================
void drawMatrix() {
    display.setFont(u8g2_font_u8glib_4_tf); // Matrixowa czcionka
    for(int i=0; i<16; i++) {
        char c = random(33, 126);
        display.drawGlyph(i*8, matrixDrops[i], c);
        
        // Ogon
        if(matrixDrops[i] > 10) display.drawPixel(i*8+2, matrixDrops[i]-4);
        if(matrixDrops[i] > 15) display.drawPixel(i*8+2, matrixDrops[i]-8);

        if(matrixDrops[i] > 135) matrixDrops[i] = random(-50, -10);
        else matrixDrops[i] += random(2, 5);
    }
    display.setFont(u8g2_font_micro_tr); // Powrót
    display.setCursor(40, 125); display.print("MATRIX");
}

// ==========================================
// === SCENA 8: TUNNEL ===
// ==========================================
void drawTunnel() {
    static float tr = 0;
    tr += 2; if(tr > 20) tr = 0;
    
    for(int i=0; i<8; i++) {
        int r = (int)(tr + i*15) % 100;
        int next_r = (int)(tr + (i+1)*15) % 100;
        if(r < 1) r=1;
        
        display.drawCircle(64, 64, r);
        
        // Linie łączące okręgi (efekt głębi)
        if(i < 7) {
            display.drawLine(64, 64-r, 64, 64-next_r); // Góra
            display.drawLine(64, 64+r, 64, 64+next_r); // Dół
            display.drawLine(64-r, 64, 64-next_r, 64); // Lewo
            display.drawLine(64+r, 64, 64+next_r, 64); // Prawo
        }
    }
    display.setCursor(45, 125); display.print("VORTEX");
}

// ==========================================
// === SCENA 9: LISSAJOUS KNOT ===
// ==========================================
void drawKnot() {
    ay += 0.03; az += 0.01;
    float t_max = 2 * PI * 3;
    float prev_x=0, prev_y=0; bool first=true;
    
    for(float t=0; t<t_max; t+=0.1) {
        float x = 40 * sin(3*t);
        float y = 40 * sin(4*t);
        float z = 40 * sin(5*t);
        Point2D p = project(x, y, z, 1.0);
        
        if(!first) display.drawLine(prev_x, prev_y, p.x, p.y);
        prev_x = p.x; prev_y = p.y; first=false;
    }
    display.setCursor(40, 125); display.print("LISSAJOUS");
}


// ==========================================
// === PĘTLA GŁÓWNA ===
// ==========================================
void loop() {
    display.clearBuffer();
    display.setFont(u8g2_font_micro_tr);
    
    // Zmiana sceny
    if(millis() - sceneTimer > SCENE_DURATION) {
        currentScene++;
        if(currentScene > 8) currentScene = 0;
        sceneTimer = millis();
        
        // Efekt Flash
        display.setDrawColor(1);
        display.drawBox(0,0,128,128);
        display.sendBuffer();
        delay(50);
        display.setDrawColor(0); // Reset
    }
    
    // Rysowanie
    display.setDrawColor(1);
    switch(currentScene) {
        case 0: drawCube(); break;
        case 1: drawWarp(); break;
        case 2: drawSphere(); break;
        case 3: drawMatrix(); break;
        case 4: drawDNA(); break;
        case 5: drawPyramid(); break;
        case 6: drawTorus(); break;
        case 7: drawTunnel(); break;
        case 8: drawKnot(); break;
    }
    
    // Ramka
    display.drawFrame(0, 0, 128, 128);
    
    display.sendBuffer();
}