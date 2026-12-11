
# CRASH TECH

## Présentation du projet

CRASH TECH est un programme développé en langage C permettant d'analyser les accidents de la route en France entre 2005 et 2024.

Le programme propose trois modes d'analyse :

- **YEAR_DATA** : statistiques des accidents par année.
- **AGE_DATA** : statistiques des victimes selon leur âge et leur genre.
- **CRASH_DATA** : recherche et consultation des informations sur un accident.

## Membres du groupe

- Raihana Daofa
- Alaa Ouazbir

**Groupe : MI4-D**

## 1. Prérequis

Pour compiler et exécuter le projet, il faut disposer de :

- Git
- GCC
- Make

## 2. Télécharger le projet

Ouvrir un terminal et exécuter les commandes suivantes :

```bash
git clone https://github.com/Raihana-info/Projet-Info-MI4_D.git
```

Entrer dans le dossier du projet :

```bash
cd Projet-Info-MI4_D
```

## 3. Compiler le projet

Pour compiler le programme, exécuter :

```bash
make
```

Pour supprimer les fichiers générés lors de la compilation :

```bash
make clean
```

Pour nettoyer puis recompiler le projet :

```bash
make rebuild
```

## 4. Fichiers de données

Les fichiers CSV utilisés par le programme sont :

- `cy_crash_tech_big_shuffled.csv`
- `cy_crash_tech_big_sorted.csv`
- `cy_crash_tech_small_shuffled.csv`
- `cy_crash_tech_small_sorted.csv`
- `cy_crash_tech_small2_shuffled.csv`
- `cy_crash_tech_small2_sorted.csv`

Ces fichiers doivent être placés directement à la racine du projet, au même niveau que le Makefile.

## 5. Exécution du programme

La commande générale est :

```bash
./crashTech MODE nom_du_fichier.csv
```

Remplacer `MODE` par le mode souhaité et `nom_du_fichier.csv` par le fichier de données à utiliser.

### 5.1. Fichiers BIG

#### YEAR_DATA

```bash
./crashTech YEAR_DATA cy_crash_tech_big_sorted.csv
./crashTech YEAR_DATA cy_crash_tech_big_shuffled.csv
```

#### AGE_DATA

```bash
./crashTech AGE_DATA cy_crash_tech_big_sorted.csv
./crashTech AGE_DATA cy_crash_tech_big_shuffled.csv
```

#### CRASH_DATA

```bash
./crashTech CRASH_DATA cy_crash_tech_big_sorted.csv
./crashTech CRASH_DATA cy_crash_tech_big_shuffled.csv
```

### 5.2. Fichiers SMALL

#### YEAR_DATA

```bash
./crashTech YEAR_DATA cy_crash_tech_small_sorted.csv
./crashTech YEAR_DATA cy_crash_tech_small_shuffled.csv
./crashTech YEAR_DATA cy_crash_tech_small2_sorted.csv
./crashTech YEAR_DATA cy_crash_tech_small2_shuffled.csv
```

#### AGE_DATA

```bash
./crashTech AGE_DATA cy_crash_tech_small_sorted.csv
./crashTech AGE_DATA cy_crash_tech_small_shuffled.csv
./crashTech AGE_DATA cy_crash_tech_small2_sorted.csv
./crashTech AGE_DATA cy_crash_tech_small2_shuffled.csv
```

#### CRASH_DATA

```bash
./crashTech CRASH_DATA cy_crash_tech_small_sorted.csv
./crashTech CRASH_DATA cy_crash_tech_small_shuffled.csv
./crashTech CRASH_DATA cy_crash_tech_small2_sorted.csv
./crashTech CRASH_DATA cy_crash_tech_small2_shuffled.csv
```

## 6. Organisation du projet

- `src/` : contient les fichiers sources du programme.
- `src/year/` : contient les fichiers du mode YEAR_DATA.
- `src/age/` : contient les fichiers du mode AGE_DATA.
- `src/crash/` : contient les fichiers du mode CRASH_DATA.
- `headers/` : contient les fichiers d'en-tête.
- `Makefile` : permet la compilation automatique du projet.
- Les fichiers CSV : contiennent les données utilisées par le programme.

## 7. Remarque

Les fichiers CSV doivent être présents à la racine du projet pour que les commandes d'exécution fonctionnent.

Le projet doit être compilé avec `make` avant de pouvoir être exécuté.
