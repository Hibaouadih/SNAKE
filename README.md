# Snake — C, liste chainee, SDL2, gnuplot et Matplotlib

Le jeu tourne dans une vraie fenetre SDL2. Son architecture separe l'interface, les regles du jeu et les donnees de la liste chainee.

## Architecture du projet

```text
src/
  include/        tous les fichiers d'en-tete .h
    config.h      dimensions du plateau et durees
    game.h        etat du jeu et actions
    renderer.h    interface de dessin SDL2
    reports.h     interface des graphiques et scores
    snake_list.h  structure et operations de la liste chainee
  main.c          fenetre SDL2, clavier et boucle principale
  game.c          deplacements, collisions, nourriture, pieges et boosts
  renderer_sdl.c  plateau, menus, serpent et animations dessines
  snake_list.c    ajout/retrait des maillons et recherche de collision
  reports.c       historique, gnuplot et lancement du rapport Matplotlib
  audio_sdl.c     musique et effets sonores SDL2
```

## Lancer dans VS Code sur Mac M2

Prerequis : Xcode Command Line Tools, SDL2, gnuplot et Python 3.

```sh
xcode-select --install
brew install sdl2 gnuplot python
```

Ouvrez le dossier dans VS Code puis choisissez **Terminal > Run Task... > Lancer Snake**. Cela compile tous les fichiers `src/*.c` avec les en-tetes `src/include/*.h`, puis ouvre le jeu.

Depuis le Terminal, vous pouvez aussi lancer `make` pour compiler, puis `make run` pour démarrer le jeu. `make clean` supprime l'executable.

Compilation manuelle depuis la racine du projet :

```sh
cc -std=c11 -D_DEFAULT_SOURCE -O2 -Wall -Wextra -Isrc/include src/*.c -o snake $(sdl2-config --cflags --libs) -lm
./snake
```

La musique Chiptune/Arcade et les effets de nourriture, bonus, palier et fin de partie sont generes en C avec SDL2. La piste Taarida 55 est fournie sous forme WAV dans `assets/`.

## Matplotlib

Dans VS Code, choisissez une fois **Terminal > Run Task... > Installer Matplotlib**. Le rapport s'ouvre avec **M** sur l'ecran de fin. **G** ouvre le graphique gnuplot.

## Commandes et mecanismes

- Fleches, WASD ou ZQSD : diriger le serpent.
- Espace : commencer ou rejouer; P : pause / reprise; M : musique; Echap : quitter.
- Dans le menu, 1-4 choisit une couleur de base. Les couleurs premium brillantes se debloquent a 100 points.
- Dans le menu ou pendant la partie, N ouvre le choix de musique : Chiptune, Arcade ou l'instrumental chaabi Taarida 55. Les fleches gauche/droite changent de piste et Entree confirme; M active/coupe le son.
- Le jeu demarre en plein ecran; F11 bascule entre plein ecran et fenetre.
- Sous le plateau, le panneau « Linked List » visualise la liste doublement chainee avec sa longueur, les coordonnées, la tête et la queue.
- Le booster est maintenant un orbe électrique animé. La piste Taarida 55 est une composition synthétique originale avec une percussion inspirée de la taarija.
- Les bords se traversent : le serpent reapparait de l'autre cote.
- La pomme doree vaut 30 points et reste 7 secondes.
- Les pieges rouges durent 10 secondes; les toucher termine la partie.
- Le boost bleu reste 4 secondes; le ramasser accelere le serpent pendant 6 secondes.
- La couleur du serpent evolue tous les 100 points; les palettes premium ont un halo anime.

Le record est sauvegarde dans `snake_record.txt` et l'historique dans `snake_history.csv`.
