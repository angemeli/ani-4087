# **Sprint 15 - Exercice 7 : l'interpolation**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
3
0 0 350
50 1000 10
100 1500 20
9
0 14 28 42 56 70 84 98 112
```

## **Sortie obtenue**

```cmd
0 BRUT 0 350 LISSE 0.0 350.0
14 BRUT 0 350 LISSE 280.0 355.6
28 BRUT 0 350 LISSE 560.0 1.2
42 BRUT 0 350 LISSE 840.0 6.8
56 BRUT 1000 10 LISSE 1060.0 11.2
70 BRUT 1000 10 LISSE 1200.0 14.0
84 BRUT 1000 10 LISSE 1340.0 16.8
98 BRUT 1000 10 LISSE 1480.0 19.6
112 BRUT 1500 20 LISSE 1500.0 20.0
SAUT_MAX BRUT 1000.0 LISSE 280.0
```

## **Détail par instant**

| Instant `u` | `BRUT` (`x`, `l`) | Intervalle `[A, B]` / `f` | `LISSE` (`x`, `l`) |
|---|---|---|---|
| `0` | `(0, 350)` | Borne initiale | `0.0`, `350.0` |
| `14` | `(0, 350)` | `[0, 50]`, `f = 0.28` | `280.0`, `355.6` |
| `28` | `(0, 350)` | `[0, 50]`, `f = 0.56` | `560.0`, `1.2` |
| `42` | `(0, 350)` | `[0, 50]`, `f = 0.84` | `840.0`, `6.8` |
| `56` | `(1000, 10)` | `[50, 100]`, `f = 0.12` | `1060.0`, `11.2` |
| `70` | `(1000, 10)` | `[50, 100]`, `f = 0.40` | `1200.0`, `14.0` |
| `84` | `(1000, 10)` | `[50, 100]`, `f = 0.68` | `1340.0`, `16.8` |
| `98` | `(1000, 10)` | `[50, 100]`, `f = 0.96` | `1480.0`, `19.6` |
| `112` | `(1500, 20)` | Borne finale | `1500.0`, `20.0` |

- **Chemin court angulaire.** Entre `350°` et `10°`, l'écart vaut `+20°`, traversant `0°` (`361.2` $\rightarrow$ `1.2`) sans tour complet.
- **Sauts.** `BRUT` subit un saut de `1000.0` mm à `u = 50`, tandis que `LISSE` plafonne à `280.0` mm.

## **Bilan**

- Le programme sélectionne la dernière pose reçue pour `BRUT`, interpole linéairement `x` et angulairement `l` sur `[0, 360)` pour `LISSE`, calcule `SAUT_MAX` avant arrondi au dixième et gère `M = 0`.

## **Cas limite testé**
Ce cas limite regroupe plusieurs pièges de l'énoncé sur un premier échantillon décalé (`t = 100`), des coordonnées négatives et un lacet décroissant (`10 -> 350`). Il permet de vérifier quatre points précis :

- **Requête avant la première réception (`u = 50`).** Repli sur la première pose (`-500`, `10`).
- **Position négative interpolée.** Passage de `-500` à `500` via `-250.0` et `250.0`.
- **Écart angulaire négatif (`e = -20`).** Rebouclage propre sur `355.0` à `u = 175`.
- **Sauts maximaux.** `SAUT_MAX BRUT 1000.0 LISSE 500.0`.

Les entrées effectuées sont les suivantes :

```cmd
2
100 -500 10
200 500 350
5
50 100 125 175 250
```

Le résultat obtenu est le suivant :

```cmd
50 BRUT -500 10 LISSE -500.0 10.0
100 BRUT -500 10 LISSE -500.0 10.0
125 BRUT -500 10 LISSE -250.0 5.0
175 BRUT -500 10 LISSE 250.0 355.0
250 BRUT 500 350 LISSE 500.0 350.0
SAUT_MAX BRUT 1000.0 LISSE 500.0
```

| Instant `u` | `BRUT` | `LISSE` |
|---|---|---|
| `50` | `-500 10` | `-500.0 10.0` |
| `100` | `-500 10` | `-500.0 10.0` |
| `125` | `-500 10` | `-250.0 5.0` |
| `175` | `-500 10` | `250.0 355.0` |
| `250` | `500 350` | `500.0 350.0` |

La sortie confirme le rebouclage angulaire et les sauts maximaux attendus.
