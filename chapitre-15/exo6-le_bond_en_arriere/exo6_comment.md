# **Sprint 15 - Exercice 6 : le bond en arrière**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
5
1 100
3 300
2 200
4 400
3 300
```

## **Sortie obtenue**

```cmd
1 1 SANS 100 AVEC 100
2 3 SANS 300 AVEC 300
3 2 SANS 200 AVEC JETE
4 4 SANS 400 AVEC 400
5 3 SANS 300 AVEC JETE
BONDS SANS 2 AVEC 0
RECUL_MAX SANS 100 AVEC 0
DESORDRE 2 SUR 5
JETES 2
```

## **Détail par paquet**

| Paquet `i` | `(n, x)` | `SANS` | `AVEC` | Max reçu avant | En désordre ? |
|---|---|---|---|---|---|
| `1` | `(1, 100)` | `100` | `100` | — | Non |
| `2` | `(3, 300)` | `300` | `300` | `1` | Non |
| `3` | `(2, 200)` | `200` (bond, recul `100`) | `JETE` | `3` | Oui |
| `4` | `(4, 400)` | `400` | `400` | `3` | Non |
| `5` | `(3, 300)` | `300` (bond, recul `100`) | `JETE` | `4` | Oui |

- **Filtrage par numéro de trame.** Les paquets `3` (`n = 2`) et `5` (`n = 3`) sont rejetés par `AVEC`, évitant tout bond (`BONDS AVEC 0`) et tout recul (`RECUL_MAX AVEC 0`).
- **Désordre vs rejets.** Deux paquets arrivent après un numéro supérieur (`DESORDRE 2 SUR 5`), et tous deux sont écartés (`JETES 2`).

## **Bilan**

- Le programme compare `SANS` et `AVEC` selon la règle `n >= dernierSeq`, compte les bonds sur les numéros de trame, calcule les reculs maximaux sur les positions affichées et gère le cas `N = 0`.

## **Cas limite testé**
Ce cas limite regroupe plusieurs pièges de l'énoncé sur l'égalité de numéro de trame, les reculs physiques sans bond et le calcul du désordre. Il permet de vérifier quatre points précis :

- **Numéro égal accepté.** Le paquet `2` (`5 450`) n'est pas jeté par `AVEC`.
- **Recul physique sans bond.** La baisse `500 -> 450` puis `450 -> 350` côté `AVEC` incrémente `RECUL_MAX AVEC` à `100` sans bond.
- **Mesure du désordre sur le maximum.** `6` après `5` n'est pas compté comme désordre.
- **Compteurs finaux.** `BONDS SANS 1 AVEC 0`, `RECUL_MAX SANS 250 AVEC 100`, `DESORDRE 1 SUR 4`, `JETES 1`.

Les entrées effectuées sont les suivantes :

```cmd
4
5 500
5 450
3 200
6 350
```

Le résultat obtenu est le suivant :

```cmd
1 5 SANS 500 AVEC 500
2 5 SANS 450 AVEC 450
3 3 SANS 200 AVEC JETE
4 6 SANS 350 AVEC 350
BONDS SANS 1 AVEC 0
RECUL_MAX SANS 250 AVEC 100
DESORDRE 1 SUR 4
JETES 1
```

| Paquet `i` | `(n, x)` | `SANS` | `AVEC` |
|---|---|---|---|
| `1` | `(5, 500)` | `500` | `500` |
| `2` | `(5, 450)` | `450` | `450` |
| `3` | `(3, 200)` | `200` | `JETE` |
| `4` | `(6, 350)` | `350` | `350` |

La sortie confirme la gestion exacte des égalités de trame et des reculs.
