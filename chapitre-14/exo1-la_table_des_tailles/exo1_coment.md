# **Sprint 14 - Exercice 1 : la table des tailles**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
2080 97
4
30 1500
20 1500
5 500
175 10000
```

## **Sortie obtenue**

```cmd
30 1500 24.6 LISIBLE 25
20 1500 16.4 PENIBLE 25
5 500 12.3 PENIBLE 9
175 10000 21.5 LISIBLE 163
LISIBLES 2 SUR 4
```

## **Détail par lettre**

Avec un casque de `L = 2080` pixels sur `C = 97` degrés horizontaux, la densité angulaire vaut `D = 2080 / 97 ≈ 21,4433` pixels par degré, et l'angle minimal correspondant à `20` pixels vaut `A = 20 / D ≈ 0,9327°`.

| Lettre (`h` mm, `d` mm) | Angle `a` (°) | Pixels `p` exacts | `p` affiché | Verdict (sur `p` exact) | Hauteur min `m` exacte (mm) | `m` arrondi supérieur (mm) |
|---|---|---|---|---|---|---|
| `30 1500` | `1,1459°` | `24,5714` | `24.6` | `LISIBLE` | `24,4184` | `25` |
| `20 1500` | `0,7639°` | `16,3812` | `16.4` | `PENIBLE` | `24,4184` | `25` |
| `5 500` | `0,5730°` | `12,2860` | `12.3` | `PENIBLE` | `8,1395` | `9` |
| `175 10000` | `1,0027°` | `21,5001` | `21.5` | `LISIBLE` | `162,7891` | `163` |

- **Lettre `30 1500`.** Couvre `24,5714` pixels (`24.6`), au-dessus du seuil de `20` pixels : `LISIBLE`. À `1500` mm, il faut `25` mm pour atteindre `20` pixels.
- **Lettre `20 1500`.** Couvre `16,3812` pixels (`16.4`), entre `12` et `20` : `PENIBLE`, avec la même hauteur minimale `m = 25` mm puisqu'elle est à la même distance.
- **Lettre `5 500`.** Plus petite (`5` mm) mais plus proche (`500` mm) : l'angle (`0,5730°`) donne `12,2860` pixels (`12.3`), donc `PENIBLE` (`m = 9` mm).
- **Lettre `175 10000`.** À `10` mètres, il faut `175` mm pour obtenir `21,5001` pixels (`21.5`, `LISIBLE`), et la hauteur minimale vaut `163` mm.

## **Bilan**

- Le programme calcule la densité en flottant (`2080 / 97`), convertit l'angle `2 × atan(h / (2 × d))` en degrés avant de multiplier par `D`, juge `p` avant arrondi et arrondit `m` à l'entier supérieur.
- Sur les `4` lettres testées, `2` sont `LISIBLE`, d'où `LISIBLES 2 SUR 4`.

## **Cas limite testé**
Ce cas limite regroupe plusieurs pièges de l'énoncé sur un autre casque (`1920` pixels sur `90` degrés) et quatre lettres. Il permet de vérifier quatre points précis :

- **Le seuil d'illisibilité (`p < 12`).** La lettre `10 1500` couvre environ `8,1487` pixels (`8.1`), donc `ILLISIBLE`.
- **L'identité de `m` à distance égale.** Les trois premières lettres sont à `d = 1500` mm : elles ont toutes `m = 25` mm (`24,5442` arrondi au-dessus), quelle que soit leur hauteur `h`.
- **La proportionnalité avec la distance.** Passer de `1500` mm à `5000` mm (facteur `3,333...`) fait passer `m` d'environ `24,54` mm à environ `81,81` mm (`82` mm).
- **L'évaluation du verdict sur `p` non arrondi.** Chaque verdict est déterminé à partir de la valeur flottante exacte de `p` avant formatage à une décimale.

Les entrées effectuées sont les suivantes :

```cmd
1920 90
4
10 1500
25 1500
40 1500
150 5000
```

Le résultat obtenu est le suivant :

```cmd
10 1500 8.1 ILLISIBLE 25
25 1500 20.4 LISIBLE 25
40 1500 32.6 LISIBLE 25
150 5000 36.7 LISIBLE 82
LISIBLES 3 SUR 4
```

| Lettre (`h` mm, `d` mm) | Angle `a` (°) | Pixels `p` exacts | `p` affiché | Verdict | `m` arrondi supérieur (mm) |
|---|---|---|---|---|---|
| `10 1500` | `0,3820°` | `8,1487` | `8.1` | `ILLISIBLE` | `25` |
| `25 1500` | `0,9549°` | `20,3714` | `20.4` | `LISIBLE` | `25` |
| `40 1500` | `1,5278°` | `32,5930` | `32.6` | `LISIBLE` | `25` |
| `150 5000` | `1,7187°` | `36,6665` | `36.7` | `LISIBLE` | `82` |

Trois lettres sur quatre sont lisibles (`LISIBLES 3 SUR 4`), et `m` passe bien de `25` mm à `1500` mm à `82` mm à `5000` mm.
