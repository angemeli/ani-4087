# **Chapitre 13 - Exercice 4 : le pas de temps non borné**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
2500 250 28
0 6
14 1
28 1
42 1
3042 1
3056 1
3070 0
```

## **Sortie obtenue**

```cmd
SANS_BORNE DISTANCE 7640000 SAUT 7500000 IMAGE 4
AVEC_BORNE DISTANCE 210000 SAUT 70000 IMAGE 4
REMPLACES 1
```

## **Détail par image**

Avec une vitesse de 2500 mm/s, une borne maximale de 250 ms et un pas de remplacement de 28 ms, on calcule le pas écoulé depuis l'instant précédent (`t0 = 0`) et le déplacement associé en micromètres (`v × pas × p`).

| Image | Instant `t` | Manche `p` | Pas réel (ms) | Pas borné (ms) | Déplacement sans borne (µm) | Déplacement avec borne (µm) | Remplacé |
|---|---|---|---|---|---|---|---|
| 1 | 14 | 1 | 14 | 14 | 35000 | 35000 | Non |
| 2 | 28 | 1 | 14 | 14 | 35000 | 35000 | Non |
| 3 | 42 | 1 | 14 | 14 | 35000 | 35000 | Non |
| 4 | 3042 | 1 | 3000 | 28 | 7500000 | 70000 | Oui |
| 5 | 3056 | 1 | 14 | 14 | 35000 | 35000 | Non |
| 6 | 3070 | 0 | 14 | 14 | 0 | 0 | Non |

- **Images 1, 2 et 3.** Chaque image dure 14 ms avec le manche poussé : dans les deux versions, l'utilisateur avance de `2500 × 14 = 35000` micromètres par image.
- **Image 4.** Un arrêt de trois secondes porte le pas réel à 3000 ms. Sans borne, l'utilisateur fait un bond de 7500000 micromètres (7,5 mètres d'un coup). Avec la borne (`3000 > 250`), le pas est ramené à 28 ms, soit 70000 micromètres (7 cm).
- **Images 5 et 6.** L'image 5 avance normalement de 35000 micromètres, et l'image 6 a le manche lâché (`p = 0`), donc aucun déplacement n'est ajouté.

## **Bilan**

- `SANS_BORNE` cumule `7640000` micromètres avec un saut maximal de `7500000` micromètres atteint à l'image `4`.
- `AVEC_BORNE` limite la distance totale à `210000` micromètres et le plus grand saut à `70000` micromètres à l'image `4`.
- `REMPLACES` vaut `1` : seul le pas de l'image 4 a dépassé la borne de 250 ms.

## **Cas limite testé**
Ce cas limite regroupe plusieurs pièges de l'énoncé avec cinq images. Il permet de vérifier quatre points précis :

- **Un pas exactement égal à la borne `B`.** À l'image 1, le pas vaut 100 ms (`B = 100`) : il est conservé tel quel sans déclencher de remplacement.
- **Une horloge qui recule.** À l'image 2, l'instant passe de 1100 à 1050 (`pas = -50` ms) : sans borne, l'utilisateur recule de `100000` micromètres, tandis qu'avec la borne le pas négatif est remplacé par 20 ms (`REMPLACES = 1`), produisant `+40000` micromètres.
- **Un pas hors borne avec le manche lâché (`p = 0`).** À l'image 3 (`pas = 450` ms > `100`), le remplacement est bien comptabilisé (`REMPLACES = 2`) même si le déplacement reste nul.
- **La conservation de la première image en cas d'ex æquo.** L'image 1 atteint déjà le saut maximal (`200000` micromètres dans les deux versions), ce qui fixe `IMAGE 1` malgré les pas suivants.

Les entrées effectuées sont les suivantes :

```cmd
2000 100 20
1000 5
1100 1
1050 1
1500 0
1520 1
1540 1
```

Le résultat obtenu est le suivant :

```cmd
SANS_BORNE DISTANCE 180000 SAUT 200000 IMAGE 1
AVEC_BORNE DISTANCE 320000 SAUT 200000 IMAGE 1
REMPLACES 2
```

Avec une vitesse de 2000 mm/s, une borne de 100 ms, un remplacement à 20 ms et `t0 = 1000` :

| Image | Instant `t` | Manche `p` | Pas réel (ms) | Pas borné (ms) | Déplacement sans borne (µm) | Déplacement avec borne (µm) | Remplacé |
|---|---|---|---|---|---|---|---|
| 1 | 1100 | 1 | 100 | 100 | 200000 | 200000 | Non |
| 2 | 1050 | 1 | -50 | 20 | -100000 | 40000 | Oui |
| 3 | 1500 | 0 | 450 | 20 | 0 | 0 | Oui |
| 4 | 1520 | 1 | 20 | 20 | 40000 | 40000 | Non |
| 5 | 1540 | 1 | 20 | 20 | 40000 | 40000 | Non |

Les deux versions atteignent un saut maximal de `200000` micromètres dès la première image, mais le bornage évite le recul brutal à l'image 2 et comptabilise deux remplacements au total.
