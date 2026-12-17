# **Sprint 14 - Exercice 6 : l'auditeur qui suit**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
0 170 0
150 120 0
SUIVIE
6
0 45 90 135 180 270
```

## **Sortie obtenue**

```cmd
0 0.016 0.616 DROITE
45 0.104 0.528 DROITE
90 0.316 0.316 INCERTAIN
135 0.528 0.104 GAUCHE
180 0.616 0.016 GAUCHE
270 0.316 0.316 INCERTAIN
DIFFERENTES 5
```

## **Détail par lacet**

La tête est en (0, 170, 0) et la source en (150, 120, 0). Le vecteur de la tête à la source vaut (1,5 ; -0,5 ; 0) mètre, sa longueur 1,581 mètre, supérieure à un mètre : l'atténuation vaut donc 1 / 1,581 = 0,632. Pour un lacet L, la droite de la tête vaut (cos L, 0, -sin L), et c = (vx × cos L - vz × sin L) / dist.

| Lacet | Droite de la tête | c | g | d | Côté |
|---|---|---|---|---|---|
| 0 | (1, 0, 0) | 0,949 | 0,016 | 0,616 | DROITE |
| 45 | (0,707 ; 0 ; -0,707) | 0,671 | 0,104 | 0,528 | DROITE |
| 90 | (0, 0, -1) | 0 | 0,316 | 0,316 | INCERTAIN |
| 135 | (-0,707 ; 0 ; -0,707) | -0,671 | 0,528 | 0,104 | GAUCHE |
| 180 | (-1, 0, 0) | -0,949 | 0,616 | 0,016 | GAUCHE |
| 270 | (0, 0, 1) | 0 | 0,316 | 0,316 | INCERTAIN |

- **Lacet 0.** d dépasse 1,3 fois g : la source est du côté droit.
- **Lacets 90 et 270.** La source est devant ou derrière la tête, et les deux oreilles reçoivent le même gain : on ne sait pas de quel côté elle est, d'où INCERTAIN.
- **Lacet 180.** Les gains s'échangent par rapport au lacet 0 : la source passe à gauche.

## **Bilan**

- Le côté change quatre fois en un tour : DROITE, DROITE, INCERTAIN, GAUCHE, GAUCHE, INCERTAIN. La source n'a pourtant jamais bougé, seule la tête a tourné.
- `DIFFERENTES` affiche la valeur 5 : le couple (0,316 ; 0,316) du lacet 270 est déjà sorti au lacet 90.

## **Cas limite testé**
Ce cas limite place la source à 72 centimètres de la tête, sous le plancher d'un mètre : la tête est en (0, 150, 0), la source en (-40, 150, 60), et le vecteur de la tête à la source vaut (-0,4 ; 0 ; 0,6) mètre. Il permet de voir et de comprendre quatre choses :

- **Le plancher d'un mètre.** La distance vaut 0,72 mètre : l'atténuation reste à 1, au lieu de monter à 1,39, et la somme g + d vaut exactement 1 à chaque ligne.
- **Les lacets négatifs et supérieurs à 360.** 360 redonne les gains de 0, et 450 comme -270 redonnent ceux de 90 : ces lignes n'ajoutent pas de nouveau couple, d'où `DIFFERENTES 4` pour 6 lignes.
- **Le côté dépend uniquement du lacet.** La source ne bouge pas, mais le lacet -90 donne DROITE, alors que les lacets 0, 45 et 450 donnent GAUCHE.
- **Le mode FIGEE.** En relançant la même entrée avec ce mot, toutes les lignes reprennent les gains du premier lacet (-90), alors que la colonne des lacets affichés reste celle de l'entrée : c'est le cas d'une application qui oublie de transmettre l'orientation de la tête.

Les entrées effectuées sont les suivantes :

```cmd
0 150 0
-40 150 60
SUIVIE
6
-90 0 45 360 450 -270
```

Le résultat obtenu est le suivant :

```cmd
-90 0.084 0.916 DROITE
0 0.777 0.223 GAUCHE
45 0.990 0.010 GAUCHE
360 0.777 0.223 GAUCHE
450 0.916 0.084 GAUCHE
-270 0.916 0.084 GAUCHE
DIFFERENTES 4
```

| Lacet | Lacet équivalent | c | g | d | Côté |
|---|---|---|---|---|---|
| -90 | 270 | 0,832 | 0,084 | 0,916 | DROITE |
| 0 | 0 | -0,555 | 0,777 | 0,223 | GAUCHE |
| 45 | 45 | -0,981 | 0,990 | 0,010 | GAUCHE |
| 360 | 0 | -0,555 | 0,777 | 0,223 | GAUCHE |
| 450 | 90 | -0,832 | 0,916 | 0,084 | GAUCHE |
| -270 | 90 | -0,832 | 0,916 | 0,084 | GAUCHE |

Quatre couples différents apparaissent : (0,084 ; 0,916), (0,777 ; 0,223), (0,990 ; 0,010) et (0,916 ; 0,084).

Les entrées effectuées pour le mode FIGEE sont les mêmes, avec ce mot à la place de SUIVIE :

```cmd
0 150 0
-40 150 60
FIGEE
6
-90 0 45 360 450 -270
```

Le résultat obtenu est le suivant :

```cmd
-90 0.084 0.916 DROITE
0 0.084 0.916 DROITE
45 0.084 0.916 DROITE
360 0.084 0.916 DROITE
450 0.084 0.916 DROITE
-270 0.084 0.916 DROITE
DIFFERENTES 1
```

Les six lignes ont les gains du premier lacet (-90), d'où un seul couple différent.
