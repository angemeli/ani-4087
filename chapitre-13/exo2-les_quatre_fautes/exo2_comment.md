# **Chapitre 13 - Exercice 2 : les quatre fautes**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
2500 5
0 0 0
0 -40 0
90 25 0
0 0 20
30 -90 0
```

## **Sortie obtenue**

```cmd
1 0 2500 0 AUCUNE
2 -1607 1915 0 PLONGE LENT
3 1057 2266 0 MONTE LENT
4 0 2500 855 ROULE
5 -2500 0 0 PLONGE LENT GARDE
PLONGE 2 MONTE 1 LENT 3 ROULE 1 GARDE 1
```

## **Détail par pose**

La vitesse est de 2500 mm par seconde. Pour chaque pose, `vy` est la vitesse verticale de la version naïve, `h` sa vitesse horizontale, et `ly` son glissement latéral vertical quand on pousse le manche à droite.

| Pose | Lacet, tangage, roulis | vy | h | ly | Symptômes | Explication |
|---|---|---|---|---|---|---|
| 1 | (0, 0, 0) | 0 | 2500 | 0 | AUCUNE | Droit devant, rien à signaler |
| 2 | (0, -40, 0) | -1607 | 1915 | 0 | PLONGE LENT | La tête est baissée de 40 degrés : on plonge sous le sol et on avance moins vite |
| 3 | (90, 25, 0) | 1057 | 2266 | 0 | MONTE LENT | La tête est levée de 25 degrés : on monte, et on avance moins vite |
| 4 | (0, 0, 20) | 0 | 2500 | 855 | ROULE | La tête est penchée de 20 degrés : un pas à droite monte de 855 mm par seconde |
| 5 | (30, -90, 0) | -2500 | 0 | 0 | PLONGE LENT GARDE | Le regard va droit vers le sol : la longueur dans le plan du sol est presque nulle |

## **Bilan**

- `PLONGE` affiche la valeur 2 (poses 2 et 5), et `MONTE` la valeur 1 (pose 3).
- `LENT` affiche la valeur 3 (poses 2, 3 et 5), car `h` y est inférieur à la vitesse de 2500.
- `ROULE` affiche la valeur 1 (pose 4), et `GARDE` la valeur 1 (pose 5).
- La pose 1 n'a aucun symptôme, alors que les poses 2, 3 et 5 en cumulent plusieurs.

## **Cas limite testé**
Ce cas limite utilise une vitesse très faible, 20 mm par seconde, pour que l'arrondi joue à plein. Il permet de voir et de comprendre cinq choses :

- **On arrondit avant de comparer.** À la pose 1, un tangage de 1 degré donne `vy` = 0,35, arrondi à 0 : aucun symptôme. À la pose 2, 2 degrés donnent 0,70, arrondi à 1 : `MONTE`. Dans les deux cas, `h` vaut 19,99, arrondi à 20 : la pose n'est pas `LENT`.
- **Le roulis compte dans les deux sens.** Aux poses 4 et 5, un roulis de 2 degrés donne un `ly` de 1, et de -2 degrés un `ly` de -1 : les deux sont `ROULE`. À la pose 10, un roulis de 270 degrés donne un `ly` négatif (-20), qui compte aussi.
- **Le regard vertical déclenche `GARDE` et `LENT`.** Aux poses 6 et 7, vers le haut puis vers le bas, la longueur dans le plan du sol est presque nulle. Le roulis de la pose 6 ne produit pas de `ROULE`, car `cos(90°)` est quasi nul.
- **Le lacet ne change rien aux symptômes.** À la pose 8, un lacet de 120 degrés, sans tangage ni roulis, ne donne aucun symptôme.
- **Une pose peut cumuler plusieurs symptômes.** À la pose 9, on obtient `MONTE LENT ROULE`, affichés dans l'ordre imposé.

Les entrées effectuées sont les suivantes :

```cmd
20 10
0 1 0
0 2 0
0 -2 0
0 0 2
0 0 -2
45 90 30
-90 -90 0
120 0 0
0 45 45
0 0 270
```

Le résultat obtenu est le suivant :

```cmd
1 0 20 0 AUCUNE
2 1 20 0 MONTE
3 -1 20 0 PLONGE
4 0 20 1 ROULE
5 0 20 -1 ROULE
6 20 0 0 MONTE LENT GARDE
7 -20 0 0 PLONGE LENT GARDE
8 0 20 0 AUCUNE
9 14 14 10 MONTE LENT ROULE
10 0 20 -20 ROULE
PLONGE 2 MONTE 3 LENT 3 ROULE 4 GARDE 2
```

| Pose | Lacet, tangage, roulis | Valeurs avant arrondi (vy, h, ly) | Symptômes |
|---|---|---|---|
| 1 | (0, 1, 0) | (0,35 ; 19,997 ; 0) | AUCUNE |
| 2 | (0, 2, 0) | (0,70 ; 19,988 ; 0) | MONTE |
| 3 | (0, -2, 0) | (-0,70 ; 19,988 ; 0) | PLONGE |
| 4 | (0, 0, 2) | (0 ; 20 ; 0,70) | ROULE |
| 5 | (0, 0, -2) | (0 ; 20 ; -0,70) | ROULE |
| 6 | (45, 90, 30) | (20 ; 0 ; 0) | MONTE LENT GARDE |
| 7 | (-90, -90, 0) | (-20 ; 0 ; 0) | PLONGE LENT GARDE |
| 8 | (120, 0, 0) | (0 ; 20 ; 0) | AUCUNE |
| 9 | (0, 45, 45) | (14,14 ; 14,14 ; 10) | MONTE LENT ROULE |
| 10 | (0, 0, 270) | (0 ; 20 ; -20) | ROULE |

Le bilan se vérifie à la main : `PLONGE` touche les poses 3 et 7, `MONTE` les poses 2, 6 et 9, `LENT` les poses 6, 7 et 9, `ROULE` les poses 4, 5, 9 et 10, et `GARDE` les poses 6 et 7.