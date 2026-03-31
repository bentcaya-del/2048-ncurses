# 2048 — Terminal (ncurses)

A terminal-based implementation of the 2048 game, written in C using the ncurses library.  
*Implémentation du jeu 2048 dans le terminal, développée en C avec la bibliothèque ncurses.*

---

## 🎮 Demo
```
====== 2048 ======
Score: 512

+------+------+------+------+
|    4 |   16 |      |    2 |
+------+------+------+------+
|  128 |    8 |   32 |      |
+------+------+------+------+
|      |    2 |    4 |   64 |
+------+------+------+------+
|    2 |      |      |    8 |
+------+------+------+------+

fleches = deplacer  |  q = quitter
```

---

## 🇫🇷 Français

### Description
Jeu 2048 jouable dans le terminal. Le but est de fusionner les tuiles pour atteindre la tuile 2048.  
Projet réalisé dans le cadre d'un TP de C et algorithmique en L1 Maths-Informatique.

### Prérequis
- GCC
- Bibliothèque ncurses
```bash
sudo apt install libncurses5-dev   # Linux
```

### Compilation et lancement
```bash
gcc main.c -o 2048 -lncurses
./2048
```

### Contrôles
| Touche | Action |
|--------|--------|
| ⬆ ⬇ ⬅ ➡ | Déplacer les tuiles |
| `q` | Quitter |

### Fonctionnalités
- Grille 4x4 avec affichage des traits
- Fusion des tuiles et calcul du score
- Détection de game over (même si la grille est pleine mais sans fusion possible)
- Deux tuiles générées au démarrage

---

## 🇬🇧 English

### Description
A playable 2048 game in the terminal. Merge tiles to reach 2048.  
Made as a C and algorithms assignment in my first year of a Maths & Computer Science degree.

### Requirements
- GCC
- ncurses library
```bash
sudo apt install libncurses5-dev   # Linux
```

### Build & Run
```bash
gcc main.c -o 2048 -lncurses
./2048
```

### Controls
| Key | Action |
|-----|--------|
| ⬆ ⬇ ⬅ ➡ | Move tiles |
| `q` | Quit |

### Features
- 4x4 grid with border display
- Tile merging and score tracking
- Game over detection (including when no merges are possible)
- Two tiles spawned at start

---

## 👩‍💻 Author
BEN-TCHICHIA Aya — L1 Maths-Informatique
