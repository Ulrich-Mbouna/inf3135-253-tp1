# Travail pratique 1: Mise en place de l'application `tempo`

## Description

Ce projet a pour but de concevoir les bases d'une application nommée `tempo` 
qui permet de manipuler des séries temporelles (aussi appelées séries 
chronologiques), c'est-à-dire « une suite de valeurs numériques 
représentant l'évolution d'une quantité spécifique au cours du temps ».

Le programme doit être capable de lire une série temporelle à partir de 
l'entrée standard (stdin), puis afficher sur la sortie standard (stdout)
différentes informations à propos de cette série temporelle en fonction de la
sous commande choisie.

On pourra donc utiliser la commande `tempo` à laquelle on pourra associer
plusieurs sous commandes parmi les suivantes :

- `help` lorsque le programme est lancé avec la sous commande help, un manuel
  d'utilisation est affiché sur la sortie standard afin de donner des 
  directives d'utilisation du programme et le format des inputs souhaité 
  pour le bon fonctionnement.
- `show` affiche la série temporelle sur la sortie standard dans un format
  différent de celui considéré lors de la lecture. Plus précisément, il doit 
  afficher en ordre chronologique chacune des observations, en commençant 
  par l'horodate de l'observation, suivie par la valeur observée, en 
  utilisant une espace comme séparateur.
- `describe` affiche différentes informations à propos de la série 
  temporelle tel que : 
  - `domaine` : le plus petit intervalle temporel entre toutes les horodates 
    des observations de la série temporelle.
  - `codomaine` : le plus petit intervalle entre toutes les valeurs 
    observées de la série temporelle.
  - `taille` : le nombre d'observations dans la série temporelle.
  - `durée` : la différence entre la plus grande et la plus petite 
    horodate des observations de la série temporelle exprimée en secondes.
  - `amplitude` : la différence entre la plus grande et la plus petite 
    valeur observée de la série temporelle.

En cas de mauvaise saisie de la commande ou de l'input, des messages
d'erreur  sont affichés sur la sortie d'erreur afin de guider l'utilisateur.

Ce projet est réalisé dans le cadre du cours INF3135 - Construction et
maintenance de logiciels à l'Université du Québec à Montréal (UQAM) enseigné
par Alexandre Blondin Massé durant la session d'automne 2025.


Une description plus détaillée du sujet de ce projet est disponible sur le  
dépôt Gitlab [sujet du travail](sujet.md).

## Auteur

Mbouna Songwa Ulrich Stanislas (MBOU23309701)

## Fonctionnement

Le projet est un programme en C qui s'exécute en ligne de commande. Pour le
faire fonctionner, il est nécessaire de suivre les étapes suivantes :

1. `compilation` : Pour compiler le programme, il faut utiliser la commande 
   `make` dans le terminal. Cette commande utilise le fichier `Makefile` pour 
   compiler le code source et générer l'exécutable nommé `tempo`. Une fois 
   la compilation terminée, un fichier exécutable `tempo` sera créé dans le 
   dossier `bin` du répertoire courant.
    ```sh
    $ make
    ```

2. `exécution` : Pour exécuter le programme, il faut utiliser la commande 
`./bin/tempo subcommand` 
   dans le terminal où `subcommand` est la sous commande que vous souhaitez 
   exécuter parmi celles énoncées plus haut. Cette commande lance 
   l'exécutable `tempo` et permet d'interagir avec le programme via la ligne 
   de commande. 

   ```sh
    $ ./bin/tempo help
    $ ./bin/tempo show
    $ ./bin/tempo describe
   ```
   Les deux dernières commande (`show` et `describe`) demanderons de saisir 
   des données représentant des observations de la série temporelle au 
   format indiqué dans le manuel d'utilisation.

   Concernant le format des données en entrée, pour les sous commandes `show` et
   `describe`, une première ligne contenant la date de référence au format
   `AAAA-mm-JJTHH:MM:SS` doit être saisie, suivie de plusieurs lignes 
   contenant chacune une observation au format `OFFSET VALUE` où `OFFSET` est
   le nombre de secondes écoulées depuis la date de référence et `VALUE` est
   la valeur observée à cette horodate. Par exemple, pour une date de
   référence `2023-10-01T12:00:00` et deux observations, la première à
   l'horodate `2023-10-01T12:30:00` avec une valeur de `5` et la
   deuxième à l'horodate `2023-10-01T13:00:00` avec une valeur de `10`,
   l'input à saisir serait le suivant :

    ```
   2023-10-01T12:00:00
   1800 5
   3600 10
   ```

  On obtiendra en sortie de cette saisie, pour la sous commande `show` :

   ```
   2023-10-01T12:30:00 5
   2023-10-01T13:00:00 10
   ```

   Et pour la sous commande `describe` :

   ```
   Domain: [2023-10-01T12:00:00, 2023-10-01T13:00:00]
   Codomain: [5, 10]
   Size: 2
   Duration: 3600
   Amplitude: 5
   ```

   Lorsqu'aucunes de ces règles ne sont respectées, le programme affiche des messages d'erreur appropriés. Tous cas d'erreurs prévus sont testés dans la suite de tests automatiques et tous a été géré.
## Tests

Pour lancer la suite de tests automatiques, il faut utiliser la commande
`make test` dans le terminal. Cette commande utilise le fichier `Makefile` pour
compiler et exécuter les tests définis dans le répertoire `bats`. Une fois
la commande exécutée, vous devriez voir les résultats des tests s'afficher
dans le terminal.

```sh
$ make test
```

Une fois cette commande exécutée, vous devriez voir les résultats des tests s'afficher
dans le terminal, indiquant si les tests ont réussi ou échoué.

    mbou23309701@msus:~/Documents/INF3135/TPs/TP1/inf3135-253-tp1$ make test
    make build -C src
    make[1] : on entre dans le répertoire « /home/mbou23309701/Documents/INF3135/TPs/TP1/inf3135-253-tp1/src »
    make[1]: Rien à faire pour « build ».
    make[1] : on quitte le répertoire « /home/mbou23309701/Documents/INF3135/TPs/TP1/inf3135-253-tp1/src »
    mkdir -p bin
    cp src/tempo bin/tempo
    make test -C bats
    make[1] : on entre dans le répertoire « /home/mbou23309701/Documents/INF3135/TPs/TP1/inf3135-253-tp1/bats »
    bats-core/bin/bats test_tempo.bats
    test_tempo.bats
    ✓ tempo help shows the help
    ✓ tempo help mentions the describe subcommand
    ✓ tempo help mentions the help subcommand
    ✓ tempo help mentions the show subcommand
    ✓ tempo without subcommand returns an error
    ✓ tempo with unrecognized subcommand returns an error
    
    6 tests, 0 failures
    
    bats-core/bin/bats test_input.bats
    test_input.bats
    ✓ tempo show with datetime missing the character T returns an error
    ✓ tempo show with wrong character in date returns an error
    ✓ tempo show with wrong character in time returns an error
    ✓ tempo show with wrong day returns an error
    ✓ tempo show with wrong month returns an error
    ✓ tempo show with wrong year returns an error
    ✓ tempo show with wrong character in observation returns an error
    ✓ tempo show with wrong offset format returns an error
    ✓ tempo show with wrong value format returns an error
    ✓ tempo show with negative offset format returns an error
    
    10 tests, 0 failures
    
    bats-core/bin/bats test_describe.bats
    test_describe.bats
    ✓ tempo describe with empty timeseries displays the domain
    ✓ tempo describe with timeseries of size 1 displays the domain
    ✓ tempo describe with chronological timeseries of size 2 displays the domain
    ✓ tempo describe with antichronological timeseries of size 2 displays the domain
    ✓ tempo describe with timeseries with repeated offsets displays the domain
    ✓ tempo describe with empty timeseries displays the codomain
    ✓ tempo describe with timeseries of size 1 displays the codomain
    ✓ tempo describe with chronological timeseries of size 2 displays the codomain
    ✓ tempo describe with antichronological timeseries of size 2 displays the codomain
    ✓ tempo describe with timeseries with repeated offsets displays the codomain
    ✓ tempo describe with empty timeseries displays the size
    ✓ tempo describe with timeseries of size 1 displays the size
    ✓ tempo describe with chronological timeseries of size 2 displays the size
    ✓ tempo describe with antichronological timeseries of size 2 displays the size
    ✓ tempo describe with timeseries with repeated offsets displays the size
    ✓ tempo describe with empty timeseries displays the duration
    ✓ tempo describe with timeseries of size 1 displays the duration
    ✓ tempo describe with chronological timeseries of size 2 displays the duration
    ✓ tempo describe with antichronological timeseries of size 2 displays the duration
    ✓ tempo describe with timeseries with repeated offsets displays the duration
    ✓ tempo describe with empty timeseries displays the amplitude
    ✓ tempo describe with timeseries of size 1 displays the amplitude
    ✓ tempo describe with chronological timeseries of size 2 displays the amplitude
    ✓ tempo describe with antichronological timeseries of size 2 displays the amplitude
    ✓ tempo describe with timeseries with repeated offsets displays the amplitude
    
    25 tests, 0 failures
    
    bats-core/bin/bats test_show.bats
    test_show.bats
    ✓ tempo show with empty timeseries works
    ✓ tempo show with timeseries of size 1 works
    ✓ tempo show with chronological timeseries of size 2 works
    ✓ tempo show with antichronological timeseries of size 2 works
    ✓ tempo show with timeseries with repeated offsets works
    ✓ tempo show with year-changing timeseries works
    ✓ tempo show with month-changing timeseries works
    ✓ tempo show with day-changing timeseries works
    ✓ tempo show with hour-changing timeseries works
    ✓ tempo show with minute-changing timeseries works
    
    10 tests, 0 failures
    
    bats-core/bin/bats test_memory.bats
    test_memory.bats
    ✓ tempo describe runs without memory problem
    ✓ tempo help runs without memory problem
    ✓ tempo show runs without memory problem
    
    3 tests, 0 failures
    
    make[1] : on quitte le répertoire « /home/mbou23309701/Documents/INF3135/TPs/TP1/inf3135-253-tp1/bats »


## Dépendances

Pour la réalisation et le bon fonctionnement de ce projet, les dépendances
suivantes ont été utilisées :

- **GCC (GNU Compiler Collection)** : Un compilateur C utilisé pour compiler
  le code source du projet. [Lien officiel](https://gcc.gnu.org/)
- **Make** : Un outil d'automatisation de la compilation qui utilise le
  fichier `Makefile` pour gérer le processus de construction du projet.
  [Lien officiel](https://www.gnu.org/software/make/)
- **Bats (Bash Automated Testing System)** : Un framework de test pour
  Bash qui permet d'écrire et d'exécuter des tests automatisés pour le
  programme. [Lien officiel](https://github.com/bats-core/bats-core)

## Références

Dans l'optique de se documenter sur certaines structures de donnée et leurs
spécifications, les références suivantes ont été utilisées :

- [The C Programming Language - Brian W. Kernighan and Dennis M. Ritchie](https://www.amazon.com/C-Programming-Language-2nd/dp/0131103628)
- [C Standard Library - cplusplus.com](http://www.cplusplus.com/reference/clibrary/)
- [C Programming - GeeksforGeeks](https://www.geeksforgeeks.org/c-programming-language/)
- [C Programming Language - Tutorialspoint](https://www.tutorialspoint.com/cprogramming/index.htm)
- [ChatGPT - OpenAI](https://chat.openai.com/) Pour des questions spécifiques
  sur la syntaxe du langage C et des exemples d'utilisation.

## État du projet

Indiquez toutes les tâches qui ont été complétés en insérant un `X` entre les
crochets. Si une tâche n'a pas été complétée, expliquez pourquoi.

* [x] Le nom du dépôt GitLab est exactement `inf3135-253-tp1`
* [x] L'URL du dépôt GitLab est exactement (remplacer `utilisateur` par votre
  nom identifiant GitLab)
  `https://gitlab.info.uqam.ca/utilisateur/inf3135-253-tp1`
* [x] Les utilisateurs `blondin_al` et `guite-vinet.julien` ont accès au projet
  en mode *Maintainer*
* [x] Le dépôt GitLab est un *fork* du gabarit fourni
* [x] Le dépôt GitLab est privé
* [x] Le dépôt contient au moins un fichier `.gitignore`
* [x] Les sections incomplètes de ce fichier (`README.md`) ont été complétées
* [x] Toutes les fonctions du fichier `tempo.c` sont documentées (*docstring*)
