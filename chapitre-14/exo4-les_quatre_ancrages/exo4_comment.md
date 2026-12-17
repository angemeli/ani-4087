# **Sprint 14 - Exercice 4 : les quatre ancrages**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
0 -2000 0 -400 300 -1000 0 -100
4
0 0 0 200 -300 0
0 0 1 -250 -200 -3
0 0 2 100 300 2
1500 -500 0 1700 -800 0
```

## **Sortie obtenue**

```cmd
1 MONDE 0 -2000 VU
1 CORPS 0 -400 VU
1 MAIN 200 -400 VU
1 TETE 300 -1000 VU
2 MONDE 0 -2000 HORS
2 CORPS 0 -400 HORS
2 MAIN -350 -200 VU
2 TETE -1000 -300 VU
3 MONDE 0 -2000 HORS
3 CORPS 0 -400 HORS
3 MAIN 100 400 VU
3 TETE -300 1000 VU
4 MONDE 0 -2000 VU
4 CORPS 1500 -900 VU
4 MAIN 1700 -900 VU
4 TETE 1800 -1500 VU
VU MONDE 2 CORPS 2 MAIN 4 TETE 4
```

## **Détail par image et ancrage**

Pour chaque image `t`, on normalise les lacets `hk` et `pk` en quarts de tour (`0..3`), on fait tourner `(tx, tz)` avec `hk` et `(ax, az)` avec `pk`, puis on évalue `F = vx·fx + vz·fz` et `G = vx·rx + vz·rz` pour le vecteur `v = (x - hx, z - hz)`. Le panneau est `VU` si et seulement si `F > 0` et `|G| <= F`.

| Image `t` | Tête `(hx, hz, hk)` / Main `(px, pz, pk)` | `MONDE` `(x, z)` / État | `CORPS` `(x, z)` / État | `MAIN` `(x, z)` / État | `TETE` `(x, z)` / État |
|---|---|---|---|---|---|
| `1` | `(0, 0, 0)` / `(200, -300, 0)` | `(0, -2000)` `VU` | `(0, -400)` `VU` | `(200, -400)` `VU` | `(300, -1000)` `VU` |
| `2` | `(0, 0, 1)` / `(-250, -200, -3 -> 1)` | `(0, -2000)` `HORS` | `(0, -400)` `HORS` | `(-350, -200)` `VU` | `(-1000, -300)` `VU` |
| `3` | `(0, 0, 2)` / `(100, 300, 2)` | `(0, -2000)` `HORS` | `(0, -400)` `HORS` | `(100, 400)` `VU` | `(-300, 1000)` `VU` |
| `4` | `(1500, -500, 0)` / `(1700, -800, 0)` | `(0, -2000)` `VU` | `(1500, -900)` `VU` | `(1700, -900)` `VU` | `(1800, -1500)` `VU` |

- **Image 1.** La tête regarde vers `(0, -1)` : les quatre ancrages se trouvent dans le cône avant (`F > 0`, `|G| <= F`) et sont `VU`.
- **Image 2.** La tête tourne vers `hk = 1` (avant `(-1, 0)`, droite `(0, -1)`) sans bouger de `(0, 0)` : `MONDE` (`(0, -2000)`) et `CORPS` (`(0, -400)`) sortent du champ de vision (`HORS`), tandis que `MAIN` (`(-250, -200) + tourner(0, -100, 1) = (-350, -200)`) et `TETE` (`(0, 0) + tourner(300, -1000, 1) = (-1000, -300)`) restent `VU`.
- **Image 3.** Avec `hk = 2` (avant `(0, 1)`, droite `(-1, 0)`), `MONDE` et `CORPS` restent `HORS`, tandis que `MAIN` (`(100, 300) + (0, 100) = (100, 400)`) et `TETE` (`(-300, 1000)`) sont `VU`.
- **Image 4.** La tête se déplace en `(1500, -500)` avec `hk = 0` : `MONDE` redevient `VU` (`v = (-1500, -1500)`, `F = 1500`, `|G| = 1500 <= 1500`), et `CORPS`, `MAIN` et `TETE` sont également `VU`.

## **Bilan**

- Le programme (`ancrages.cpp`) normalise les lacets négatifs ou supérieurs à `3` en quarts de tour, applique la rotation locale à chaque ancrage correspondant (`pk` pour la main, `hk` pour la tête, aucune rotation pour le corps ou le monde), teste la visibilité (`F > 0 && |G| <= F`) et affiche les `4 × N` lignes suivies du total `VU MONDE 2 CORPS 2 MAIN 4 TETE 4` (`resultat.txt`).
- `reponse.txt` regroupe les trois paragraphes étiquetés `La carte du lieu :`, `Le corps :` et `La tête :` afin d'expliquer le choix d'ancrage pour une carte, l'intérêt de l'ancrage corporel lorsque seule la tête tourne, et la gêne de lecture d'un panneau ancré à la tête malgré une visibilité constante.

## **Cas limite testé**
Ce cas limite regroupe plusieurs pièges de l'énoncé sur deux images avec des lacets négatifs (`hk = -1`, `pk = -3`, `pk = -2`) et des décalages locaux non nuls. Il permet de vérifier quatre points précis :

- **La normalisation des lacets négatifs en quarts de tour.** `-1` devient `3` (avant `(1, 0)`, droite `(0, 1)`) et `-2` devient `2` (rotation `(a, b) -> (-a, -b)`).
- **La rotation de `(ax, az)` selon `pk` et non `hk`.** À l'image 1, `pk = 1` fait tourner `(400, 0)` vers `(0, -400)`, plaçant `MAIN` en `(100, -200)` (`F = 0` $\rightarrow$ `HORS`).
- **La position limite `F == 0` ou `|G| > F` classée `HORS`.** À l'image 2, `MAIN` tombe en `(100, 200)` (`v = (0, 0)`, `F = 0`), donc `HORS`.
- **Un panneau `TETE` toujours `VU` pendant que les trois autres ancrages restent `HORS`.** Le bilan affiche `VU MONDE 0 CORPS 0 MAIN 0 TETE 2`.

Les entrées effectuées sont les suivantes :

```cmd
100 -300 0 -500 0 -600 400 0
2
100 200 -1 100 200 1
100 200 3 500 200 -2
```

Le résultat obtenu est le suivant :

```cmd
1 MONDE 100 -300 HORS
1 CORPS 100 -300 HORS
1 MAIN 100 -200 HORS
1 TETE 700 200 VU
2 MONDE 100 -300 HORS
2 CORPS 100 -300 HORS
2 MAIN 100 200 HORS
2 TETE 700 200 VU
VU MONDE 0 CORPS 0 MAIN 0 TETE 2
```

| Image `t` | `MONDE` | `CORPS` | `MAIN` | `TETE` |
|---|---|---|---|---|
| `1` | `(100, -300)` `HORS` | `(100, -300)` `HORS` | `(100, -200)` `HORS` | `(700, 200)` `VU` |
| `2` | `(100, -300)` `HORS` | `(100, -300)` `HORS` | `(100, 200)` `HORS` | `(700, 200)` `VU` |

Le compteur final donne `VU MONDE 0 CORPS 0 MAIN 0 TETE 2`.
