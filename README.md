<div align="center">

# 🐍 Snake Evolution

**Le Snake classique, revisité en C avec SDL2, propulsé par une liste doublement chaînée.**

![C11](https://img.shields.io/badge/C-C11-00599C?logo=c&logoColor=white)
![SDL2](https://img.shields.io/badge/SDL-2-173354)
![Python](https://img.shields.io/badge/Rapports-Matplotlib-3776AB?logo=python&logoColor=white)
![Plateformes](https://img.shields.io/badge/Windows%20%7C%20macOS%20%7C%20Linux-lightgrey)

[Fonctionnalités](#-fonctionnalités) • [Installation](#-installation) • [Commandes](#-commandes) • [Liste chaînée](#-au-cœur-du-jeu--la-liste-chaînée) • [Équipe](#-équipe)

</div>

---

## 🎯 À propos

Snake Evolution est un jeu de bureau développé en équipe à l'**ENSA Oujda** (Génie Informatique). Son objectif : mettre en pratique les **structures de données**, la **gestion de la mémoire** et la **programmation modulaire** dans un projet concret et jouable.

## ✨ Fonctionnalités

| | |
|---|---|
| 🖥️ **Affichage** | Fenêtre SDL2, plein écran ou fenêtré |
| 🔗 **Visualisation** | Panneau « Linked List » en direct : longueur, coordonnées, tête, queue |
| 🌀 **Bords traversables** | Le serpent réapparaît de l'autre côté |
| 🍎 **Pomme dorée** | 30 points, disponible 7 secondes |
| ⚠️ **Pièges** | Actifs 10 secondes, les toucher termine la partie |
| ⚡ **Boost** | Accélère le serpent pendant 6 secondes |
| 🎨 **Couleurs** | Évoluent tous les 100 points, palettes premium avec halo |
| 🎵 **Audio** | Chiptune, Arcade, Taarida 55 et effets sonores |
| 📊 **Statistiques** | Record, historique, graphiques gnuplot et Matplotlib |

## 🚀 Installation

### 1. Cloner le projet

```bash
git clone https://github.com/Hibaouadih/snake-evolution.git
cd snake-evolution
```

### 2. Compiler et lancer

<details open>
<summary><b>Windows (terminal MSYS2 UCRT64)</b></summary>

```bash
pacman -S make mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-SDL2
make
./snake.exe
```
</details>

<details>
<summary><b>macOS</b></summary>

```bash
xcode-select --install
brew install sdl2
make run
```
</details>

<details>
<summary><b>Linux (Debian / Ubuntu)</b></summary>

```bash
sudo apt install build-essential libsdl2-dev
make run
```
</details>

## 🎮 Commandes

| Touche | Action |
|---|---|
| Flèches / WASD / ZQSD | Diriger le serpent |
| Espace | Commencer ou rejouer |
| P | Pause / reprise |
| 1 à 4 (menu) | Choisir la couleur |
| N | Choisir la musique (← → puis Entrée) |
| M | Activer / couper le son |
| M (écran de fin) | Rapport Matplotlib |
| G | Graphique gnuplot |
| F11 | Plein écran / fenêtre |
| Échap | Quitter |

## 🔗 Au cœur du jeu : la liste chaînée

Chaque segment du serpent est un maillon qui contient sa position et deux pointeurs, `prev` et `next`.

```mermaid
flowchart LR
    T["Tête (x, y)"] <--> A["Segment (x, y)"] <--> B["Segment (x, y)"] <--> Q["Queue (x, y)"]
```

| Action du jeu | Opération sur la liste |
|---|---|
| Avancer | Ajout en tête, retrait en queue |
| Manger | Ajout en tête, la queue est conservée |
| Détecter une collision | Parcours de la liste |
| Recommencer | Libération de tous les maillons |

## 🗂️ Architecture

```text
.
├── assets/                   ressources audio
├── src/
│   ├── main.c                fenêtre, clavier, boucle principale
│   ├── game.c                déplacements, collisions, bonus et pièges
│   ├── renderer_sdl.c        plateau, menus et animations
│   ├── snake_list.c          liste chaînée du serpent
│   ├── reports.c             historique et graphiques
│   ├── audio_sdl.c           musique et effets sonores
│   └── include/              uniquement les en-têtes
│       ├── audio.h
│       ├── config.h
│       ├── game.h
│       ├── renderer.h
│       ├── reports.h
│       └── snake_list.h
├── matplotlib_report.py      rapport des scores
├── requirements.txt
└── Makefile
```

## 📊 Rapport des scores (facultatif)

Nécessite Python 3 et Matplotlib. Après avoir joué quelques parties (macOS / Linux) :

```bash
python3 -m venv .venv
.venv/bin/python -m pip install -r requirements.txt
.venv/bin/python matplotlib_report.py
```

Le graphique est enregistré dans `snake_report.png`. Le graphique de la touche **G** nécessite en plus gnuplot.

## 👥 Équipe

Projet réalisé à quatre, dont [Hiba Ouadih](https://github.com/Hibaouadih).
