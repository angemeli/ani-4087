# **Sprint 14 - Exercice 10 : le mur qui étouffe**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
30 0 0
2
-300 100 -40 100
40 100 300 100
11
-250 300
-200 300
-150 300
-100 300
-50 300
0 300
50 300
100 300
150 300
200 300
250 300
```

## **Sortie obtenue**

```cmd
1 UN 1 300 100 TROIS 3 300 100
2 UN 1 300 100 TROIS 3 300 100
3 UN 1 300 100 TROIS 1 767 700
4 UN 0 1000 1000 TROIS 0 1000 1000
5 UN 0 1000 1000 TROIS 0 1000 1000
6 UN 0 1000 1000 TROIS 0 1000 1000
7 UN 0 1000 1000 TROIS 0 1000 1000
8 UN 0 1000 1000 TROIS 1 767 700
9 UN 1 300 100 TROIS 2 533 400
10 UN 1 300 100 TROIS 3 300 100
11 UN 1 300 100 TROIS 3 300 100
SAUT_MAX UN 700 TROIS 467
```

## **Détail par position**

La source est en `(0, 0)`, l'écart vaut `e = 30`, deux murs sont placés sur `z = 100` (`[-300, -40]` et `[40, 300]`, laissant une porte de `80` cm de `-40` à `40`), et l'auditeur longe le mur sur `z = 300` de `x = -250` à `x = 250` :

| Pos `i` | Auditeur `(lx, lz)` | `b1` (`UN`) | `v1` / `c1` | Rayons bloqués (`30` targets) | `b3` (`TROIS`) | `v3` / `c3` |
|---|---|---|---|---|---|---|
| `1` | `(-250, 300)` | `1` | `300` / `100` | `[1, 1, 1]` | `3` | `300` / `100` |
| `2` | `(-200, 300)` | `1` | `300` / `100` | `[1, 1, 1]` | `3` | `300` / `100` |
| `3` | `(-150, 300)` | `1` | `300` / `100` | `[1, 0, 0]` | `1` | `767` / `700` |
| `4` | `(-100, 300)` | `0` | `1000` / `1000` | `[0, 0, 0]` | `0` | `1000` / `1000` |
| `5` | `(-50, 300)` | `0` | `1000` / `1000` | `[0, 0, 0]` | `0` | `1000` / `1000` |
| `6` | `(0, 300)` | `0` | `1000` / `1000` | `[0, 0, 0]` | `0` | `1000` / `1000` |
| `7` | `(50, 300)` | `0` | `1000` / `1000` | `[0, 0, 0]` | `0` | `1000` / `1000` |
| `8` | `(100, 300)` | `0` | `1000` / `1000` | `[0, 1, 0]` | `1` | `767` / `700` |
| `9` | `(150, 300)` | `1` | `300` / `100` | `[1, 1, 0]` | `2` | `533` / `400` |
| `10` | `(200, 300)` | `1` | `300` / `100` | `[1, 1, 1]` | `3` | `300` / `100` |
| `11` | `(250, 300)` | `1` | `300` / `100` | `[1, 1, 1]` | `3` | `300` / `100` |

- **Transition à un rayon (`SAUT_MAX UN 700`).** Le volume passe d'un seul coup de `300` à `1000` entre les positions `3` et `4` (et redescend d'un seul coup de `1000` à `300` entre `8` et `9`).
- **Transition à trois rayons (`SAUT_MAX TROIS 467`).** Les paliers intermédiaires (`b3 = 1` $\rightarrow$ `v3 = 767, c3 = 700` aux positions `3` et `8`, puis `b3 = 2` $\rightarrow$ `v3 = 533, c3 = 400` à la position `9`) adoucissent la transition avec un saut maximal de `467` (`1000 - 533` entre les positions `8` et `9`).

## **Bilan**

- Le programme évalue l'intersection exacte des segments (bouts et colinéarité inclus) pour les rayons vers `(sx, sz)`, `(sx + e, sz)` et `(sx, sz + e)`, calcule `v1, c1` et `v3, c3` (`round(1000 - 700 * b3 / 3)` et `1000 - 300 * b3`), affiche les `11` lignes puis `SAUT_MAX UN 700 TROIS 467` (`resultat.txt`).
- `reponse.txt` contient les trois paragraphes étiquetés `Un rayon :`, `La porte ouverte :` et `Loin ou caché :`.

## **Cas limite testé**
Ce cas limite regroupe plusieurs pièges de l'énoncé sur `N = 3` positions avec `e = 50`, source en `(0, 0)`, un unique mur `[-100, 100] -> [0, 100]` et l'auditeur sur `z = 300`. Il permet de vérifier quatre points précis :

- **Le contact sur l'extrémité exacte d'un mur (`(-100, 100)`).** À la position `1` `(-100, 300)`, le rayon direct vers `(0, 0)` passe par `(-100, 100)` à `z = 100` (`x = -100` exact) et compte comme bloqué (`b1 = 1`).
- **Le blocage partiel avec un seul rayon dégagé (`b3 = 2`).** À la position `2` `(0, 300)`, seul le rayon vers `(50, 0)` passe à droite de `x = 0` (`b3 = 2`, `v3 = 533`, `c3 = 400`).
- **Le passage complet (`b1 = 0, b3 = 0`).** À la position `3` `(50, 300)`, tous les rayons passent à droite du mur (`v1 = 1000, c1 = 1000`, `v3 = 1000, c3 = 1000`).
- **Les sauts maximaux (`SAUT_MAX UN 700 TROIS 467`).** Entre les positions `2` et `3`, `v1` saute de `300` à `1000` (`700`) et `v3` saute de `533` à `1000` (`467`).

Les entrées effectuées sont les suivantes :

```cmd
50 0 0
1
-100 100 0 100
3
-100 300
0 300
50 300
```

Le résultat obtenu est le suivant :

```cmd
1 UN 1 300 100 TROIS 3 300 100
2 UN 1 300 100 TROIS 2 533 400
3 UN 0 1000 1000 TROIS 0 1000 1000
SAUT_MAX UN 700 TROIS 467
```

| Pos `i` | Auditeur `(lx, lz)` | `UN` (`b1 v1 c1`) | `TROIS` (`b3 v3 c3`) |
|---|---|---|---|
| `1` | `(-100, 300)` | `1 300 100` | `3 300 100` |
| `2` | `(0, 300)` | `1 300 100` | `2 533 400` |
| `3` | `(50, 300)` | `0 1000 1000` | `0 1000 1000` |

La sortie confirme `SAUT_MAX UN 700 TROIS 467` et la prise en compte des extrémités du mur.
