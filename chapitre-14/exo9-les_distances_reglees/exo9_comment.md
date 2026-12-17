# **Sprint 14 - Exercice 9 : les distances réglées**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
4
INVERSE 50 400 100
INVERSE 50 10000 100
LINEAIRE 50 400 100
LINEAIRE 50 10000 100
4
50 100 200 400
```

## **Sortie obtenue**

```cmd
1 50 1.000
1 100 0.500
1 200 0.250
1 400 0.125
1 ECART 0.875
2 50 1.000
2 100 0.500
2 200 0.250
2 400 0.125
2 ECART 0.875
3 50 1.000
3 100 0.857
3 200 0.571
3 400 0.000
3 ECART 1.000
4 50 1.000
4 100 0.995
4 200 0.985
4 400 0.965
4 ECART 0.035
```

## **Détail par configuration et distance**

Avec `c = 100 / 100 = 1,0` sur les quatre configurations et les distances `50`, `100`, `200` et `400` cm :

| Config `i` | Modèle (`min`, `max`, `r`) | `dist = 50` | `dist = 100` | `dist = 200` | `dist = 400` | `ECART` |
|---|---|---|---|---|---|---|
| `1` | `INVERSE` (`50`, `400`, `100`) | `1.000` | `0.500` | `0.250` | `0.125` | `0.875` |
| `2` | `INVERSE` (`50`, `10000`, `100`) | `1.000` | `0.500` | `0.250` | `0.125` | `0.875` |
| `3` | `LINEAIRE` (`50`, `400`, `100`) | `1.000` | `0.857` | `0.571` | `0.000` | `1.000` |
| `4` | `LINEAIRE` (`50`, `10000`, `100`) | `1.000` | `0.995` | `0.985` | `0.965` | `0.035` |

- **Configurations 1 et 2 (`INVERSE`).** Porter `max` de `400` cm à `10000` cm ne modifie aucun des gains (`1.000`, `0.500`, `0.250`, `0.125`, `ECART 0.875`) car le modèle inverse ne coupe qu'au-delà de `max` et ne dépend pas de `max` entre `min` et `max`.
- **Configuration 3 (`LINEAIRE`, `max = 400`).** La chute atteint `0.000` dès `400` cm (`1 - 350 / 350 = 0`), produisant un écart maximal de `1.000`.
- **Configuration 4 (`LINEAIRE`, `max = 10000`).** La pente est étirée sur `9950` cm (`1 - (d - 50) / 9950`), si bien que le gain reste à `0.965` à `400` cm (`ECART 0.035`).

## **Bilan**

- Le programme calcule `c = r / 100.0` en flottant, applique les formules d'atténuation (`INVERSE`, `LINEAIRE`, `EXPONENTIEL`, `AUCUN`) avec bornage dans `[0.0, 1.0]`, arrondit chaque gain au millième (`0.000`) et calcule `ECART` sur les valeurs arrondies.
- Sur l'exemple, les configurations `1` et `2` donnent un écart de `0.875`, la `3` donne `1.000` et la `4` donne `0.035`.

## **Cas limite testé**
Ce cas limite regroupe plusieurs pièges de l'énoncé sur trois configurations (`EXPONENTIEL`, `AUCUN`, `INVERSE`) et quatre distances (`50`, `100`, `400`, `500` cm). Il permet de vérifier quatre points précis :

- **Le comportement d'`EXPONENTIEL` au-delà de `max`.** À `500` cm (`max = 500`) ou au-delà, le gain vaut `(500 / 100)^(-2) = 0.040` et n'est pas coupé à zéro.
- **Le maintien à `1.000` sous `min` et le clampage supérieur.** À `50` cm (`< 100`), les gains restent à `1.000`.
- **La non-coupure d'`INVERSE` à `dist == max`.** À `400` cm (`max = 400`), le gain vaut `100 / (100 + 300) = 0.250`, et passe à `0.000` à `500` cm (`> 400`).
- **Le modèle `AUCUN` et son écart nul.** Tous les gains valent `1.000`, donnant `2 ECART 0.000`.

Les entrées effectuées sont les suivantes :

```cmd
3
EXPONENTIEL 100 500 200
AUCUN 50 400 150
INVERSE 100 400 100
4
50 100 400 500
```

Le résultat obtenu est le suivant :

```cmd
1 50 1.000
1 100 1.000
1 400 0.062
1 500 0.040
1 ECART 0.960
2 50 1.000
2 100 1.000
2 400 1.000
2 500 1.000
2 ECART 0.000
3 50 1.000
3 100 1.000
3 400 0.250
3 500 0.000
3 ECART 1.000
```

| Config `i` | `dist = 50` | `dist = 100` | `dist = 400` | `dist = 500` | `ECART` |
|---|---|---|---|---|---|
| `1` (`EXPONENTIEL`) | `1.000` | `1.000` | `0.062` | `0.040` | `0.960` |
| `2` (`AUCUN`) | `1.000` | `1.000` | `1.000` | `1.000` | `0.000` |
| `3` (`INVERSE`) | `1.000` | `1.000` | `0.250` | `0.000` | `1.000` |

Les écarts obtenus sont respectivement `0.960`, `0.000` et `1.000`.
