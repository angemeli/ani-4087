# **Chapitre 13 - Exercice 3 : le décalage appliqué à moitié**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
3
0 -500
0 -500
300 0
0 1600 0
4
main_gauche S -200 1100 -300
main_droite S 250 1050 -350
tasse S 250 1000 -450
table D 0 750 -1500
```

## **Sortie obtenue**

```cmd
DECALAGE 300 -1000
main_gauche JUSTE -200 -500 -300 MOITIE -500 -500 700
main_droite JUSTE 250 -550 -350 MOITIE -50 -550 650
tasse JUSTE 250 -600 -450 MOITIE -50 -600 550
table JUSTE -300 -850 -500 MOITIE -300 -850 -500
DECROCHES main_gauche main_droite tasse
```

## **Détail par objet**

Les trois pas donnent un décalage de (300, -1000) : on a avancé d'un mètre, et glissé de 30 centimètres. La caméra est donc en (300, 1600, -1000) dans les deux versions. Ce que voit l'utilisateur est la position de l'objet moins celle de la caméra.

| Objet | Type | Position donnée | Version juste | Version à moitié | Décroché |
|---|---|---|---|---|---|
| main_gauche | S | (-200, 1100, -300) | (-200, -500, -300) | (-500, -500, 700) | Oui |
| main_droite | S | (250, 1050, -350) | (250, -550, -350) | (-50, -550, 650) | Oui |
| tasse | S | (250, 1000, -450) | (250, -600, -450) | (-50, -600, 550) | Oui |
| table | D | (0, 750, -1500) | (-300, -850, -500) | (-300, -850, -500) | Non |

- **Version juste.** Les objets suivis reçoivent le même décalage que la caméra : la main gauche passe en (100, 1100, -1300) dans le monde, et se voit en (-200, -500, -300), devant soi, là où elle doit être.
- **Version à moitié.** La main gauche est restée en (-200, 1100, -300) : vue de la caméra, elle est en (-500, -500, 700), soit 70 centimètres derrière soi.
- **Le décor.** La table se voit au même endroit dans les deux versions, puisqu'un objet de type D n'est jamais décalé.

## **Bilan**

- `DECALAGE` affiche (300, -1000), la somme des trois pas.
- Les deux mains et la tasse sont décrochées : leurs deux versions diffèrent.
- La table n'est pas décrochée : le défaut ne se voit que sur ce qui est suivi.

## **Cas limite testé**
Ce cas limite regroupe plusieurs pièges de l'énoncé avec cinq objets. Il permet de voir et de comprendre cinq choses :

- **Des pas qui s'annulent en partie.** Les pas en x s'annulent (250 - 250 + 40 - 40 = 0), mais pas ceux en z (-400 + 100 + 0 - 60 = -360) : le décalage vaut (0, -360), et les objets suivis sont quand même décrochés, uniquement en z.
- **La hauteur ne reçoit jamais de décalage.** La composante y est la même dans les deux versions, pour tous les objets.
- **Un objet collé à la tête.** `casque` est à la position de la tête : en version juste, il reste exactement en (0, 0, 0), alors qu'en version à moitié il se retrouve à 360 mm derrière soi.
- **Le décor se voit pareil.** `sol` et `mur`, proches ou lointains, ont deux versions identiques.
- **L'ordre des décrochés suit celui de l'entrée.** Les objets de décor sont sautés : `main`, `casque`, puis `sac`.

Les entrées effectuées sont les suivantes :

```cmd
4
250 -400
-250 100
40 0
-40 -60
100 1700 200
5
main S 150 1200 -100
sol D 0 0 0
casque S 100 1700 200
mur D -3000 1500 -4000
sac S -300 900 100
```

Le résultat obtenu est le suivant :

```cmd
DECALAGE 0 -360
main JUSTE 50 -500 -300 MOITIE 50 -500 60
sol JUSTE -100 -1700 160 MOITIE -100 -1700 160
casque JUSTE 0 0 0 MOITIE 0 0 360
mur JUSTE -3100 -200 -3840 MOITIE -3100 -200 -3840
sac JUSTE -400 -800 -100 MOITIE -400 -800 260
DECROCHES main casque sac
```

La caméra est en (100, 1700, -160), la tête étant suivie en (100, 1700, 200).

| Objet | Type | Position donnée | Version juste | Version à moitié | Décroché |
|---|---|---|---|---|---|
| main | S | (150, 1200, -100) | (50, -500, -300) | (50, -500, 60) | Oui |
| sol | D | (0, 0, 0) | (-100, -1700, 160) | (-100, -1700, 160) | Non |
| casque | S | (100, 1700, 200) | (0, 0, 0) | (0, 0, 360) | Oui |
| mur | D | (-3000, 1500, -4000) | (-3100, -200, -3840) | (-3100, -200, -3840) | Non |
| sac | S | (-300, 900, 100) | (-400, -800, -100) | (-400, -800, 260) | Oui |

Les trois objets suivis sont décrochés, uniquement en z, et les deux objets de décor ne le sont pas.