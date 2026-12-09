# **Chapitre 13 - Exercice 5 : la téléportation**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
2000
0 0
6
1 200 1200 -300 0 -1000 -1000
1 200 1200 -300 300 -1000 -1000
0 200 1200 -300 0 0 -1000
1 560 1200 -1800 0 500 -1000
0 560 1200 -1800 0 0 -1000
0 560 1200 -1800 0 0 -1000
```

## **Sortie obtenue**

```cmd
1 VISE 200 -1500
2 VISE 560 -1500
3 SAUT 560 -1500
4 VISE HORS
5 ANNULE
POSITION 560 -1500
SAUTS 1
```

## **Détail par image**

Avec une demi-salle `L = 2000` mm (zone valide de `-2000` à `2000` en `x` et `z`) et un départ en `(0, 0)`, on suit l'état de la gâchette et l'intersection du rayon avec le sol (`y = 0`) lorsque `dy < 0`.

| Image | Gâchette `g` | Origine `(ox, oy, oz)` | Direction `(dx, dy, dz)` | Point calculé `(x, z)` | Valide | Événement affiché | Position après image |
|---|---|---|---|---|---|---|---|
| 1 | 1 | `(200, 1200, -300)` | `(0, -1000, -1000)` | `(200, -1500)` | Oui | `1 VISE 200 -1500` | `(0, 0)` |
| 2 | 1 | `(200, 1200, -300)` | `(300, -1000, -1000)` | `(560, -1500)` | Oui | `2 VISE 560 -1500` | `(0, 0)` |
| 3 | 0 | `(200, 1200, -300)` | `(0, 0, -1000)` | — | — | `3 SAUT 560 -1500` | `(560, -1500)` |
| 4 | 1 | `(560, 1200, -1800)` | `(0, 500, -1000)` | — | Non (`dy >= 0`) | `4 VISE HORS` | `(560, -1500)` |
| 5 | 0 | `(560, 1200, -1800)` | `(0, 0, -1000)` | — | — | `5 ANNULE` | `(560, -1500)` |
| 6 | 0 | `(560, 1200, -1800)` | `(0, 0, -1000)` | — | — | *(aucun)* | `(560, -1500)` |

- **Images 1 et 2.** La gâchette est maintenue et le rayon descend (`dy = -1000`) : les points `(200, -1500)` puis `(560, -1500)` tombent bien dans `[-2000, 2000]`, sans déplacer l'utilisateur pendant la visée.
- **Image 3.** Le relâchement déclenche le saut vers la dernière cible valide connue, `(560, -1500)`.
- **Images 4, 5 et 6.** À l'image 4, `dy = 500` ne descend pas vers le sol (`VISE HORS`), ce qui invalide la cible courante ; à l'image 5, le relâchement annule le saut (`ANNULE`) ; à l'image 6, la gâchette était déjà relâchée, rien n'est affiché.

## **Bilan**

- La position finale au sol est `POSITION 560 -1500`.
- Un seul saut valide a été exécuté (`SAUTS 1`).

## **Cas limite testé**
Ce cas limite regroupe plusieurs pièges de l'énoncé sur sept images. Il permet de vérifier cinq points précis :

- **La troncature vers zéro sur une valeur négative.** À l'image 1, `x = (-770 × 1000) / 3000 = -256` (et non `-257`).
- **Un rayon non descendant (`dy = 0`).** À l'image 2, un rayon horizontal affiche `VISE HORS` et écrase la visée valide précédente.
- **La perte d'une cible valide avant relâchement.** À l'image 3, le relâchement après `VISE HORS` produit `ANNULE` malgré le point valide de l'image 1.
- **Un point posé exactement sur le bord (`±L`).** À l'image 4, `(1000, -1000)` est valide pour `L = 1000` et provoque `SAUT 1000 -1000` à l'image 5.
- **Une gâchette encore tenue à la dernière image.** Aux images 6 et 7, viser `(500, -500)` sans relâcher ne déclenche aucun saut supplémentaire.

Les entrées effectuées sont les suivantes :

```cmd
1000
100 -200
7
1 0 1000 0 -770 -3000 0
1 0 1000 0 0 0 -1000
0 0 1000 0 0 0 -1000
1 0 1000 0 1000 -1000 -1000
0 0 1000 0 0 -1000 0
1 1000 1000 -1000 -500 -1000 500
1 1000 1000 -1000 -500 -1000 500
```

Le résultat obtenu est le suivant :

```cmd
1 VISE -256 0
2 VISE HORS
3 ANNULE
4 VISE 1000 -1000
5 SAUT 1000 -1000
6 VISE 500 -500
7 VISE 500 -500
POSITION 1000 -1000
SAUTS 1
```

| Image | Gâchette `g` | Point calculé `(x, z)` | Valide | Événement affiché | Position après image |
|---|---|---|---|---|---|
| 1 | 1 | `(-256, 0)` | Oui | `1 VISE -256 0` | `(100, -200)` |
| 2 | 1 | — | Non (`dy = 0`) | `2 VISE HORS` | `(100, -200)` |
| 3 | 0 | — | — | `3 ANNULE` | `(100, -200)` |
| 4 | 1 | `(1000, -1000)` | Oui (bord) | `4 VISE 1000 -1000` | `(100, -200)` |
| 5 | 0 | — | — | `5 SAUT 1000 -1000` | `(1000, -1000)` |
| 6 | 1 | `(500, -500)` | Oui | `6 VISE 500 -500` | `(1000, -1000)` |
| 7 | 1 | `(500, -500)` | Oui | `7 VISE 500 -500` | `(1000, -1000)` |

La position finale reste `1000 -1000` avec un seul saut comptabilisé (`SAUTS 1`).
