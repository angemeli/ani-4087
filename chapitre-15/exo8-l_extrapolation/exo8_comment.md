# **Sprint 15 - Exercice 8 : l'extrapolation**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
100 1000 2000
0 0 50 60
10
50 100 150 200 400 1000 1100 1600 1700 2000
```

## **Sortie obtenue**

```cmd
50 SANS 60 DEDANS AVEC 60 DEDANS
100 SANS 120 DEDANS AVEC 120 DEDANS
150 SANS 180 DEDANS AVEC 180 DEDANS
200 SANS 240 DEDANS AVEC 180 DEDANS
400 SANS 480 DEDANS AVEC 180 DEDANS
1000 SANS 1200 DEDANS AVEC 180 DEDANS
1100 SANS 1320 DEDANS AVEC ABSENT
1600 SANS 1920 DEDANS AVEC ABSENT
1700 SANS 2040 DEHORS AVEC ABSENT
2000 SANS 2400 DEHORS AVEC ABSENT
DEHORS SANS 2 AVEC 0
```

## **Détail par instant**

Avec `v = 1,2 mm/ms`, `B = 100 ms`, `D = 1000 ms` et `W = 2000 mm` :

| Instant `u` | Silence `e` | `SANS` (`x`, état) | `AVEC` (`eBorne`, `x` / état) |
|---|---|---|---|
| `50` | `0` | `60` `DEDANS` | `0`, `60` `DEDANS` |
| `100` | `50` | `120` `DEDANS` | `50`, `120` `DEDANS` |
| `150` | `100` | `180` `DEDANS` | `100`, `180` `DEDANS` |
| `200` | `150` | `240` `DEDANS` | `100`, `180` `DEDANS` |
| `400` | `350` | `480` `DEDANS` | `100`, `180` `DEDANS` |
| `1000` | `950` | `1200` `DEDANS` | `100`, `180` `DEDANS` |
| `1100` | `1050` | `1320` `DEDANS` | `ABSENT` |
| `1600` | `1550` | `1920` `DEDANS` | `ABSENT` |
| `1700` | `1650` | `2040` `DEHORS` | `ABSENT` |
| `2000` | `1950` | `2400` `DEHORS` | `ABSENT` |

- **Arrêt borné.** Dès `e = 100 ms`, `AVEC` se stabilise à `180` mm jusqu'à `e = 1000 ms`.
- **Sortie de salle sans borne.** `SANS` franchit `2000` mm entre `1600` ms (`1920`) et `1700` ms (`2040`), donnant `DEHORS SANS 2 AVEC 0`.

## **Bilan**

- Le programme `extrapolation.cpp` calcule `v` en flottant, borne `e` à `B` avant multiplication pour `AVEC`, passe à `ABSENT` si `e > D` et produit `resultat.txt`.
- `reponse.txt` regroupe les trois paragraphes `Avec la borne :`, `Sans la borne :` et `Plausible :`.

## **Cas limite testé**
Ce cas limite regroupe plusieurs pièges de l'énoncé sur une vitesse négative (`-10 mm/ms`), l'égalité exacte `|x| == W` et le seuil de disparition `e > D`. Il permet de vérifier quatre points précis :

- **Vitesse négative.** `x2 - x1 = -1000` sur `100 ms` donne `v = -10.0`.
- **Limite exacte `|x| == W`.** À `u = 100`, `-1000` reste `DEDANS`.
- **Maintien à `e == D`.** À `u = 500`, `AVEC` reste visible (`-3000` `DEHORS`).
- **Disparition stricte `e > D`.** À `u = 501`, `AVEC` affiche `ABSENT` (`DEHORS SANS 3 AVEC 2`).

Les entrées effectuées sont les suivantes :

```cmd
200 500 1000
0 0 100 -1000
4
100 200 500 501
```

Le résultat obtenu est le suivant :

```cmd
100 SANS -1000 DEDANS AVEC -1000 DEDANS
200 SANS -2000 DEHORS AVEC -2000 DEHORS
500 SANS -5000 DEHORS AVEC -3000 DEHORS
501 SANS -5010 DEHORS AVEC ABSENT
DEHORS SANS 3 AVEC 2
```

| Instant `u` | `e` | `SANS` | `AVEC` |
|---|---|---|---|
| `100` | `0` | `-1000` `DEDANS` | `-1000` `DEDANS` |
| `200` | `100` | `-2000` `DEHORS` | `-2000` `DEHORS` |
| `500` | `400` | `-5000` `DEHORS` | `-3000` `DEHORS` |
| `501` | `401` | `-5010` `DEHORS` | `ABSENT` |

La sortie confirme `DEHORS SANS 3 AVEC 2` et le passage à `ABSENT` strictement après `D`.
