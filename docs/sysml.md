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

![Diagramme de contexte](../images/sysml-contexte.png)

<sub>Source : [`diagrams/sysml-contexte.mmd`](../diagrams/sysml-contexte.mmd)</sub>


---

## 2. Diagramme des cas d'utilisation (UC)

![Diagramme des cas d'utilisation](../images/sysml-cas-utilisation.png)

<sub>Source : [`diagrams/sysml-cas-utilisation.mmd`](../diagrams/sysml-cas-utilisation.mmd)</sub>


---

## 3. Diagramme des exigences (REQ)

![Diagramme des exigences](../images/sysml-exigences.png)

<sub>Source : [`diagrams/sysml-exigences.mmd`](../diagrams/sysml-exigences.mmd)</sub>


---

## 4. Diagramme de définition de blocs (BDD)

![Diagramme de définition de blocs](../images/sysml-bdd.png)

<sub>Source : [`diagrams/sysml-bdd.mmd`](../diagrams/sysml-bdd.mmd)</sub>


---

## 5. Diagramme de blocs internes (IBD)

Flux d'**information** en bleu, flux d'**énergie** en orange.

![Diagramme de blocs internes](../images/sysml-ibd.png)

<sub>Source : [`diagrams/sysml-ibd.mmd`](../diagrams/sysml-ibd.mmd)</sub>


---

## 6. Diagramme d'états (STM)

![Diagramme d'états](../images/sysml-etats.png)

<sub>Source : [`diagrams/sysml-etats.mmd`](../diagrams/sysml-etats.mmd)</sub>


> L'état est recalculé toutes les **50 ms** à partir des trois entrées (`determinerEtat`). Toute transition directe entre deux états cohérents est aussi possible (ex. vidange rapide N3 → 0).

---

## 7. Diagramme de séquence (SD)

Scénario : l'eau monte jusqu'au niveau critique.

![Diagramme de séquence](../images/sysml-sequence.png)

<sub>Source : [`diagrams/sysml-sequence.mmd`](../diagrams/sysml-sequence.mmd)</sub>

