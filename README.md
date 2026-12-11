# 💧 Gestion citerne

Système automatique de **gestion du niveau d'une citerne** à base d'**ESP32-S3** : trois capteurs à flotteur détectent le niveau d'eau, deux pompes 6 V évacuent l'eau par paliers, et une alarme (voyant + buzzer) prévient en cas de niveau critique ou de capteur défaillant. L'état est affiché en temps réel sur un écran **LCD 20×4 I²C**.

Le projet a été conçu et simulé sous **Mokxi** (fichier [`Gestion citerne.mokxi.json`](Gestion%20citerne.mokxi.json)).

---

## 📂 Contenu du dépôt

| Chemin | Rôle |
|---|---|
| [`firmware/gestion_citerne/gestion_citerne.ino`](firmware/gestion_citerne/gestion_citerne.ino) | Programme Arduino de l'ESP32-S3 |
| [`Gestion citerne.mokxi.json`](Gestion%20citerne.mokxi.json) | Montage complet pour le simulateur Mokxi |
| [`docs/sysml.md`](docs/sysml.md) | Modélisation SysML complète (exigences, cas d'utilisation, BDD, IBD, états, séquence) |
| [`docs/chaine-information-puissance.md`](docs/chaine-information-puissance.md) | Chaîne d'information et chaîne de puissance détaillées |
| [`docs/cablage.md`](docs/cablage.md) | Brochage et câblage |

---

## ⚙️ Fonctionnement

| N1 | N2 | N3 | État | Pompe P1 | Pompe P2 | Alarme (voyant V1 + buzzer BZ1) | LCD |
|:-:|:-:|:-:|---|:-:|:-:|---|---|
| 0 | 0 | 0 | Niveau 0 (bas) | OFF | OFF | OFF | `CITERNE : NIVEAU 0` |
| 1 | 0 | 0 | Niveau 1 | **ON** | OFF | OFF | `CITERNE : NIVEAU 1` |
| 1 | 1 | 0 | Niveau 2 | **ON** | **ON** | OFF | `CITERNE : NIVEAU 2` |
| 1 | 1 | 1 | Niveau critique | **ON** | **ON** | Clignotement rapide (200 ms) | `!! NIVEAU CRITIQUE !` |
| autre | | | Erreur capteur | **ON** | **ON** | Clignotement lent (600 ms) | `!! ERREUR NIVEAU !!` / `VERIFIER CAPTEUR` |

> 1 = flotteur actionné (contact NO fermé → entrée à 0 V grâce au `INPUT_PULLUP`).
> En cas de combinaison incohérente (ex. N2 sans N1), le système se place en **sécurité** : les deux pompes tournent et l'alarme signale un défaut capteur.

---

## 🔗 Chaîne d'information et chaîne de puissance

```mermaid
flowchart TB
    classDef info fill:#e8f1ff,stroke:#2f6fed,color:#0b2a6b
    classDef puis fill:#fff1e6,stroke:#e8590c,color:#5c2200
    classDef mo fill:#e6fcf5,stroke:#0ca678,color:#063d2c
    classDef ext fill:#f1f3f5,stroke:#868e96,color:#212529

    subgraph CI["🧠 CHAÎNE D'INFORMATION"]
        direction LR
        NIV(["Niveau d'eau<br/>dans la citerne"]):::ext
        ACQ["<b>ACQUÉRIR</b><br/>3 capteurs à flotteur<br/>N1 · N2 · N3 (contact NO)"]:::info
        TRA["<b>TRAITER</b><br/>ESP32-S3<br/>machine à états"]:::info
        COM["<b>COMMUNIQUER</b><br/>LCD 20×4 I²C<br/>Voyant V1 + Buzzer BZ1"]:::info
        UTIL(["Utilisateur"]):::ext
        NIV -.->|"grandeur<br/>physique"| ACQ
        ACQ -->|"GPIO 2 · 41 · 40<br/>signaux logiques"| TRA
        TRA -->|"I²C SDA 8 / SCL 9<br/>GPIO 5"| COM
        COM -.->|"messages visuels<br/>& sonores"| UTIL
    end

    subgraph CP["⚡ CHAÎNE DE PUISSANCE"]
        direction LR
        ALI["<b>ALIMENTER</b><br/>Source 6 V DC<br/>(+ 5 V logique)"]:::puis
        DIS["<b>DISTRIBUER</b><br/>2 modules relais<br/>Relais 1 · Relais 2"]:::puis
        CON["<b>CONVERTIR</b><br/>2 pompes 6 V<br/>P1 · P2"]:::puis
        TRS["<b>TRANSMETTRE</b><br/>Tuyaux /<br/>canalisations"]:::puis
        AGI["<b>AGIR</b><br/>Évacuer l'eau<br/>de la citerne"]:::puis
        MOE(["Eau dans la citerne<br/>(niveau haut)"]):::mo
        MOS(["Eau évacuée<br/>(niveau maîtrisé)"]):::mo
        ALI -->|"énergie électrique<br/>6 V"| DIS
        DIS -->|"énergie électrique<br/>distribuée"| CON
        CON -->|"énergie<br/>hydraulique"| TRS
        TRS --> AGI
        MOE ==> AGI ==> MOS
    end

    CI ==>|"ORDRES : GPIO 1 → Relais 1 · GPIO 42 → Relais 2"| CP
```

👉 Version détaillée (flux d'énergie, grandeurs, composants) : [`docs/chaine-information-puissance.md`](docs/chaine-information-puissance.md)

---

## 🧩 Aperçu SysML — Diagramme de définition de blocs (BDD)

```mermaid
classDiagram
    direction TB
    class SystemeGestionCiterne {
        <<block>>
        +etat : EtatCiterne
        +periodeLecture = 50 ms
    }
    class ESP32_S3 {
        <<block>>
        +GPIO 1,2,5,8,9,40,41,42
        +determinerEtat()
        +calculerSorties()
        +appliquerSorties()
        +afficherLCD()
    }
    class CapteurFlotteur {
        <<block>>
        +contact : NO
        +broche : INPUT_PULLUP
    }
    class LCD2004_I2C {
        <<block>>
        +adresse = 0x27
        +taille = 20x4
    }
    class Alarme {
        <<block>>
        +voyant V1 rouge + R 1 kΩ
        +buzzer BZ1 2 kHz
    }
    class ModuleRelais {
        <<block>>
        +declenchement : HIGH
        +commande 5 V
    }
    class Pompe {
        <<block>>
        +tension = 6 V
        +debit = 120
        +resistance = 4 Ω
    }
    class Alimentation6V {
        <<block>>
        +tension = 6 V DC
    }
    class EtatCiterne {
        <<enumeration>>
        NIVEAU_0
        NIVEAU_1
        NIVEAU_2
        NIVEAU_CRITIQUE
        ERREUR_NIVEAU
    }

    SystemeGestionCiterne *-- "1" ESP32_S3
    SystemeGestionCiterne *-- "3" CapteurFlotteur : N1 N2 N3
    SystemeGestionCiterne *-- "1" LCD2004_I2C
    SystemeGestionCiterne *-- "1" Alarme
    SystemeGestionCiterne *-- "2" ModuleRelais
    SystemeGestionCiterne *-- "2" Pompe : P1 P2
    SystemeGestionCiterne *-- "1" Alimentation6V
    ESP32_S3 ..> EtatCiterne
```

👉 Tous les diagrammes SysML (exigences, cas d'utilisation, IBD, machine à états, séquence) : [`docs/sysml.md`](docs/sysml.md)

---

## 🚀 Utilisation

### En simulation (Mokxi)
1. Ouvrir Mokxi et importer `Gestion citerne.mokxi.json`.
2. Lancer la simulation (**Run**), puis actionner les flotteurs N1, N2, N3.

### Sur matériel réel
1. Installer le support **ESP32** dans l'IDE Arduino et la bibliothèque **LiquidCrystal_I2C**.
2. Ouvrir `firmware/gestion_citerne/gestion_citerne.ino`, sélectionner la carte *ESP32S3 Dev Module*.
3. Téléverser, puis ouvrir le moniteur série à **115200 bauds** : chaque changement d'état est tracé (`N1N2N3=110 -> Niveau 2`).

> ⚠️ Les pompes sont alimentées par une source 6 V **séparée** (≈ 1,5 A max par pompe, R = 4 Ω). Ne jamais les alimenter depuis la broche 5 V de l'ESP32. Les masses doivent être communes côté commande relais.
