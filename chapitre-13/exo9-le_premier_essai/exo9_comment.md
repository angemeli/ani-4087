# **Chapitre 13 - Exercice 9 : le premier essai**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
300 9
0 MOUVEMENT TETE
20 MOUVEMENT CONSTANTE
60 MOUVEMENT ACCELERE
75 MOUVEMENT ROTATION
110 MOUVEMENT CONSTANTE
150 SIGNE silence
170 MOUVEMENT ROTATION
190 SIGNE paleur
230 MOUVEMENT TETE
```

## **Sortie obtenue**

```cmd
SEGMENT 0 20 TETE NUL
SEGMENT 20 60 CONSTANTE FAIBLE
SEGMENT 60 75 ACCELERE FORT
SEGMENT 75 110 ROTATION TRES_FORT
SEGMENT 110 170 CONSTANTE FAIBLE
SEGMENT 170 230 ROTATION TRES_FORT
SEGMENT 230 300 TETE NUL
PREMIER_SIGNE 150 silence
ARRET 150
CONFLIT 50
DE_TROP 150
```

## **Détail par segment et chronologie**

L'essai dure `T = 300` secondes et comporte `N = 9` événements (`7` changements de mouvement et `2` signes observés). Chaque mouvement ouvre un segment jusqu'au mouvement suivant ou jusqu'à `T`.

| Segment | Début (s) | Fin (s) | Durée (s) | Genre | Risque | Cumulé dans `CONFLIT` avant `ARRET = 150` |
|---|---|---|---|---|---|---|
| 1 | 0 | 20 | 20 | `TETE` | `NUL` | 0 s |
| 2 | 20 | 60 | 40 | `CONSTANTE` | `FAIBLE` | 0 s |
| 3 | 60 | 75 | 15 | `ACCELERE` | `FORT` | 15 s |
| 4 | 75 | 110 | 35 | `ROTATION` | `TRES_FORT` | 35 s |
| 5 | 110 | 170 | 60 | `CONSTANTE` | `FAIBLE` | 0 s |
| 6 | 170 | 230 | 60 | `ROTATION` | `TRES_FORT` | 0 s (après arrêt) |
| 7 | 230 | 300 | 70 | `TETE` | `NUL` | 0 s (après arrêt) |

- **Premier signe (`t = 150`, `silence`).** C'est le premier signal visible de malaise : l'observateur aurait dû arrêter l'essai à cet instant (`ARRET 150`), avant même le second signe (`190 paleur`).
- **Conflit accumulé (`CONFLIT 50`).** Avant `t = 150`, seuls les segments 3 (`ACCELERE`, `15` s) et 4 (`ROTATION`, `35` s) présentent un risque `FORT` ou `TRES_FORT`, soit `15 + 35 = 50` secondes de surcharge sensorielle.
- **Temps de trop (`DE_TROP 150`).** La poursuite de la séance de `150` à `300` secondes inflige `300 - 150 = 150` secondes d'exposition inutile, dont `60` secondes supplémentaires de `ROTATION` (`TRES_FORT`).

## **Bilan**

- Le programme découpe exactement les `7` segments avec leur niveau de risque (`NUL`, `FAIBLE`, `FORT`, `TRES_FORT`).
- Il fixe l'arrêt au premier signe (`ARRET 150`), calcule le conflit réel subi avant cet instant (`CONFLIT 50`) et mesure la durée superflue (`DE_TROP 150`).
- Dans `reponse.txt`, l'analyse relie le signe différé observé à `150` s (pendant un segment `FAIBLE`) aux `50` secondes consécutives de conflit élevé subies entre `60` s et `110` s, et identifie la question sur le moment précis d'apparition de la gêne comme la plus exploitable.

## **Cas limite testé**
Ce cas limite regroupe plusieurs pièges de l'énoncé sur six événements et `T = 120` secondes. Il permet de vérifier quatre points précis :

- **La coupure d'un segment à risque en cours au moment du premier signe.** Le segment `SUBI` (`TRES_FORT`) s'étend de `20` à `80` secondes, mais le premier signe (`45 sueur`) survient au milieu : seules `45 - 20 = 25` secondes sont comptées dans `CONFLIT`.
- **L'ignorance des signes suivants.** Le second signe (`70 gestes`) est ignoré une fois `45 sueur` détecté.
- **L'exclusion des segments risqués postérieurs à l'arrêt.** Le segment `VERTICAL` (`FORT`, de `80` à `100` secondes) se situe après `ARRET = 45` et n'ajoute rien à `CONFLIT`.
- **La prise en compte des genres `MARCHE` (`NUL`), `SUBI` (`TRES_FORT`) et `VERTICAL` (`FORT`).**

Les entrées effectuées sont les suivantes :

```cmd
120 6
0 MOUVEMENT MARCHE
20 MOUVEMENT SUBI
45 SIGNE sueur
70 SIGNE gestes
80 MOUVEMENT VERTICAL
100 MOUVEMENT TETE
```

Le résultat obtenu est le suivant :

```cmd
SEGMENT 0 20 MARCHE NUL
SEGMENT 20 80 SUBI TRES_FORT
SEGMENT 80 100 VERTICAL FORT
SEGMENT 100 120 TETE NUL
PREMIER_SIGNE 45 sueur
ARRET 45
CONFLIT 25
DE_TROP 75
```

| Segment | Intervalle (s) | Genre | Risque | Temps utile avant `ARRET = 45` | Contribution à `CONFLIT` |
|---|---|---|---|---|---|
| 1 | `0` à `20` | `MARCHE` | `NUL` | 20 s | 0 s |
| 2 | `20` à `80` | `SUBI` | `TRES_FORT` | 25 s (`20` à `45`) | 25 s |
| 3 | `80` à `100` | `VERTICAL` | `FORT` | 0 s | 0 s |
| 4 | `100` à `120` | `TETE` | `NUL` | 0 s | 0 s |

Le conflit cumulé s'élève bien à `25` secondes et le temps de trop à `120 - 45 = 75` secondes.
