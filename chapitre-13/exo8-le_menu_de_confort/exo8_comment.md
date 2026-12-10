# **Chapitre 13 - Exercice 8 : le menu de confort**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
6
deplacement continu
rotation crans
angle 45
vignettage intense
vitesse 6000
langue fr
```

## **Sortie obtenue**

```cmd
deplacement continu CHOISI
rotation crans CHOISI
angle 45 CHOISI
vignettage modere DEFAUT
vitesse 2500 DEFAUT
acceleration aucune FIXE
vertical jamais FIXE
REFUSES vignettage vitesse
INCONNUES langue
```

## **Détail par réglage**

Le programme lit les `N = 6` paires `cle valeur`, vérifie chaque entrée par rapport aux valeurs autorisées, et applique le défaut prudent dès qu'une clé est absente ou refusée.

| Clé | Valeur fournie | Valide | Valeur retenue | Statut | Raison |
|---|---|---|---|---|---|
| `deplacement` | `continu` | Oui | `continu` | `CHOISI` | Valeur parmi `{teleportation, continu}` |
| `rotation` | `crans` | Oui | `crans` | `CHOISI` | Valeur parmi `{crans, continue}` |
| `angle` | `45` | Oui | `45` | `CHOISI` | Entier compris entre `15` et `90` |
| `vignettage` | `intense` | Non | `modere` | `DEFAUT` | Hors de `{aucun, leger, modere, fort}` |
| `vitesse` | `6000` | Non | `2500` | `DEFAUT` | Hors de `[1000, 3000]` |
| `acceleration` | *(non modifiable)* | — | `aucune` | `FIXE` | Toujours nulle pour le confort |
| `vertical` | *(non modifiable)* | — | `jamais` | `FIXE` | Aucun mouvement vertical imposé |

- **Clés acceptées (`CHOISI`).** `deplacement`, `rotation` et `angle` respectent toutes les contraintes : leurs valeurs remplacent les réglages par défaut.
- **Clés refusées (`REFUSES`).** `vignettage` (`intense`) et `vitesse` (`6000`) sont rejetées, conservant respectivement `modere` et `2500` avec le statut `DEFAUT`, et sont listées dans l'ordre d'arrivée : `REFUSES vignettage vitesse`.
- **Clés inconnues (`INCONNUES`).** `langue` ne fait pas partie des cinq réglages reconnus et apparaît dans `INCONNUES langue`.

## **Bilan**

- Les cinq réglages s'affichent dans l'ordre imposé (`deplacement`, `rotation`, `angle`, `vignettage`, `vitesse`), suivis des deux lignes fixes (`acceleration aucune FIXE` et `vertical jamais FIXE`).
- Les refus (`vignettage vitesse`) et les clés inconnues (`langue`) sont recensés dans l'ordre de lecture.
- Dans `reponse.txt`, les quatre options sont reformulées en termes d'effets ressentis sans jargon technique, accompagnées du retour honnête d'un lecteur novice et de la justification du placement avant l'entrée dans la salle.

## **Cas limite testé**
Ce cas limite regroupe plusieurs pièges de l'énoncé sur sept lignes. Il permet de vérifier quatre points précis :

- **Des entiers invalides avec signe ou unité.** `angle -30` et `vitesse 1500ms` ne sont pas composés uniquement de chiffres (`'0'..'9'`) : ils sont refusés dans l'ordre d'entrée (`REFUSES angle vitesse`).
- **Des bornes exactes acceptées.** `angle 90` (borne haute de `[15, 90]`) et `vitesse 1000` (borne basse de `[1000, 3000]`) sont valides et prennent le statut `CHOISI`.
- **Des clés absentes qui gardent leur défaut.** `deplacement` et `rotation` n'apparaissent pas dans l'entrée : elles prennent automatiquement `teleportation DEFAUT` et `crans DEFAUT`.
- **Plusieurs clés inconnues conservées dans l'ordre.** `theme` et `son` sont ignorées pour les réglages et affichées dans `INCONNUES theme son`.

Les entrées effectuées sont les suivantes :

```cmd
7
angle -30
vitesse 1500ms
angle 90
vitesse 1000
theme sombre
vignettage fort
son stéréo
```

Le résultat obtenu est le suivant :

```cmd
deplacement teleportation DEFAUT
rotation crans DEFAUT
angle 90 CHOISI
vignettage fort CHOISI
vitesse 1000 CHOISI
acceleration aucune FIXE
vertical jamais FIXE
REFUSES angle vitesse
INCONNUES theme son
```

| Clé | Valeur retenue | Statut | Observation |
|---|---|---|---|
| `deplacement` | `teleportation` | `DEFAUT` | Absente de l'entrée |
| `rotation` | `crans` | `DEFAUT` | Absente de l'entrée |
| `angle` | `90` | `CHOISI` | `-30` refusé, puis `90` accepté à la borne max |
| `vitesse` | `1000` | `CHOISI` | `1500ms` refusé, puis `1000` accepté à la borne min |
| `vignettage` | `fort` | `CHOISI` | Valeur autorisée |
| `acceleration` | `aucune` | `FIXE` | Ligne fixe |
| `vertical` | `jamais` | `FIXE` | Ligne fixe |

Les listes `REFUSES angle vitesse` et `INCONNUES theme son` respectent exactement l'ordre d'apparition dans l'entrée.
