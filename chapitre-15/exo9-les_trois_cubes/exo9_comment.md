# **Sprint 15 - Exercice 9 : les trois cubes**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
7 FILTRE
0 1700 0
3 ROUGE VERT BLEU
4
7 0 1700 0 0
3 1000 1650 -2000 2
5 -800 1800 -1500 1
3 1000 1650 -1950 2
```

## **Sortie obtenue**

```cmd
7 SOI IGNORE
3 COULEUR ROUGE REGARD 1000 1650 -1900
5 COULEUR VERT REGARD -900 1800 -1500
3 COULEUR ROUGE REGARD 1000 1650 -1850
DESSINES 3 CUBES 9
ECRAN NORMAL
```

## **Détail par pose**

| Pose | `id` | Position `(hx, hy, hz)` | `k` norm | Avant `(fx, fz)` | Couleur | Repère `REGARD` |
|---|---|---|---|---|---|---|
| `1` | `7` | `(0, 1700, 0)` | `0` | `(0, -1)` | — (`SOI IGNORE`) | — |
| `2` | `3` | `(1000, 1650, -2000)` | `2` | `(0, 1)` | `ROUGE` | `1000 1650 -1900` |
| `3` | `5` | `(-800, 1800, -1500)` | `1` | `(-1, 0)` | `VERT` | `-900 1800 -1500` |
| `4` | `3` | `(1000, 1650, -1950)` | `2` | `(0, 1)` | `ROUGE` | `1000 1650 -1850` |

- **Filtre actif.** L'identifiant `7` est ignoré et ne consomme aucun rang de couleur.
- **Stabilité de couleur.** `3` conserve `ROUGE` lors de sa seconde apparition.

## **Bilan**

- Le programme filtre sa propre identité en mode `FILTRE`, attribue et conserve une couleur par identifiant dessiné, calcule le repère de regard selon le lacet normalisé et teste l'inclusion stricte des yeux dans chaque cube (`DESSINES 3 CUBES 9`, `ECRAN NORMAL`).

## **Cas limite testé**
Ce cas limite regroupe plusieurs pièges de l'énoncé sur le mode `SANS_FILTRE`, la normalisation d'un lacet négatif et le recyclage de la palette. Il permet de vérifier quatre points précis :

- **Auto-affichage en `SANS_FILTRE`.** La propre tête de l'utilisateur est dessinée et déclenche `ECRAN UNI`.
- **Lacet négatif (`k = -1`).** Ramené à `3`, donnant l'avant `(1, 0)` et le repère `100 1700 0`.
- **Rang de couleur cyclique (`rang % C`).** `3` réutilise `VERT`.
- **Comptage des cubes.** `4` personnes $\rightarrow$ `DESSINES 4 CUBES 12`.

Les entrées effectuées sont les suivantes :

```cmd
7 SANS_FILTRE
0 1700 0
2 ROUGE VERT
4
7 0 1700 0 -1
1 500 1700 0 0
2 600 1700 0 0
3 700 1700 0 0
```

Le résultat obtenu est le suivant :

```cmd
7 COULEUR ROUGE REGARD 100 1700 0
1 COULEUR VERT REGARD 500 1700 -100
2 COULEUR ROUGE REGARD 600 1700 -100
3 COULEUR VERT REGARD 700 1700 -100
DESSINES 4 CUBES 12
ECRAN UNI
```

| Pose | `id` | `k` norm | Couleur | Repère `REGARD` |
|---|---|---|---|---|
| `1` | `7` | `3` | `ROUGE` | `100 1700 0` |
| `2` | `1` | `0` | `VERT` | `500 1700 -100` |
| `3` | `2` | `0` | `ROUGE` | `600 1700 -100` |
| `4` | `3` | `0` | `VERT` | `700 1700 -100` |

La sortie confirme `ECRAN UNI` et le recyclage de la palette.
