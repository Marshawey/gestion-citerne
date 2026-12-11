# Gestion citerne

Système automatique de **gestion du niveau d'une citerne** à base d'**ESP32-S3** : trois capteurs à flotteur détectent le niveau d'eau, deux pompes 6 V évacuent l'eau par paliers, et une alarme (voyant + buzzer) prévient en cas de niveau critique ou de capteur défaillant. L'état est affiché en temps réel sur un écran **LCD 20×4 I²C**.

Le projet a été conçu et simulé sous **Mokxi** (fichier [`Gestion citerne.mokxi.json`](Gestion%20citerne.mokxi.json)).

> **Réalisé avec Claude (Anthropic)** : le programme Arduino ([`gestion_citerne.ino`](firmware/gestion_citerne/gestion_citerne.ino)) et la rédaction de la documentation (README, modélisation SysML, chaînes d'information et de puissance, câblage) ont été réalisés par Claude. Voir la section [Crédits](#crédits).

---

## Contenu du dépôt

| Chemin | Rôle |
|---|---|
| [`firmware/gestion_citerne/gestion_citerne.ino`](firmware/gestion_citerne/gestion_citerne.ino) | Programme Arduino de l'ESP32-S3 |
| [`Gestion citerne.mokxi.json`](Gestion%20citerne.mokxi.json) | Montage complet pour le simulateur Mokxi |
| [`docs/sysml.md`](docs/sysml.md) | Modélisation SysML complète (exigences, cas d'utilisation, BDD, IBD, états, séquence) |
| [`docs/chaine-information-puissance.md`](docs/chaine-information-puissance.md) | Chaîne d'information et chaîne de puissance détaillées |
| [`docs/cablage.md`](docs/cablage.md) | Brochage et câblage |
| [`images/`](images) | Diagrammes au format PNG |
| [`diagrams/`](diagrams) | Sources Mermaid (`.mmd`) des diagrammes |

---

## Fonctionnement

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

## Chaîne d'information et chaîne de puissance

![Chaîne d'information et chaîne de puissance](images/chaines-information-puissance.png)

<sub>Source : [`diagrams/chaines-information-puissance.mmd`](diagrams/chaines-information-puissance.mmd)</sub>


Version détaillée (flux d'énergie, grandeurs, composants) : [`docs/chaine-information-puissance.md`](docs/chaine-information-puissance.md)

---

## Aperçu SysML — Diagramme de définition de blocs (BDD)

![Diagramme de définition de blocs](images/sysml-bdd.png)

<sub>Source : [`diagrams/sysml-bdd.mmd`](diagrams/sysml-bdd.mmd)</sub>


Tous les diagrammes SysML (exigences, cas d'utilisation, IBD, machine à états, séquence) : [`docs/sysml.md`](docs/sysml.md)

---

## Utilisation

### En simulation (Mokxi)
1. Ouvrir Mokxi et importer `Gestion citerne.mokxi.json`.
2. Lancer la simulation (**Run**), puis actionner les flotteurs N1, N2, N3.

### Sur matériel réel
1. Installer le support **ESP32** dans l'IDE Arduino et la bibliothèque **LiquidCrystal_I2C**.
2. Ouvrir `firmware/gestion_citerne/gestion_citerne.ino`, sélectionner la carte *ESP32S3 Dev Module*.
3. Téléverser, puis ouvrir le moniteur série à **115200 bauds** : chaque changement d'état est tracé (`N1N2N3=110 -> Niveau 2`).

> Les pompes sont alimentées par une source 6 V **séparée** (≈ 1,5 A max par pompe, R = 4 Ω). Ne jamais les alimenter depuis la broche 5 V de l'ESP32. Les masses doivent être communes côté commande relais.

---

## Crédits

| Élément | Réalisation |
|---|---|
| Programme Arduino (`gestion_citerne.ino`) | Écrit par **Claude** (Anthropic) |
| Rédaction de la documentation (README, `docs/`) | Rédigée par **Claude** (Anthropic) |
| Diagrammes SysML et chaînes d'information / de puissance (`diagrams/`, `images/`) | Conçus et générés par **Claude** (Anthropic) |
| Montage et simulation Mokxi | Marshawey |
