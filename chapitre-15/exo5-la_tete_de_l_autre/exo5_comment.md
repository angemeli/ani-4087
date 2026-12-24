# **Sprint 15 - Exercice 5 : la tête de l'autre**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
WXYZ
3
0 0
90 0
30 20
```

## **Sortie obtenue**

```cmd
1 ENVOYE 0 0 -1000 0 1000 0
1 RECU 0 0 -1000 0 -1000 0 RENVERSE
2 ENVOYE -1000 0 0 0 1000 0
2 RECU -1000 0 0 0 -1000 0 RENVERSE
3 ENVOYE -470 342 -814 171 940 296
3 RECU -470 171 -866 -342 -940 0 FAUX
ERREURS 3 SUR 3
```

## **Détail par pose**

Avec le mode `WXYZ`, le quaternion envoyé `(x, y, z, w)` est relu comme `(w, x, y, z)` :

| Pose `i` | Angles `(a, b)` | `ENVOYE` (avant / haut) | `RECU` (avant / haut) | Verdict |
|---|---|---|---|---|
| `1` | `(0, 0)` | `0 0 -1000` / `0 1000 0` | `0 0 -1000` / `0 -1000 0` | `RENVERSE` |
| `2` | `(90, 0)` | `-1000 0 0` / `0 1000 0` | `-1000 0 0` / `0 -1000 0` | `RENVERSE` |
| `3` | `(30, 20)` | `-470 342 -814` / `171 940 296` | `-470 171 -866` / `-342 -940 0` | `FAUX` |

- **Poses 1 et 2.** L'avant reste identique au repos ou en lacet pur de `90°`, mais l'axe haut est inversé (`RENVERSE`).
- **Pose 3.** Avec du tangage (`b = 20°`), l'avant et le haut divergent tous deux (`FAUX`), portant le bilan à `ERREURS 3 SUR 3`.

## **Bilan**

- Le programme construit le quaternion à partir des demi-angles en radians, applique la permutation `WXYZ` si demandée, tourne l'avant `(0, 0, -1)` et le haut `(0, 1, 0)` par formule de Rodrigues/quaternion et classe chaque pose en `JUSTE`, `RENVERSE` ou `FAUX`.

## **Cas limite testé**
Ce cas limite vérifie le mode `XYZW` (cohérence d'ordre) sur une pose au repos, un lacet intermédiaire et un couple d'angles négatifs. Il permet de vérifier quatre points précis :

- **Concordance `XYZW`.** Aucune inversion de composante entre l'émission et la réception.
- **Angles négatifs (`-30 -15`).** Arrondi signé correct en millièmes.
- **Comparaison conjointe avant et haut.** Verdict `JUSTE` uniquement quand les six entiers concordent.
- **Compteur d'erreurs.** `ERREURS 0 SUR 3`.

Les entrées effectuées sont les suivantes :

```cmd
XYZW
3
0 0
45 0
-30 -15
```

Le résultat obtenu est le suivant :

```cmd
1 ENVOYE 0 0 -1000 0 1000 0
1 RECU 0 0 -1000 0 1000 0 JUSTE
2 ENVOYE -707 0 -707 0 1000 0
2 RECU -707 0 -707 0 1000 0 JUSTE
3 ENVOYE 483 -259 -837 129 966 -224
3 RECU 483 -259 -837 129 966 -224 JUSTE
ERREURS 0 SUR 3
```

| Pose `i` | Angles `(a, b)` | `ENVOYE` | `RECU` | Verdict |
|---|---|---|---|---|
| `1` | `(0, 0)` | `0 0 -1000 0 1000 0` | `0 0 -1000 0 1000 0` | `JUSTE` |
| `2` | `(45, 0)` | `-707 0 -707 0 1000 0` | `-707 0 -707 0 1000 0` | `JUSTE` |
| `3` | `(-30, -15)` | `483 -259 -837 129 966 -224` | `483 -259 -837 129 966 -224` | `JUSTE` |

La sortie confirme `ERREURS 0 SUR 3` en mode `XYZW`.
