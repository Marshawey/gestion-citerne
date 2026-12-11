# Modélisation SysML — Gestion citerne

[← Retour au README](../README.md)

Sommaire :
1. [Diagramme de contexte](#1-diagramme-de-contexte)
2. [Diagramme des cas d'utilisation (UC)](#2-diagramme-des-cas-dutilisation-uc)
3. [Diagramme des exigences (REQ)](#3-diagramme-des-exigences-req)
4. [Diagramme de définition de blocs (BDD)](#4-diagramme-de-définition-de-blocs-bdd)
5. [Diagramme de blocs internes (IBD)](#5-diagramme-de-blocs-internes-ibd)
6. [Diagramme d'états (STM)](#6-diagramme-détats-stm)
7. [Diagramme de séquence (SD)](#7-diagramme-de-séquence-sd)

---

## 1. Diagramme de contexte

```mermaid
flowchart TB
    SYS[["«system»<br/><b>Gestion citerne</b>"]]
    U(["👤 Utilisateur / exploitant"])
    EAU(["💧 Eau de la citerne"])
    RES(["⚡ Réseau / alimentation 6 V"])
    EVAC(["🚰 Exutoire (évacuation)"])
    U ---|"lit l'état, entend l'alarme"| SYS
    EAU ---|"niveau mesuré, eau pompée"| SYS
    RES ---|"fournit l'énergie"| SYS
    SYS ---|"rejette l'eau"| EVAC
```

---

## 2. Diagramme des cas d'utilisation (UC)

```mermaid
flowchart LR
    U(["👤 Utilisateur"])
    EAU(["💧 Eau"])
    subgraph S["Système : Gestion citerne"]
        UC1(["Surveiller le niveau<br/>de la citerne"])
        UC2(["Évacuer l'eau<br/>par paliers"])
        UC3(["Afficher l'état<br/>du système"])
        UC4(["Alerter en cas de<br/>niveau critique"])
        UC5(["Détecter un défaut<br/>capteur"])
    end
    EAU --- UC1
    UC2 --- EAU
    U --- UC3
    U --- UC4
    UC2 -. "«include»" .-> UC1
    UC4 -. "«extend»" .-> UC1
    UC5 -. "«extend»" .-> UC1
    UC3 -. "«include»" .-> UC1
```

---

## 3. Diagramme des exigences (REQ)

```mermaid
requirementDiagram

    requirement REQ_0 {
        id: 0
        text: "Gerer automatiquement le niveau de la citerne"
        risk: high
        verifymethod: test
    }
    functionalRequirement REQ_1 {
        id: 1
        text: "Detecter 3 seuils de niveau N1 N2 N3"
        risk: high
        verifymethod: test
    }
    functionalRequirement REQ_2 {
        id: 2
        text: "Mettre en marche P1 des N1, puis P2 des N2"
        risk: high
        verifymethod: test
    }
    functionalRequirement REQ_3 {
        id: 3
        text: "Declencher voyant et buzzer au niveau critique N3"
        risk: high
        verifymethod: test
    }
    functionalRequirement REQ_4 {
        id: 4
        text: "Signaler une combinaison de capteurs incoherente et pomper par securite"
        risk: medium
        verifymethod: test
    }
    interfaceRequirement REQ_5 {
        id: 5
        text: "Afficher etat, pompes et alarme sur LCD 20x4"
        risk: low
        verifymethod: inspection
    }
    performanceRequirement REQ_6 {
        id: 6
        text: "Lire les capteurs toutes les 50 ms"
        risk: medium
        verifymethod: analysis
    }
    physicalRequirement REQ_7 {
        id: 7
        text: "Alimenter les pompes en 6 V DC isole de la logique 5 V / 3,3 V"
        risk: medium
        verifymethod: inspection
    }

    element Flotteurs {
        type: "Capteurs a flotteur NO"
    }
    element ESP32S3 {
        type: "Microcontroleur"
    }
    element Relais_Pompes {
        type: "2 relais + 2 pompes 6V"
    }
    element Alarme {
        type: "LED V1 + buzzer BZ1"
    }
    element LCD {
        type: "LCD2004 I2C 0x27"
    }

    REQ_0 - contains -> REQ_1
    REQ_0 - contains -> REQ_2
    REQ_0 - contains -> REQ_3
    REQ_0 - contains -> REQ_4
    REQ_0 - contains -> REQ_5
    REQ_0 - contains -> REQ_6
    REQ_0 - contains -> REQ_7
    Flotteurs - satisfies -> REQ_1
    Relais_Pompes - satisfies -> REQ_2
    Alarme - satisfies -> REQ_3
    ESP32S3 - satisfies -> REQ_4
    LCD - satisfies -> REQ_5
    ESP32S3 - satisfies -> REQ_6
    Relais_Pompes - satisfies -> REQ_7
```

---

## 4. Diagramme de définition de blocs (BDD)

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
        +wifi : non utilisé
        +determinerEtat(n1,n2,n3) EtatCiterne
        +calculerSorties(etat)
        +appliquerSorties()
        +afficherLCD()
    }
    class CapteurFlotteur {
        <<block>>
        +modele : vertical
        +contact : NO
    }
    class LCD2004_I2C {
        <<block>>
        +adresse = 0x27
        +colonnes = 20
        +lignes = 4
    }
    class Alarme {
        <<block>>
    }
    class Voyant_V1 {
        <<block>>
        +couleur : rouge
        +resistance serie = 1 kΩ
    }
    class Buzzer_BZ1 {
        <<block>>
        +frequence = 2000 Hz
    }
    class ModuleRelais {
        <<block>>
        +declenchement : HIGH
        +t_collage = 10 ms
        +t_retombee = 5 ms
    }
    class Pompe {
        <<block>>
        +tension = 6 V
        +debit = 120
        +resistance = 4 Ω
        +fcem = 0,85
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
    Alarme *-- "1" Voyant_V1
    Alarme *-- "1" Buzzer_BZ1
    SystemeGestionCiterne *-- "2" ModuleRelais : Relais1 Relais2
    SystemeGestionCiterne *-- "2" Pompe : P1 P2
    SystemeGestionCiterne *-- "1" Alimentation6V
    ESP32_S3 ..> EtatCiterne
```

---

## 5. Diagramme de blocs internes (IBD)

Flux d'**information** en bleu, flux d'**énergie** en orange.

```mermaid
flowchart LR
    classDef blk fill:#ffffff,stroke:#343a40,stroke-width:2px
    subgraph IBD["ibd [block] SystemeGestionCiterne"]
        direction LR
        N1["N1 : CapteurFlotteur"]:::blk
        N2["N2 : CapteurFlotteur"]:::blk
        N3["N3 : CapteurFlotteur"]:::blk
        MCU["mcu : ESP32_S3"]:::blk
        LCD["lcd : LCD2004_I2C"]:::blk
        ALM["alarme : Voyant V1 + Buzzer BZ1"]:::blk
        R1["relais1 : ModuleRelais"]:::blk
        R2["relais2 : ModuleRelais"]:::blk
        P1["p1 : Pompe"]:::blk
        P2["p2 : Pompe"]:::blk
        ALI["alim : Alimentation6V"]:::blk

        N1 -->|"bool · GPIO2"| MCU
        N2 -->|"bool · GPIO41"| MCU
        N3 -->|"bool · GPIO40"| MCU
        MCU -->|"I²C · SDA8/SCL9"| LCD
        MCU -->|"PWM 2 kHz · GPIO5"| ALM
        MCU -->|"cmd · GPIO1"| R1
        MCU -->|"cmd · GPIO42"| R2
        MCU -->|"5 V / GND"| R1
        MCU -->|"5 V / GND"| R2
        MCU -->|"5 V / GND"| LCD
        ALI ==>|"6 V → COM"| R1
        ALI ==>|"6 V → COM"| R2
        R1 ==>|"6 V · NO"| P1
        R2 ==>|"6 V · NO"| P2
    end

    linkStyle 0,1,2,3,4,5,6 stroke:#2f6fed,stroke-width:2px
    linkStyle 7,8,9 stroke:#adb5bd
    linkStyle 10,11,12,13 stroke:#e8590c,stroke-width:3px
```

---

## 6. Diagramme d'états (STM)

```mermaid
stateDiagram-v2
    direction LR
    [*] --> NIVEAU_0 : setup()

    NIVEAU_0 : NIVEAU_0 (bas)
    NIVEAU_0 : P1 OFF · P2 OFF · alarme OFF
    NIVEAU_1 : NIVEAU_1
    NIVEAU_1 : P1 ON · P2 OFF · alarme OFF
    NIVEAU_2 : NIVEAU_2
    NIVEAU_2 : P1 ON · P2 ON · alarme OFF
    NIVEAU_CRITIQUE : NIVEAU_CRITIQUE
    NIVEAU_CRITIQUE : P1 ON · P2 ON · alarme 200 ms
    ERREUR_NIVEAU : ERREUR_NIVEAU
    ERREUR_NIVEAU : P1 ON · P2 ON · alarme 600 ms

    NIVEAU_0 --> NIVEAU_1 : N1
    NIVEAU_1 --> NIVEAU_0 : not N1
    NIVEAU_1 --> NIVEAU_2 : N1 and N2
    NIVEAU_2 --> NIVEAU_1 : not N2
    NIVEAU_2 --> NIVEAU_CRITIQUE : N1 and N2 and N3
    NIVEAU_CRITIQUE --> NIVEAU_2 : not N3

    NIVEAU_0 --> ERREUR_NIVEAU : combinaison incohérente
    NIVEAU_1 --> ERREUR_NIVEAU : combinaison incohérente
    NIVEAU_2 --> ERREUR_NIVEAU : combinaison incohérente
    NIVEAU_CRITIQUE --> ERREUR_NIVEAU : combinaison incohérente
    ERREUR_NIVEAU --> NIVEAU_0 : combinaison cohérente
```

> L'état est recalculé toutes les **50 ms** à partir des trois entrées (`determinerEtat`). Toute transition directe entre deux états cohérents est aussi possible (ex. vidange rapide N3 → 0).

---

## 7. Diagramme de séquence (SD)

Scénario : l'eau monte jusqu'au niveau critique.

```mermaid
sequenceDiagram
    autonumber
    participant EAU as 💧 Eau
    participant F as Flotteurs N1/N2/N3
    participant MCU as ESP32-S3
    participant R as Relais 1 / 2
    participant P as Pompes P1 / P2
    participant A as Voyant + Buzzer
    participant L as LCD 20x4

    loop toutes les 50 ms
        MCU->>F: digitalRead(2, 41, 40)
        F-->>MCU: n1, n2, n3
    end

    EAU->>F: niveau atteint N1
    MCU->>R: GPIO1 = HIGH
    R->>P: P1 alimentée (6 V)
    MCU->>L: "CITERNE : NIVEAU 1"

    EAU->>F: niveau atteint N2
    MCU->>R: GPIO42 = HIGH
    R->>P: P2 alimentée (6 V)
    MCU->>L: "CITERNE : NIVEAU 2"

    EAU->>F: niveau atteint N3
    MCU->>A: tone(5, 2000 Hz) / noTone, période 200 ms
    MCU->>L: "!! NIVEAU CRITIQUE !" / "VOYANT+SIRENE: ON"

    P->>EAU: évacuation → le niveau redescend
    MCU->>A: noTone(5)
    MCU->>L: "CITERNE : NIVEAU 2"
```
