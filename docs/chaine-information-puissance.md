# Chaîne d'information et chaîne de puissance

[← Retour au README](../README.md)

**Fonction globale :** *Maintenir le niveau d'eau de la citerne sous le seuil critique en évacuant l'eau automatiquement.*

- **Matière d'œuvre entrante :** eau dans la citerne (niveau haut)
- **Matière d'œuvre sortante :** eau évacuée, niveau maîtrisé
- **Valeur ajoutée :** prévention du débordement, information de l'utilisateur

---

## Vue d'ensemble

![Chaîne d'information et chaîne de puissance](../images/chaines-information-puissance.png)

<sub>Source : [`diagrams/chaines-information-puissance.mmd`](../diagrams/chaines-information-puissance.mmd)</sub>


> Les **ordres** de l'ESP32-S3 (TRAITER) commandent les relais (DISTRIBUER). En évacuant l'eau, la chaîne de puissance fait baisser le niveau mesuré par la chaîne d'information : c'est une **boucle de régulation tout-ou-rien**.

---

## Chaîne d'information — détail

| Fonction | Composant | Entrée | Sortie | Broches ESP32-S3 |
|---|---|---|---|---|
| **Acquérir** | 3 capteurs à flotteur verticaux, contact NO (N1, N2, N3) | Niveau d'eau | Signal logique (0 V = seuil atteint, `INPUT_PULLUP`) | N1 → GPIO 2 · N2 → GPIO 41 · N3 → GPIO 40 |
| **Traiter** | ESP32-S3 + `gestion_citerne.ino` | 3 bits n1 n2 n3 | État (`NIVEAU_0`…`ERREUR_NIVEAU`), ordres pompes et alarme | — |
| **Communiquer** | LCD 2004 I²C (adresse 0x27) | Trames I²C | Texte sur 3 lignes | SDA → GPIO 8 · SCL → GPIO 9 |
| | Voyant rouge V1 (+ R = 1 kΩ) et buzzer BZ1 | Signal 2 kHz haché | Lumière clignotante + son | GPIO 5 |
| | Liaison série USB | `Serial.printf` | Trace `N1N2N3=xyz -> état` | USB (115200 bauds) |

## Chaîne de puissance — détail

| Fonction | Composant | Énergie entrante | Énergie sortante | Caractéristiques |
|---|---|---|---|---|
| **Alimenter** | Source 6 V DC (VCC1 / GND1) | Réseau / batterie | Électrique 6 V | Courant max ≈ 2 × 1,5 A |
| **Distribuer** | 2 modules relais (Relais 1, Relais 2) | Électrique 6 V (COM) | Électrique 6 V sur NO | Bobine 5 V, déclenchement HIGH, collage 10 ms / retombée 5 ms |
| **Convertir** | 2 pompes à eau 6 V (P1, P2) | Électrique | Hydraulique | R = 4 Ω (I démarrage ≈ 1,5 A), débit 120, fcem 0,85 |
| **Transmettre** | Tuyaux | Hydraulique | Hydraulique | — |
| **Agir** | Effecteur : eau évacuée | — | Niveau de la citerne qui baisse | P1 dès N1, P2 en renfort dès N2 |

---

## Lien entre les deux chaînes

![Lien entre les deux chaînes](../images/lien-chaines.png)

<sub>Source : [`diagrams/lien-chaines.mmd`](../diagrams/lien-chaines.mmd)</sub>


Les **ordres** issus de la chaîne d'information (signaux 3,3 V faible puissance) pilotent les **relais**, qui sont l'interface entre les deux chaînes : ils commutent l'énergie 6 V de forte intensité vers les pompes, en isolant galvaniquement le microcontrôleur.
