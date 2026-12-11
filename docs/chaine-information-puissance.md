# Chaîne d'information et chaîne de puissance

[← Retour au README](../README.md)

**Fonction globale :** *Maintenir le niveau d'eau de la citerne sous le seuil critique en évacuant l'eau automatiquement.*

- **Matière d'œuvre entrante :** eau dans la citerne (niveau haut)
- **Matière d'œuvre sortante :** eau évacuée, niveau maîtrisé
- **Valeur ajoutée :** prévention du débordement, information de l'utilisateur

---

## Vue d'ensemble

```mermaid
flowchart TB
    classDef info fill:#e8f1ff,stroke:#2f6fed,stroke-width:2px,color:#0b2a6b
    classDef puis fill:#fff1e6,stroke:#e8590c,stroke-width:2px,color:#5c2200
    classDef mo fill:#e6fcf5,stroke:#0ca678,stroke-width:2px,color:#063d2c
    classDef ext fill:#f8f9fa,stroke:#868e96,stroke-dasharray:4 3,color:#212529

    subgraph CI["🧠 CHAÎNE D'INFORMATION"]
        direction LR
        IN_I(["Niveau d'eau<br/>(grandeur physique)"]):::ext
        OUT_I(["Utilisateur<br/>(info visuelle & sonore)"]):::ext
        IN_I -.-> ACQ
        COM -.-> OUT_I
        ACQ["<b>ACQUÉRIR</b><br/>Capteurs à flotteur<br/>N1 · N2 · N3<br/><i>contact NO</i>"]:::info
        TRA["<b>TRAITER</b><br/>ESP32-S3<br/><i>programme Arduino<br/>machine à 5 états</i>"]:::info
        COM["<b>COMMUNIQUER</b><br/>LCD 20×4 I²C (0x27)<br/>Voyant rouge V1<br/>Buzzer BZ1 2 kHz<br/>Moniteur série 115200"]:::info
        ACQ -->|"3 signaux logiques<br/>0 V = seuil atteint"| TRA
        TRA -->|"trames I²C<br/>signal PWM"| COM
    end

    subgraph CP["⚡ CHAÎNE DE PUISSANCE"]
        direction LR
        MOE(["💧 Eau dans<br/>la citerne"]):::mo
        MOS(["🚰 Eau<br/>évacuée"]):::mo
        ALI["<b>ALIMENTER</b><br/>Alimentation 6 V DC<br/><i>(5 V USB pour la logique)</i>"]:::puis
        DIS["<b>DISTRIBUER</b><br/>2 modules relais<br/>COM → NO<br/><i>commande 5 V, actif HIGH</i>"]:::puis
        CON["<b>CONVERTIR</b><br/>2 pompes 6 V DC<br/>P1 · P2<br/><i>électrique → hydraulique</i>"]:::puis
        TRS["<b>TRANSMETTRE</b><br/>Tuyaux<br/>canalisations"]:::puis
        AGI["<b>AGIR</b><br/>Évacuer l'eau<br/>hors de la citerne"]:::puis
        ALI -->|"énergie électrique<br/>6 V"| DIS
        DIS -->|"énergie électrique<br/>distribuée"| CON
        CON -->|"énergie hydraulique<br/>(débit, pression)"| TRS
        TRS -->|"eau en<br/>mouvement"| AGI
        MOE ==>|"matière d'œuvre"| AGI
        AGI ==> MOS
    end

    CI ==>|"ORDRES : GPIO1 → Relais 1 · GPIO42 → Relais 2"| CP
```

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

```mermaid
flowchart LR
    classDef info fill:#e8f1ff,stroke:#2f6fed,color:#0b2a6b
    classDef puis fill:#fff1e6,stroke:#e8590c,color:#5c2200
    MCU["ESP32-S3<br/>(TRAITER)"]:::info
    R1["Relais 1"]:::puis
    R2["Relais 2"]:::puis
    P1["Pompe P1"]:::puis
    P2["Pompe P2"]:::puis
    V6["6 V DC"]:::puis
    MCU -->|"GPIO1 HIGH si N1"| R1
    MCU -->|"GPIO42 HIGH si N2"| R2
    V6 ==> R1 ==> P1
    V6 ==> R2 ==> P2
```

Les **ordres** issus de la chaîne d'information (signaux 3,3 V faible puissance) pilotent les **relais**, qui sont l'interface entre les deux chaînes : ils commutent l'énergie 6 V de forte intensité vers les pompes, en isolant galvaniquement le microcontrôleur.
