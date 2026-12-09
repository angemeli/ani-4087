# **Chapitre 13 - Exercice 7 : le vignettage**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
2500 600 40 25 72 10
0
2500
2500
2500
2500
2500
2500
1250
0
0
```

## **Sortie obtenue**

```cmd
1 0 0
2 600 40
3 600 80
4 600 120
5 600 160
6 600 200
7 600 240
8 300 280
9 0 255
10 0 230
FERMETURE 15 IMAGES 208 MS
OUVERTURE 24 IMAGES 333 MS
MAX 280 IMAGES_ASSOMBRIES 9
```

## **Détail par image**

Avec `vmax = 2500` mm/s, une fermeture maximale `F = 600` millièmes, un pas de fermeture `Pf = 40`, un pas d'ouverture `Po = 25` et une fréquence `hz = 72` images/s, la fermeture démarre à `c = 0`.

| Image | Vitesse (mm/s) | Cible (millièmes) | Variation | Fermeture `c` (millièmes) | Assombrie |
|---|---|---|---|---|---|
| 1 | 0 | 0 | `0` | 0 | Non |
| 2 | 2500 | 600 | `+40` | 40 | Oui |
| 3 | 2500 | 600 | `+40` | 80 | Oui |
| 4 | 2500 | 600 | `+40` | 120 | Oui |
| 5 | 2500 | 600 | `+40` | 160 | Oui |
| 6 | 2500 | 600 | `+40` | 200 | Oui |
| 7 | 2500 | 600 | `+40` | 240 | Oui |
| 8 | 1250 | 300 | `+40` | 280 | Oui |
| 9 | 0 | 0 | `-25` | 255 | Oui |
| 10 | 0 | 0 | `-25` | 230 | Oui |

- **Image 1.** À l'arrêt, la cible vaut `0` : la fermeture reste à `0`.
- **Images 2 à 7.** À pleine vitesse (`2500` mm/s), la cible vaut `600`, mais la fermeture monte progressivement de `Pf = 40` par image jusqu'à `240` pour rester imperceptible.
- **Image 8.** La vitesse redescend à `1250` mm/s (cible `300`) : comme `c = 240 < 300`, le vignettage continue de se fermer de `+40` pour atteindre son maximum à `280`.
- **Images 9 et 10.** À l'arrêt (cible `0`), la fermeture décroît de `Po = 25` par image (`255` puis `230`).

## **Bilan**

- `FERMETURE` demande `ceil(600 / 40) = 15` images, soit `15 × 1000 / 72 = 208` ms (entre deux et trois dixièmes de seconde).
- `OUVERTURE` demande `ceil(600 / 25) = 24` images, soit `24 × 1000 / 72 = 333` ms.
- `MAX` vaut `280` millièmes (atteint à l'image 8) et `IMAGES_ASSOMBRIES` compte `9` images (de l'image 2 à l'image 10).

## **Cas limite testé**
Ce cas limite regroupe plusieurs pièges de l'énoncé sur cinq images. Il permet de vérifier quatre points précis :

- **Une vitesse supérieure à `vmax`.** À l'image 1 (`4000` mm/s > `2000` mm/s), la vitesse est écrêtée à `2000` mm/s pour plafonner la cible à `F = 500`.
- **Le blocage exact sur la cible lors de l'ouverture.** À l'image 2 (`c = 300`, `cible = 125`, `Po = 400`), `300 - 400 = -100` passerait sous la cible : `c` s'arrête donc exactement à `125`.
- **Un retour complet à `0` qui n'est pas compté comme image assombrie.** À l'image 3 (`c = 125`, `cible = 0`, `Po = 400`), `c` retombe à `0` et n'est pas comptabilisé dans `IMAGES_ASSOMBRIES`.
- **L'arrondi à l'entier supérieur pour `FERMETURE` et `OUVERTURE`.** `ceil(500 / 300) = 2` images et `ceil(500 / 400) = 2` images, soit `33` ms chacune à `60` Hz.

Les entrées effectuées sont les suivantes :

```cmd
2000 500 300 400 60 5
4000
500
0
0
0
```

Le résultat obtenu est le suivant :

```cmd
1 500 300
2 125 125
3 0 0
4 0 0
5 0 0
FERMETURE 2 IMAGES 33 MS
OUVERTURE 2 IMAGES 33 MS
MAX 300 IMAGES_ASSOMBRIES 2
```

| Image | Vitesse (mm/s) | Vitesse bornée (mm/s) | Cible (millièmes) | Fermeture `c` (millièmes) | Assombrie |
|---|---|---|---|---|---|
| 1 | 4000 | 2000 | 500 | 300 | Oui |
| 2 | 500 | 500 | 125 | 125 | Oui |
| 3 | 0 | 0 | 0 | 0 | Non |
| 4 | 0 | 0 | 0 | 0 | Non |
| 5 | 0 | 0 | 0 | 0 | Non |

La fermeture atteint `MAX 300` à la première image et seules les images 1 et 2 restent assombries (`IMAGES_ASSOMBRIES 2`).
