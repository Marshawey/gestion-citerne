# Câblage

[← Retour au README](../README.md)

## Brochage ESP32-S3

| GPIO | Sens | Composant | Remarque |
|:-:|:-:|---|---|
| 2 | Entrée | Flotteur **N1** (bas) | `INPUT_PULLUP`, contact NO vers GND |
| 41 | Entrée | Flotteur **N2** (milieu) | `INPUT_PULLUP`, contact NO vers GND |
| 40 | Entrée | Flotteur **N3** (critique) | `INPUT_PULLUP`, contact NO vers GND |
| 1 | Sortie | Relais 1 → Pompe **P1** | Actif à l'état haut |
| 42 | Sortie | Relais 2 → Pompe **P2** | Actif à l'état haut |
| 5 | Sortie | Buzzer **BZ1** + Voyant **V1** (via R 1 kΩ) | `tone()` 2 kHz |
| 8 | I²C SDA | LCD 2004 | Adresse 0x27 |
| 9 | I²C SCL | LCD 2004 | |
| 5V | Alim | LCD, bobines des relais | |
| GND | Masse | Commune logique | |

## Circuit de puissance

```mermaid
flowchart LR
    V6(["+6 V"]) --> C1["Relais 1<br/>COM → NO"] --> P1["Pompe P1<br/>V+ / V−"] --> G(["GND 6 V"])
    V6 --> C2["Relais 2<br/>COM → NO"] --> P2["Pompe P2<br/>V+ / V−"] --> G
    E1["ESP32 GPIO1"] -.->|IN| C1
    E2["ESP32 GPIO42"] -.->|IN| C2
```

## Nomenclature

| Repère | Composant | Qté | Valeur / modèle |
|---|---|:-:|---|
| U1 | ESP32-S3 DevKit | 1 | rev 1.0 |
| N1, N2, N3 | Capteur de niveau à flotteur vertical | 3 | Contact NO |
| LCD | Afficheur LCD 2004 + module I²C | 1 | 0x27 |
| V1 | LED rouge | 1 | — |
| R2 | Résistance | 1 | 1 kΩ, 1/4 W |
| BZ1 | Buzzer | 1 | — |
| K1, K2 | Module relais 5 V | 2 | Déclenchement HIGH |
| P1, P2 | Pompe à eau | 2 | 6 V, R = 4 Ω |
| — | Alimentation DC | 1 | 6 V |
| — | Breadboard mini | 3 | — |
