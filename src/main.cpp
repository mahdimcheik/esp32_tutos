#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_MLX90393.h>

#define SCREEN_WIDTH 128 // Largeur de l'écran en pixels
#define SCREEN_HEIGHT 64 // Hauteur de l'écran en pixels (ou 32 selon le modèle)

#define I2C_SDA 21
#define I2C_SCL 22

// Adresse I2C typique : 0x3C (parfois 0x3D)
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

Adafruit_MLX90393 mlx = Adafruit_MLX90393();
bool mlxOk = false;

void setup() {
    Serial.begin(115200);

    // Initialisation I2C sur les broches 21 (SDA) et 22 (SCL)
    Wire.begin(I2C_SDA, I2C_SCL);

    // Initialisation de l'écran (Adresse 0x3C)
    if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println(F("Echec d'initialisation de l'ecran !"));
        for(;;); // Bloque le programme en cas d'erreur
    }

    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println(F("Init MLX90393..."));
    display.display();

    // Le MLX90393 partage le meme bus I2C. Adresse 0x0C ou 0x18 selon le module.
    mlxOk = mlx.begin_I2C(0x0C, &Wire) || mlx.begin_I2C(0x18, &Wire);

    if (!mlxOk) {
        Serial.println(F("MLX90393 introuvable !"));
        display.clearDisplay();
        display.setCursor(0, 0);
        display.println(F("MLX90393"));
        display.println(F("introuvable !"));
        display.println(F("Verifier cablage"));
        display.display();
        return;
    }

    // Configuration du capteur
    mlx.setGain(MLX90393_GAIN_2_5X);
    mlx.setResolution(MLX90393_X, MLX90393_RES_16);
    mlx.setResolution(MLX90393_Y, MLX90393_RES_16);
    mlx.setResolution(MLX90393_Z, MLX90393_RES_16);
    mlx.setOversampling(MLX90393_OSR_3);
    mlx.setFilter(MLX90393_FILTER_5);

    Serial.println(F("MLX90393 pret"));
}

void loop() {
    if (!mlxOk) {
        delay(1000);
        return;
    }

    float x, y, z;
    if (!mlx.readData(&x, &y, &z)) {
        Serial.println(F("Erreur de lecture"));
        display.clearDisplay();
        display.setTextSize(1);
        display.setCursor(0, 0);
        display.println(F("Erreur lecture"));
        display.display();
        delay(500);
        return;
    }

    // Norme du champ magnetique (uT)
    float norme = sqrtf(x*x + y*y + z*z);

    Serial.printf("X: %.2f uT  Y: %.2f uT  Z: %.2f uT  |B|: %.2f uT\n", x, y, z, norme);

    display.clearDisplay();

    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println(F("Champ magnetique uT"));
    display.drawFastHLine(0, 10, SCREEN_WIDTH, SSD1306_WHITE);

    display.setCursor(0, 15);
    display.printf("X: %8.2f", x);
    display.setCursor(0, 25);
    display.printf("Y: %8.2f", y);
    display.setCursor(0, 35);
    display.printf("Z: %8.2f", z);

    display.setTextSize(2);
    display.setCursor(0, 48);
    display.printf("%.1f", norme);
    display.setTextSize(1);
    display.setCursor(SCREEN_WIDTH - 18, 55);
    display.print(F("uT"));

    display.display();

    delay(200);
}
