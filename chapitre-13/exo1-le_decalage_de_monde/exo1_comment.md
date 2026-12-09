# **Chapitre 13 - Exercice 1 : le décalage de monde**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
2500 150
6
0 0 0 1000 100
0 -60 0 1000 100
90 0 0 300 100
0 90 0 1000 100
0 0 80 0 100
0 30 1000 0 100
```

## **Sortie obtenue**

```cmd
1 0 -250 MARCHE
2 0 -500 MARCHE
3 -44 -500 MARCHE
4 -44 -500 VERTICAL
5 -44 -500 ZONE_MORTE
6 206 -500 MARCHE
DISTANCE 794
```

## **Détail par image**

La vitesse maximale est de 2500 mm par seconde, la zone morte de 150 millièmes, et chaque image dure 100 ms.

| Image | Regard (lacet, tangage) | Manche (sx, sy) | État | Pas | Décalage (x, z) |
|---|---|---|---|---|---|
| 1 | (0, 0) | (0, 1000) | MARCHE | 250 mm vers -z | (0, -250) |
| 2 | (0, -60) | (0, 1000) | MARCHE | 250 mm vers -z | (0, -500) |
| 3 | (90, 0) | (0, 300) | MARCHE | 44,1 mm vers -x | (-44,1, -500) |
| 4 | (0, 90) | (0, 1000) | VERTICAL | Aucun | inchangé |
| 5 | (0, 0) | (80, 0) | ZONE_MORTE | Aucun | inchangé |
| 6 | (0, 30) | (1000, 0) | MARCHE | 250 mm vers +x | (205,9, -500) |

- **Image 2.** La tête est baissée de 60 degrés, mais l'avant aplati puis renormalisé garde toute sa longueur : le pas reste de 250 mm, sans plonger.
- **Image 3.** La part utile du manche vaut (0,3 - 0,15) / 0,85, soit 0,176, d'où un pas de 44,1 mm.
- **Image 4.** Le regard est vertical : la longueur de l'avant aplati est presque nulle, et le garde-fou empêche la division.
- **Image 5.** Le manche à 80 millièmes est dans la zone morte, car 80² est inférieur à 150².

## **Bilan**

- Le décalage final est de (206, -500) après arrondi à l'affichage.
- `DISTANCE` affiche la valeur 794, soit 250 + 250 + 44,1 + 250 = 794,1 arrondi au plus proche.
- Les images 4 et 5 n'ajoutent rien à la distance : aucun pas n'est fait.

## **Cas limite testé**
Ce cas limite regroupe plusieurs pièges de l'énoncé en dix images. Il permet de voir et de comprendre sept choses :

- **Le bord exact de la zone morte ne bloque pas.** À l'image 1, sx² + sy² vaut exactement dz² : ce n'est pas la zone morte, l'état est MARCHE, mais le pas est nul.
- **Un regard vertical empêche d'avancer, vers le haut comme vers le bas.** Aux images 2 et 3, le manche est à fond, mais l'état est VERTICAL et rien ne bouge.
- **La zone morte est testée avant le garde-fou.** À l'image 4, le regard est vertical, mais le manche est dans la zone morte : l'état est ZONE_MORTE.
- **La renormalisation évite de ralentir tête baissée.** À l'image 5, malgré 60 degrés de tangage, le pas vaut bien 205,4 mm : la part utile du manche en diagonale est (0,849 - 0,15) / 0,85 = 0,822, répartie à parts égales entre x et z.
- **La droite se calcule dans le plan du sol.** À l'image 6, avec un lacet de -90, le manche à droite déplace vers +z.
- **Le manche vers l'arrière fait reculer.** À l'image 7, le regard va vers +z (lacet 180, tête levée de 30 degrés), et le manche en arrière déplace de 250 mm vers -z.
- **L'arrondi ne se fait qu'à l'affichage.** Aux images 8 à 10, trois pas de 2,5 mm donnent -148, -150 et -153. En arrondissant le décalage à chaque image, on aurait obtenu -148, -151 et -154.

Les entrées effectuées sont les suivantes :

```cmd
2500 150
10
0 0 150 0 100
0 90 0 1000 100
0 -90 0 1000 100
0 90 100 0 100
0 -60 600 600 100
-90 0 1000 0 100
180 30 0 -1000 100
0 0 0 1000 1
0 0 0 1000 1
0 0 0 1000 1
```

Le résultat obtenu est le suivant :

```cmd
1 0 0 MARCHE
2 0 0 VERTICAL
3 0 0 VERTICAL
4 0 0 ZONE_MORTE
5 145 -145 MARCHE
6 145 105 MARCHE
7 145 -145 MARCHE
8 145 -148 MARCHE
9 145 -150 MARCHE
10 145 -153 MARCHE
DISTANCE 713
```

| Image | Ce qui est testé | État | Décalage affiché (x, z) |
|---|---|---|---|
| 1 | Manche (150, 0), bord exact de la zone morte | MARCHE, pas nul | (0, 0) |
| 2 | Tangage 90, manche à fond | VERTICAL | (0, 0) |
| 3 | Tangage -90, manche à fond | VERTICAL | (0, 0) |
| 4 | Tangage 90, manche (100, 0) dans la zone morte | ZONE_MORTE | (0, 0) |
| 5 | Tête baissée de 60 degrés, manche en diagonale (600, 600) | MARCHE, pas de 205,4 mm | (145, -145) |
| 6 | Lacet -90, manche à droite | MARCHE, pas de 250 mm vers +z | (145, 105) |
| 7 | Lacet 180, tangage 30, manche vers l'arrière | MARCHE, pas de 250 mm vers -z | (145, -145) |
| 8 | Pas de 2,5 mm (durée de 1 ms) | MARCHE | (145, -148) |
| 9 | Pas de 2,5 mm | MARCHE | (145, -150) |
| 10 | Pas de 2,5 mm | MARCHE | (145, -153) |

La distance vaut 205,45 + 250 + 250 + 3 × 2,5 = 712,95, arrondie à 713.