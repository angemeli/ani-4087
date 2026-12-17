# **Sprint 14 - Exercice 7 : le vecteur haut oublié**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
4
0 0 -1 0 1 0 1 0 0
0 0 -1 0 0 0 1 0 0
0 0 -1 1 0 0 0 1 0
0 0 -1 0 1 0 0 1 0
```

## **Sortie obtenue**

```cmd
1 DROITE NIVEAU TRAVERS
2 SANS_DROITE INCONNU TRAVERS
3 GAUCHE NIVEAU TRAVERS
4 MILIEU DESSUS TRAVERS
INCOMPLETS 1 SUR 4
```

## **Détail par auditeur**

Les quatre auditeurs regardent vers (0, 0, -1). La droite se calcule par le produit vectoriel r = f × u, dans cet ordre.

| Auditeur | Haut donné | Droite r | Source | R, U, F | Verdict |
|---|---|---|---|---|---|
| 1 | (0, 1, 0) | (1, 0, 0) | (1, 0, 0) | 1, 0, 0 | DROITE NIVEAU TRAVERS |
| 2 | (0, 0, 0) | (0, 0, 0) | (1, 0, 0) | Aucun, aucun, 0 | SANS_DROITE INCONNU TRAVERS |
| 3 | (1, 0, 0) | (0, -1, 0) | (0, 1, 0) | -1, 0, 0 | GAUCHE NIVEAU TRAVERS |
| 4 | (0, 1, 0) | (1, 0, 0) | (0, 1, 0) | 0, 1, 0 | MILIEU DESSUS TRAVERS |

- **Auditeur 2.** On n'a donné que l'avant, le haut est nul : il n'y a pas de droite, et la gauche et la droite se confondent.
- **Auditeur 3.** La tête est penchée : l'oreille droite regarde le sol. Une source au-dessus de la tête est donc à gauche.
- **Auditeur 4.** La même source au-dessus, tête droite : elle est au milieu et au-dessus.

## **Bilan**

- `INCOMPLETS` affiche `1 SUR 4` : seul l'auditeur 2 est incomplet.
- La même source, au-dessus du monde, se retrouve à gauche avec la tête penchée (auditeur 3) et au milieu avec la tête droite (auditeur 4) : c'est ce qu'un haut faux ou oublié fausse.

## **Cas limite testé**
Ce cas limite regroupe plusieurs pièges de l'énoncé en sept auditeurs. Il permet de voir et de comprendre cinq choses :

- **Les vecteurs ne sont pas forcément unitaires.** À la ligne 1, avec un avant de longueur 5 et un haut de longueur 3, seul le signe des produits compte : r = (15, 0, 0) et R = -30, donc GAUCHE.
- **Une tête à l'envers inverse les côtés.** À la ligne 2, avec un haut vers le bas, la même source (1, 0, 0) que l'auditeur 1 de l'exemple passe de DROITE à GAUCHE.
- **Une droite nulle ne veut pas dire un haut nul.** À la ligne 3, le haut (0, 0, -3) est parallèle à l'avant : il n'y a pas de droite (SANS_DROITE), mais la hauteur est bien calculée (DESSOUS), et la source est derrière (DERRIERE). Il en va de même à la ligne 7, avec un avant nul et un haut non nul.
- **Un auditeur incomplet n'est compté qu'une fois.** À la ligne 4, tous les vecteurs de la tête sont nuls : le côté et la hauteur sont inconnus, mais l'auditeur ne compte que pour un dans `INCOMPLETS`.
- **Les trois mots sont indépendants.** À la ligne 5, la source nulle donne MILIEU NIVEAU TRAVERS. À la ligne 6, une source derrière et en dessous de la tête reste au milieu, mais en DESSOUS et DERRIERE.

Les entrées effectuées sont les suivantes :

```cmd
7
0 0 -5 0 3 0 -2 0 0
0 0 -1 0 -1 0 1 0 0
0 0 -1 0 0 -3 0 0 1
0 0 0 0 0 0 5 5 5
0 0 -1 0 1 0 0 0 0
0 0 -1 0 1 0 0 -2 3
0 0 0 0 1 0 1 1 1
```

Le résultat obtenu est le suivant :

```cmd
1 GAUCHE NIVEAU TRAVERS
2 GAUCHE NIVEAU TRAVERS
3 SANS_DROITE DESSOUS DERRIERE
4 SANS_DROITE INCONNU TRAVERS
5 MILIEU NIVEAU TRAVERS
6 MILIEU DESSOUS DERRIERE
7 SANS_DROITE DESSUS TRAVERS
INCOMPLETS 3 SUR 7
```

| Ligne | Avant, haut | Droite r | Source | R, U, F | Verdict |
|---|---|---|---|---|---|
| 1 | (0, 0, -5), (0, 3, 0) | (15, 0, 0) | (-2, 0, 0) | -30, 0, 0 | GAUCHE NIVEAU TRAVERS |
| 2 | (0, 0, -1), (0, -1, 0) | (-1, 0, 0) | (1, 0, 0) | -1, 0, 0 | GAUCHE NIVEAU TRAVERS |
| 3 | (0, 0, -1), (0, 0, -3) | (0, 0, 0) | (0, 0, 1) | Aucun, -3, -1 | SANS_DROITE DESSOUS DERRIERE |
| 4 | (0, 0, 0), (0, 0, 0) | (0, 0, 0) | (5, 5, 5) | Aucun, aucun, 0 | SANS_DROITE INCONNU TRAVERS |
| 5 | (0, 0, -1), (0, 1, 0) | (1, 0, 0) | (0, 0, 0) | 0, 0, 0 | MILIEU NIVEAU TRAVERS |
| 6 | (0, 0, -1), (0, 1, 0) | (1, 0, 0) | (0, -2, 3) | 0, -2, -3 | MILIEU DESSOUS DERRIERE |
| 7 | (0, 0, 0), (0, 1, 0) | (0, 0, 0) | (1, 1, 1) | Aucun, 1, 0 | SANS_DROITE DESSUS TRAVERS |

Les auditeurs incomplets sont ceux des lignes 3, 4 et 7 : leur droite est nulle, et celui de la ligne 4 a aussi un haut nul, sans être compté deux fois.
