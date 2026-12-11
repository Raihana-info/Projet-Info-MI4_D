# CRASH TECH


## Presentation

CrashTech est un programme realise en langage C qui permet
d'etablir des statistiques sur les accidents de la route
survenus en France entre 2005 et 2024.

## Membres du groupe

- Raihana Daofa
- Alaa Ouazbir

Groupe : MI4-D

## Fichiers de donnees

Les fichiers CSV fournis avec le sujet sont places
dans le dossier data/ du projet.

## Prerequis

Pour compiler le programme, il faut avoir installe :
- GCC : compilateur du langage C.
- Make : outil permettant la compilation automatique.

## Compilation

Pour compiler le programme :

```bash
make
```

## Execution

Pour executer le programme :

```bash
./crashTech MODE nom_fichier
```

## Les differents modes

### YEAR_DATA

Permet de consulter les statistiques des accidents par annee :
- Nombre total d'accidents
- Nombre de personnes indemnes
- Nombre de morts
- Nombre de blesses graves
- Nombre de blesses legers

Exemple :

```bash
./crashTech YEAR_DATA data/cy_crash_tech_small_sorted.csv
```

### AGE_DATA

Permet de consulter la repartition des victimes par age,
par genre et par type de victime.

Exemple :

```bash
./crashTech AGE_DATA data/cy_crash_tech_small_sorted.csv
```

### CRASH_DATA

Permet de rechercher un accident a partir de son annee
et de son identifiant, puis de consulter les vehicules
et les victimes impliques dans cet accident.

Exemple :

```bash
./crashTech CRASH_DATA data/cy_crash_tech_small_sorted.csv
```

## Nettoyage

Pour supprimer les fichiers generes par la compilation :

```bash
make clean
```
