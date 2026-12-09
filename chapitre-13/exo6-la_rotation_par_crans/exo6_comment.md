# **Chapitre 13 - Exercice 6 : la rotation par crans**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
700 30
10
0
900
900
900
900
0
0
-800
-800
0
```

## **Sortie obtenue**

```cmd
1 0 0
2 30 30
3 0 30
4 0 30
5 0 30
6 0 30
7 0 30
8 -30 0
9 0 0
10 0 0
CRANS 2 SANS_ARMEMENT 6
```

## **Détail par image**

Avec un seuil `S = 700` millièmes et un cran `C = 30` degrés, le manche démarre désarmé (`arme = faux`) et le cumul vaut `0`.

| Image | Axe `a` | `|a| > S` | État avant image | Pivot (°) | Lacet (°) | État après image | Sans armement |
|---|---|---|---|---|---|---|---|
| 1 | 0 | Non | Désarmé | 0 | 0 | Désarmé | 0 |
| 2 | 900 | Oui | Désarmé | 30 | 30 | Armé | 1 |
| 3 | 900 | Oui | Armé | 0 | 30 | Armé | 2 |
| 4 | 900 | Oui | Armé | 0 | 30 | Armé | 3 |
| 5 | 900 | Oui | Armé | 0 | 30 | Armé | 4 |
| 6 | 0 | Non | Armé | 0 | 30 | Désarmé | 4 |
| 7 | 0 | Non | Désarmé | 0 | 30 | Désarmé | 4 |
| 8 | -800 | Oui | Désarmé | -30 | 0 | Armé | 5 |
| 9 | -800 | Oui | Armé | 0 | 0 | Armé | 6 |
| 10 | 0 | Non | Armé | 0 | 0 | Désarmé | 6 |

- **Image 2.** L'axe vaut `900 > 700` alors que le manche n'est pas armé : on tourne d'un cran de `30°` et le manche passe à l'état armé.
- **Images 3 à 5.** Le manche reste maintenu à `900`, mais comme il est déjà armé, aucun pivot supplémentaire n'est déclenché. Sans armement, ces trois images auraient ajouté `90°` de rotation involontaire.
- **Image 6.** L'axe retombe à `0`, ce qui vérifie `2 × |0| < 700` : le manche se désarme et redevient prêt pour le geste suivant.
- **Images 8 et 9.** Le manche est poussé à `-800` : seul le premier franchissement (image 8) déclenche `-30°` et ramène le lacet à `0°`, tandis que l'image 9 est ignorée car le manche est armé.

## **Bilan**

- `CRANS` vaut `2` (un cran à droite à l'image 2, un cran à gauche à l'image 8).
- `SANS_ARMEMENT` vaut `6` (toutes les images où `|a| > 700` : images 2, 3, 4, 5, 8 et 9).

## **Cas limite testé**
Ce cas limite regroupe plusieurs pièges de l'énoncé sur huit images. Il permet de vérifier quatre points précis :

- **Un axe égal au seuil (`|a| == S`).** À l'image 1 (`a = 600` pour `S = 600`), le seuil n'est pas franchi : aucun cran n'est déclenché ni compté dans `SANS_ARMEMENT`.
- **La limite exacte de désarmement (`2 × |a| == S`).** À l'image 3 (`a = 300`), `2 × 300 = 600` n'est pas strictement inférieur à `600` : le manche reste armé.
- **Un basculement direct de l'autre côté sans relâcher.** À l'image 4 (`a = -900`), bien que `|-900| > 600`, le manche est encore armé par l'image 2 et ne tourne pas.
- **Le désarmement sous la moitié du seuil puis un cran opposé.** À l'image 5 (`a = 200`, `2 × 200 < 600`), le manche se désarme, permettant un cran de `-45°` à l'image 6 (`a = -700`), tandis que les images 7 et 8 restent bloquées par l'armement.

Les entrées effectuées sont les suivantes :

```cmd
600 45
8
600
800
300
-900
200
-700
-700
-700
```

Le résultat obtenu est le suivant :

```cmd
1 0 0
2 45 45
3 0 45
4 0 45
5 0 45
6 -45 0
7 0 0
8 0 0
CRANS 2 SANS_ARMEMENT 5
```

| Image | Axe `a` | `|a| > S` | État avant image | Pivot (°) | Lacet (°) | État après image | Sans armement |
|---|---|---|---|---|---|---|---|
| 1 | 600 | Non | Désarmé | 0 | 0 | Désarmé | 0 |
| 2 | 800 | Oui | Désarmé | 45 | 45 | Armé | 1 |
| 3 | 300 | Non | Armé | 0 | 45 | Armé | 1 |
| 4 | -900 | Oui | Armé | 0 | 45 | Armé | 2 |
| 5 | 200 | Non | Armé | 0 | 45 | Désarmé | 2 |
| 6 | -700 | Oui | Désarmé | -45 | 0 | Armé | 3 |
| 7 | -700 | Oui | Armé | 0 | 0 | Armé | 4 |
| 8 | -700 | Oui | Armé | 0 | 0 | Armé | 5 |

Seuls `2` crans effectifs sont déclenchés contre `5` sans armement, et le lacet revient proprement à `0°`.
