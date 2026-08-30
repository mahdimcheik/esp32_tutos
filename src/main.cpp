#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define TFT_CS   -1
#define TFT_DC   -1
#define TFT_RST  -1

#define SCREEN_WIDTH 128 // Largeur de l'écran en pixels
#define SCREEN_HEIGHT 64 // Hauteur de l'écran en pixels (ou 32 selon le modèle)

// Adresse I2C typique : 0x3C (parfois 0x3D)
#define OLED_RESET    -1 
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
    Serial.begin(115200);

    // Initialisation I2C sur les broches 21 (SDA) et 22 (SCL)
    Wire.begin(21, 22);

    // Initialisation de l'écran (Adresse 0x3C)
    if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println(F("Echec d'initialisation de l'ecran !"));
        for(;;); // Bloque le programme en cas d'erreur
    }

    display.clearDisplay();

    // Configuration du texte
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 10);
    display.println("Nassitch bitch");

    display.setTextSize(2);
    display.setCursor(0, 30);
    display.println("Fuck you!");

    // Envoi des données du buffer vers l'écran (Indispensable !)
    display.display();
}

void loop() {
}
