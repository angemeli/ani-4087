# **Sprint 14 - Exercice 3 : l'interface qui fuit**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
30 3 6
```

## **Sortie obtenue**

```cmd
0 0 30 0 30
1 15 15 15 30
2 22 8 30 30
3 26 4 45 30
4 28 2 60 30
5 29 1 75 30
6 30 0 90 30
MONDE LU 4
TETE JAMAIS
```

## **Détail par essai**

Pour un compteur placé à un écart initial `A = 30°`, une tolérance de lecture `T = 3°` (`|ecart| <= 3`) et `K = 6` essais, on compare l'ancrage au monde (`M`, où `ecartM = A - lacetM`) et l'ancrage à la tête (`T`, où `ecartT = A`).

| Essai `t` | Pas `ecartM / 2` | `lacetM` (°) | `ecartM` (°) | Pas `ecartT / 2` | `lacetT` (°) | `ecartT` (°) | Lecture `M` / `T` |
|---|---|---|---|---|---|---|---|
| `0` | — | `0` | `30` | — | `0` | `30` | Non / Non |
| `1` | `15` | `15` | `15` | `15` | `15` | `30` | Non / Non |
| `2` | `7` (`15 / 2`) | `22` | `8` | `15` | `30` | `30` | Non / Non |
| `3` | `4` (`8 / 2`) | `26` | `4` | `15` | `45` | `30` | Non / Non |
| `4` | `2` (`4 / 2`) | `28` | `2` | `15` | `60` | `30` | **Oui (`|2| <= 3`)** / Non |
| `5` | `1` (`2 / 2`) | `29` | `1` | `15` | `75` | `30` | Déjà lu / Non |
| `6` | `1` (pas min `1`) | `30` | `0` | `15` | `90` | `30` | Déjà lu / Non |

- **Ancrage au monde (`MONDE LU 4`).** À chaque rotation de tête, l'écart `A - lacetM` diminue jusqu'à atteindre `2°` à l'essai `4` (`|2| <= 3`), puis `0°` à l'essai `6` lorsque le regard rejoint le compteur.
- **Ancrage à la tête (`TETE JAMAIS`).** Même lorsque la tête pivote jusqu'à `90°`, le compteur attaché à la vue conserve un écart constant de `30°` (`|30| > 3`) et fuit le regard.

## **Bilan**

- Le programme simule les `K + 1` étapes (`0` à `K`) en tronquant `ecart / 2` vers zéro avec un pas minimal non nul de `±1°`, en recalculant `A - lacetM` pour l'ancrage monde et en maintenant `A` pour l'ancrage tête.
- Il affiche `MONDE LU 4` et `TETE JAMAIS` tout en conservant l'affichage complet de tous les essais demandés.

## **Cas limite testé**
Ce cas limite regroupe plusieurs pièges de l'énoncé sur un écart négatif (`A = -7°`), une tolérance serrée (`T = 1°`) et `K = 5` essais. Il permet de vérifier quatre points précis :

- **La troncature vers zéro sur les nombres négatifs.** À l'essai `1`, `-7 / 2` vaut `-3` (et non `-4`), donnant `lacetM = -3` et `ecartM = -4`.
- **Le pas minimal négatif (`-1`) quand `ecart` vaut `-1`.** À l'essai `4`, `-1 / 2` vaut `0` : comme l'écart est non nul et négatif, le pas vaut `-1`, amenant `lacetM` à `-7` et `ecartM` à `0`.
- **La détection dès l'essai `3` sans interrompre la boucle.** Dès l'essai `3`, `ecartM = -1` satisfait `|-1| <= 1` (`MONDE LU 3`), mais les essais `3`, `4` et `5` sont tout de même affichés.
- **La persistance de l'écart négatif en ancrage tête.** `ecartT` reste bloqué à `-7°` (`TETE JAMAIS`).

Les entrées effectuées sont les suivantes :

```cmd
-7 1 5
```

Le résultat obtenu est le suivant :

```cmd
0 0 -7 0 -7
1 -3 -4 -3 -7
2 -5 -2 -6 -7
3 -6 -1 -9 -7
4 -7 0 -12 -7
5 -7 0 -15 -7
MONDE LU 3
TETE JAMAIS
```

| Essai `t` | `lacetM` (°) | `ecartM` (°) | `lacetT` (°) | `ecartT` (°) | Observation |
|---|---|---|---|---|---|
| `0` | `0` | `-7` | `0` | `-7` | État initial |
| `1` | `-3` | `-4` | `-3` | `-7` | `-7 / 2 = -3` |
| `2` | `-5` | `-2` | `-6` | `-7` | `-4 / 2 = -2` |
| `3` | `-6` | `-1` | `-9` | `-7` | `MONDE LU 3` (`|-1| <= 1`) |
| `4` | `-7` | `0` | `-12` | `-7` | Pas minimal `-1` |
| `5` | `-7` | `0` | `-15` | `-7` | Fin de simulation (`K = 5`) |

La sortie confirme `MONDE LU 3` et `TETE JAMAIS` avec des pas négatifs tronqués vers zéro.
