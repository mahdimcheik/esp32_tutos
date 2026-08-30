# Magnétomètre ESP32 + OLED

Petit projet PlatformIO qui transforme un ESP32 en **magnétomètre 3 axes avec affichage
en temps réel**. Un capteur à effet Hall MLX90393 mesure le champ magnétique sur les
axes X, Y et Z ; les valeurs sont affichées sur un petit écran OLED et envoyées en
parallèle sur le port série.

## Ce que fait le programme

Au démarrage (`setup()`) :

1. Ouverture du port série à 115200 bauds.
2. Initialisation du bus I2C sur les broches **21 (SDA)** et **22 (SCL)**.
3. Initialisation de l'écran OLED SSD1306 à l'adresse `0x3C`. En cas d'échec, le
   programme s'arrête (l'écran est le seul moyen de retour visuel).
4. Détection du MLX90393 : l'adresse `0x0C` est essayée en premier, puis `0x18` en
   repli (les deux existent selon la version du module). Si le capteur ne répond pas,
   le message « MLX90393 introuvable ! » s'affiche à l'écran et la boucle tourne à vide
   au lieu de bloquer.
5. Configuration du capteur : gain 2.5×, résolution 16 bits sur les trois axes,
   oversampling 3 et filtre numérique 5 — un compromis raisonnable entre bruit et
   vitesse de rafraîchissement.

Puis en boucle (`loop()`), environ 5 fois par seconde :

- Lecture des trois composantes du champ magnétique, en **microteslas (µT)**.
- Calcul de la norme du champ : `|B| = √(X² + Y² + Z²)`.
- Affichage sur l'OLED et envoi de la même ligne sur le port série.

Rendu à l'écran :

```
Champ magnetique uT
────────────────────
X:    12.34
Y:   -45.67
Z:    89.01
48.5           uT     <- la norme, en gros caractères
```

À titre de repère, le champ magnétique terrestre vaut environ **25 à 65 µT** selon la
latitude : c'est l'ordre de grandeur que l'on doit lire quand aucun aimant n'est à
proximité.

## Matériel

| Élément | Modèle | Rôle |
|---|---|---|
| Carte | ESP32 DOIT DevKit v1 | Microcontrôleur |
| Écran | OLED SSD1306 128×64, I2C | Affichage |
| Capteur | Adafruit MLX90393 | Magnétomètre 3 axes |

## Câblage

Les deux modules sont sur le **même bus I2C**, en parallèle. C'est possible parce
qu'ils ont des adresses différentes (`0x3C` pour l'écran, `0x0C` ou `0x18` pour le
capteur), donc ils ne se marchent pas dessus.

### Écran OLED SSD1306

| Broche OLED | Broche ESP32 |
|---|---|
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO **21** |
| SCL | GPIO **22** |

Adresse I2C : `0x3C` (certains modules sont en `0x3D`).

### Capteur MLX90393

| Broche MLX90393 | Broche ESP32 |
|---|---|
| VIN | 3V3 |
| GND | GND |
| SDA | GPIO **21** |
| SCL | GPIO **22** |

Adresse I2C : `0x0C` par défaut, `0x18` sur certaines cartes. Le code teste les deux.

### Schéma du bus

```
              ESP32 DOIT DevKit v1
              ┌──────────────────┐
              │                  │
       3V3 ───┤ 3V3              │
       GND ───┤ GND              │
              │       GPIO21 SDA ├───┬────────────┬───
              │       GPIO22 SCL ├──┬│───────────┬│──
              └──────────────────┘  ││           ││
                                    ││           ││
                          ┌─────────┴┴──┐  ┌─────┴┴──────┐
                          │ OLED SSD1306│  │  MLX90393   │
                          │    0x3C     │  │ 0x0C / 0x18 │
                          └─────────────┘  └─────────────┘
                          (VCC→3V3, GND→GND sur les deux)
```

### Points d'attention

- **Alimentation en 3.3 V**, pas en 5 V : l'ESP32 n'est pas tolérant 5 V sur ses
  broches I2C.
- **Résistances de pull-up** : le bus I2C en a besoin sur SDA et SCL. La plupart des
  modules OLED et Adafruit en embarquent déjà ; si le capteur n'est pas détecté,
  vérifier ce point (sinon, ajouter 4.7 kΩ vers 3V3 sur chaque ligne).
- Éloigner le MLX90393 des sources magnétiques parasites (haut-parleurs, moteurs,
  alimentations à découpage), qui faussent la mesure.

## Compilation et téléversement

```bash
pio run                # compiler
pio run -t upload      # téléverser sur l'ESP32
pio device monitor     # ouvrir le moniteur série (115200 bauds)
```

## Dépendances

Gérées automatiquement par PlatformIO (voir `platformio.ini`) :

- `adafruit/Adafruit GFX Library`
- `adafruit/Adafruit SSD1306`
- `adafruit/Adafruit MLX90393`
