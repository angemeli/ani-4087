# **Sprint 14 - Exercice 5 : l'interface en surface**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
0 1500 0 800 400
1024 512
5
100 1400 600 -30 20 -300
0 1500 500 10 0 0
0 1500 -200 0 0 1
900 1310 700 10 0 -100
0 1500 400 0 0 5
```

## **Sortie obtenue**

```cmd
1 PIXEL 563 332
2 PARALLELE
3 DOS
4 HORS
5 OPPOSE
TOUCHES 1 SUR 5
```

## **Détail par rayon**

Le panneau mesure 800 × 400 mm, centré en (0, 1500), dans le plan z = 0 : il va de -400 à 400 en x, et de 1300 à 1700 en y. L'image de l'interface fait 1024 × 512 pixels.

| Rayon | Origine | Direction | Verdict | Explication |
|---|---|---|---|---|
| 1 | (100, 1400, 600) | (-30, 20, -300) | PIXEL 563 332 | La main est devant (oz = 600) et le rayon va vers le panneau : t = 2, donc x = 40 et y = 1440. Alors u = 0,55 et v = 0,65, soit les pixels 563,2 et 332,8, dont on garde la partie entière |
| 2 | (0, 1500, 500) | (10, 0, 0) | PARALLELE | dz vaut 0 : le rayon ne rencontre jamais le plan |
| 3 | (0, 1500, -200) | (0, 0, 1) | DOS | oz = -200 est inférieur à zp : la main est derrière le panneau |
| 4 | (900, 1310, 700) | (10, 0, -100) | HORS | t = 7, donc x = 970 et u = 1,71 : le point dépasse le bord droit |
| 5 | (0, 1500, 400) | (0, 0, 5) | OPPOSE | dz est positif : le rayon s'éloigne du panneau |

## **Bilan**

- Un seul rayon touche l'image : le rayon 1, au pixel (563, 332).
- Les trois refus (`DOS`, `PARALLELE`, `OPPOSE`) sont testés avant tout calcul, et le rayon 4 est le seul qui atteint le plan sans toucher le panneau.
- `TOUCHES` affiche `1 SUR 5`.

## **Cas limite testé**
Ce cas limite utilise un panneau de 601 × 300 mm, centré en (0, 1200), dans le plan z = 100, avec une image de 60 × 30 pixels. Sa largeur est impaire : ses bords sont à -300,5 et 300,5 en x, et à 1050 et 1350 en y. Il permet de voir et de comprendre sept choses :

- **Une main dans le plan du panneau est `DOS`.** Au rayon 1, oz vaut exactement zp : même avec un dz négatif, le rayon est refusé. Au rayon 2, la main est derrière le panneau.
- **L'ordre des refus.** Un dz nul donne `PARALLELE` (rayon 3), et un dz positif donne `OPPOSE` (rayon 4), tous deux avec la main devant le panneau.
- **Les pixels se comptent depuis le haut.** Au rayon 5, un point juste à l'intérieur du coin haut gauche tombe sur le pixel (0, 0) : la ligne 0 est en haut, alors que y grandit vers le haut.
- **Le dernier pixel.** Au rayon 6, un point juste à l'intérieur du coin bas droit tombe sur le pixel (59, 29), le dernier de l'image.
- **Juste en dehors, c'est `HORS`.** Au rayon 7, x = 301 dépasse le bord droit (u légèrement supérieur à 1). Au rayon 8, y = 1351 dépasse le bord haut (v légèrement négatif).
- **`t` n'est pas toujours entier.** Au rayon 9, t vaut 5/3 : on obtient le pixel (31, 14). Avec une division entière (t = 1), on aurait trouvé le pixel (30, 14).
- **Un rayon oblique, avec une origine négative en x.** Le rayon 10 touche le pixel (24, 22).

Les entrées effectuées sont les suivantes :

```cmd
0 1200 100 601 300
60 30
10
0 1200 100 0 0 -1
0 1200 50 0 0 -5
0 1200 400 7 -3 0
0 1200 400 7 -3 4
-300 1349 200 0 0 -1
300 1051 200 0 0 -1
301 1200 200 0 0 -1
0 1351 200 0 0 -1
0 1203 150 10 0 -30
-100 1100 300 21 14 -100
```

Le résultat obtenu est le suivant :

```cmd
1 DOS
2 DOS
3 PARALLELE
4 OPPOSE
5 PIXEL 0 0
6 PIXEL 59 29
7 HORS
8 HORS
9 PIXEL 31 14
10 PIXEL 24 22
TOUCHES 4 SUR 10
```

| Rayon | Point touché (x, y) | (u, v) | Verdict |
|---|---|---|---|
| 1 | Aucun (oz = zp) | | DOS |
| 2 | Aucun (oz < zp) | | DOS |
| 3 | Aucun (dz = 0) | | PARALLELE |
| 4 | Aucun (dz > 0) | | OPPOSE |
| 5 | (-300, 1349) | (0,0008 ; 0,0033) | PIXEL 0 0 |
| 6 | (300, 1051) | (0,9992 ; 0,9967) | PIXEL 59 29 |
| 7 | (301, 1200) | (1,0008 ; 0,5) | HORS (u ≥ 1) |
| 8 | (0, 1351) | (0,5 ; -0,0033) | HORS (v < 0) |
| 9 | (16,67 ; 1203) | (0,5277 ; 0,49) | PIXEL 31 14 |
| 10 | (-58, 1128) | (0,4035 ; 0,74) | PIXEL 24 22 |

Quatre rayons touchent l'image (5, 6, 9 et 10), d'où `TOUCHES 4 SUR 10`.
