# **Sprint 14 - Exercice 2 : le panneau ancré au monde**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
2080 97
0 0 0 1 40
5
0 1000
600 2800
0 300
-400 -1000
2000 6000
```

## **Sortie obtenue**

```cmd
1 1000 49.1 LISIBLE
2 2864 17.2 PENIBLE
3 300 TROP_PRES
4 DOS
5 6325 7.8 ILLISIBLE
LISIBLE 1 SUR 5
HAUTEUR_MIN 103
```

## **Détail par position**

Avec un casque de `L = 2080` pixels sur `C = 97` degrés horizontaux (`D = 2080 / 97 ≈ 21,4433` px/deg, angle pour 20 px `A ≈ 0,9327°`) et un panneau centré en `(0, 0)` orienté vers `(0, 1)` avec des lettres de `40` mm :

| Position (`x`, `z`) | Vecteur `(vx, vz)` | Produit scalaire `vx·nx + vz·nz` | Distance `d` exacte / arrondie (mm) | Pixels `p` exacts / affichés | Verdict / État |
|---|---|---|---|---|---|
| `1` : `(0, 1000)` | `(0, 1000)` | `1000` (`> 0`) | `1000,0` / `1000` | `49,13` / `49.1` | `LISIBLE` |
| `2` : `(600, 2800)` | `(600, 2800)` | `2800` (`> 0`) | `2863,56` / `2864` | `17,19` / `17.2` | `PENIBLE` |
| `3` : `(0, 300)` | `(0, 300)` | `300` (`> 0`) | `300,0` / `300` (`d² = 90000 < 250000`) | — | `TROP_PRES` |
| `4` : `(-400, -1000)` | `(-400, -1000)` | `-1000` (`<= 0`) | — | — | `DOS` |
| `5` : `(2000, 6000)` | `(2000, 6000)` | `6000` (`> 0`) | `6324,56` / `6325` | `7,79` / `7.8` | `ILLISIBLE` |

- **Positions 1, 2 et 5.** Le produit scalaire est strictement positif et la distance au carré dépasse `250000` (`500²`) : seules la position `1` (`49.1` px) est `LISIBLE` (`LISIBLE 1 SUR 5`), la `2` est `PENIBLE` (`17.2` px) et la `5` est `ILLISIBLE` (`7.8` px).
- **Position 3 (`0 300`).** Devant le panneau (`300 > 0`), mais à moins de `500` mm (`90000 < 250000`) : `3 300 TROP_PRES`.
- **Position 4 (`-400 -1000`).** Derrière le panneau (`-1000 <= 0`) : `4 DOS`.
- **Hauteur minimale (`HAUTEUR_MIN 103`).** La plus grande distance valide (ni `DOS` ni `TROP_PRES`) est `6324,56` mm (position 5, pourtant `ILLISIBLE`), ce qui impose `m = ceil(2 × 6324,56 × tan(0,9327° / 2)) = ceil(102,94) = 103` mm.

## **Bilan**

- Le programme évalue la face visible par produit scalaire (`vx * nx + vz * nz <= 0` $\rightarrow$ `DOS`), vérifie la limite des `500` mm sur les carrés (`vx² + vz² < 250000` $\rightarrow$ `TROP_PRES`), calcule `p` en degrés × densité pour classer chaque position, et retient la plus grande distance valide pour `HAUTEUR_MIN`.
- Sur l'exemple, `1` position sur `5` est lisible (`LISIBLE 1 SUR 5`) et il faut des lettres de `103` mm (`HAUTEUR_MIN 103`) pour rendre lisible même la position la plus lointaine.

## **Cas limite testé**
Ce cas limite regroupe plusieurs pièges de l'énoncé sur un panneau en `(1000, 2000)` orienté vers `(1, 0)` avec des lettres de `30` mm (`L = 1920`, `C = 90`). Il permet de vérifier quatre points précis :

- **La distance exacte de `500` mm non traitée comme `TROP_PRES`.** À `(1500, 2000)`, `d² = 250000` n'est pas strictement inférieur à `250000`, donc la position est évaluée normalement (`500`, `73.3`, `LISIBLE`).
- **La position exactement dans le plan du panneau (`dot == 0`).** À `(1000, 2000)`, `vx = 0` et `vz = 0` donnent `dot = 0 <= 0`, soit `DOS`.
- **Une position derrière le panneau (`dot < 0`).** À `(800, 2000)`, `dot = -200 <= 0`, soit `DOS`.
- **Le calcul de `HAUTEUR_MIN` sur la plus grande distance retenue (`2000` mm).** À `(3000, 2000)`, `d = 2000` mm (`18.3` px, `PENIBLE`) fixe `HAUTEUR_MIN 33` mm (`ceil(32,73) = 33`).

Les entrées effectuées sont les suivantes :

```cmd
1920 90
1000 2000 1 0 30
4
1500 2000
1000 2000
800 2000
3000 2000
```

Le résultat obtenu est le suivant :

```cmd
1 500 73.3 LISIBLE
2 DOS
3 DOS
4 2000 18.3 PENIBLE
LISIBLE 1 SUR 4
HAUTEUR_MIN 33
```

| Position (`x`, `z`) | Produit scalaire | `d²` / Distance `d` (mm) | Pixels `p` affichés | Verdict / État |
|---|---|---|---|---|
| `1` : `(1500, 2000)` | `500` | `250000` / `500` | `73.3` | `LISIBLE` |
| `2` : `(1000, 2000)` | `0` | `0` / — | — | `DOS` |
| `3` : `(800, 2000)` | `-200` | `40000` / — | — | `DOS` |
| `4` : `(3000, 2000)` | `2000` | `4000000` / `2000` | `18.3` | `PENIBLE` |

La distance maximale retenue vaut `2000` mm (`HAUTEUR_MIN 33`), avec `LISIBLE 1 SUR 4`.
