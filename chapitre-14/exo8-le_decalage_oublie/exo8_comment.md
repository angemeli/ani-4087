# **Sprint 14 - Exercice 8 : le décalage oublié**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
0 -3000
6
0 0 0 0 0
0 0 0 0 -1000
0 0 0 0 -1000
0 0 0 0 -2000
100 0 1 0 0
0 0 3 1000 0
```

## **Sortie obtenue**

```cmd
1 AVEC 3000 AXE SANS 3000 AXE
2 AVEC 2000 AXE SANS 3000 AXE
3 AVEC 1000 AXE SANS 3000 AXE
4 AVEC 1000 AXE SANS 3000 AXE
5 AVEC 1004 GAUCHE SANS 3001 DROITE
6 AVEC 1414 DROITE SANS 3000 GAUCHE
ECART_MAX 2000
```

## **Détail par image**

La source est située en `(0, -3000)` et le décalage de monde `(decX, decZ)` démarre à `(0, 0)`, mis à jour à chaque image par addition de `(mx, mz)` avant le calcul des distances et des côtés.

| Image `t` | Entrée `hx hz k mx mz` | Décalage `(decX, decZ)` | `AVEC` (`pos`, `dist`, `côté`) | `SANS` (`pos`, `dist`, `côté`) | Écart `|distAVEC - distSANS|` |
|---|---|---|---|---|---|
| `1` | `0 0 0 0 0` | `(0, 0)` | `(0, 0)`, `3000`, `AXE` | `(0, 0)`, `3000`, `AXE` | `0` |
| `2` | `0 0 0 0 -1000` | `(0, -1000)` | `(0, -1000)`, `2000`, `AXE` | `(0, 0)`, `3000`, `AXE` | `1000` |
| `3` | `0 0 0 0 -1000` | `(0, -2000)` | `(0, -2000)`, `1000`, `AXE` | `(0, 0)`, `3000`, `AXE` | `2000` |
| `4` | `0 0 0 0 -2000` | `(0, -4000)` | `(0, -4000)`, `1000`, `AXE` | `(0, 0)`, `3000`, `AXE` | `2000` |
| `5` | `100 0 1 0 0` | `(0, -4000)` | `(100, -4000)`, `1004`, `GAUCHE` | `(100, 0)`, `3001`, `DROITE` | `1997` |
| `6` | `0 0 3 1000 0` | `(1000, -4000)` | `(1000, -4000)`, `1414`, `DROITE` | `(0, 0)`, `3000`, `GAUCHE` | `1586` |

- **Images 2 à 4 (`z` négatif).** L'avancée progressive (`-1000`, puis `-1000`, puis `-2000`) rapproche l'auditeur `AVEC` de `3000` mm à `2000` mm puis `1000` mm, tandis que `SANS` reste à `3000` mm, atteignant `ECART_MAX 2000`.
- **Images 5 et 6 (inversion des côtés).** À l'image 5 (`k = 1`, droite `(0, -1)`), le vecteur réel vers la source depuis `(100, -4000)` est `(-100, 1000)` (`R = -1000 < 0` $\rightarrow$ `GAUCHE`), alors que `SANS` calcule `(-100, -3000)` (`R = 3000 > 0` $\rightarrow$ `DROITE`). À l'image 6 (`k = 3`, droite `(0, 1)`), `AVEC` donne `DROITE` (`R = 1000 > 0`) et `SANS` donne `GAUCHE` (`R = -3000 < 0`).

## **Bilan**

- Le programme `decalage.cpp` intègre `(mx, mz)` au décalage de monde avant chaque évaluation, calcule la distance entière tronquée et le côté (`DROITE`, `GAUCHE`, `AXE`) pour `AVEC` et `SANS`, affiche les `6` lignes d'images puis `ECART_MAX 2000` (`resultat.txt`).
- Le fichier `reponse.txt` contient les trois paragraphes étiquetés `Ce qu'on entend :`, `La correction :` et `Pourquoi personne ne le signale :` en répondant précisément à chaque point demandé.

## **Cas limite testé**
Ce cas limite regroupe plusieurs pièges de l'énoncé sur `N = 3` images avec source en `(1500, 0)`, lacet négatif (`k = -1` $\rightarrow$ `3`), déplacements latéraux et longitudinaux, et égalité sur `AXE`. Il permet de vérifier quatre points précis :

- **Le lacet négatif (`k = -1`).** Ramené à `3` via le reste positif modulo `4`, donnant le vecteur droite `(0, 1)`.
- **Le produit scalaire nul (`AXE`).** À l'image 3 pour `SANS`, le vecteur `(1500, 0)` avec la droite `(0, 1)` donne `R = 0` $\rightarrow$ `AXE`.
- **La troncature vers le bas de la racine carrée entière.** À l'image 3 pour `AVEC`, `sqrt((-500)² + (-1000)²) = sqrt(1250000) ≈ 1118.0339`, tronqué à `1118`.
- **Le calcul de `ECART_MAX`.** Les écarts valent `1000`, `1000` et `382`, d'où `ECART_MAX 1000`.

Les entrées effectuées sont les suivantes :

```cmd
1500 0
3
0 0 0 1000 0
0 0 2 1000 0
0 0 -1 0 1000
```

Le résultat obtenu est le suivant :

```cmd
1 AVEC 500 DROITE SANS 1500 DROITE
2 AVEC 500 DROITE SANS 1500 GAUCHE
3 AVEC 1118 GAUCHE SANS 1500 AXE
ECART_MAX 1000
```

| Image `t` | Décalage `(decX, decZ)` | `AVEC` (`pos`, `dist`, `côté`) | `SANS` (`pos`, `dist`, `côté`) | Écart |
|---|---|---|---|---|
| `1` | `(1000, 0)` | `(1000, 0)`, `500`, `DROITE` | `(0, 0)`, `1500`, `DROITE` | `1000` |
| `2` | `(2000, 0)` | `(2000, 0)`, `500`, `DROITE` | `(0, 0)`, `1500`, `GAUCHE` | `1000` |
| `3` | `(2000, 1000)` | `(2000, 1000)`, `1118`, `GAUCHE` | `(0, 0)`, `1500`, `AXE` | `382` |

La sortie confirme `ECART_MAX 1000` et l'inversion du côté à l'image 2 (`DROITE` vs `GAUCHE`).
