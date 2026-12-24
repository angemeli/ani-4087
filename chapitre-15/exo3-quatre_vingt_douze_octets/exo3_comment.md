# **Sprint 15 - Exercice 3 : quatre-vingt-douze octets**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
5
U32 POSE POSE POSE BOOL
3
2 20
8 20
16 72
```

## **Sortie obtenue**

```cmd
1 U32 0
2 POSE 4
3 POSE 32
4 POSE 60
5 BOOL 88
BRUT 89
STRUCTURE 92
DATAGRAMME 120
2 20 3680 3.6
8 20 14720 14.4
16 72 105984 103.5
```

## **Détail par champ**

Chaque champ commence au premier multiple de son alignement qui suit la fin du précédent. Ici, le plus grand alignement vaut 4.

| Champ | Taille | Alignement | Début | Fin |
|---|---|---|---|---|
| U32 | 4 | 4 | 0 | 4 |
| POSE | 28 | 4 | 4 | 32 |
| POSE | 28 | 4 | 32 | 60 |
| POSE | 28 | 4 | 60 | 88 |
| BOOL | 1 | 1 | 88 | 89 |

- **BRUT.** La somme des tailles vaut 4 + 3 × 28 + 1 = 89 octets, sans aucun octet de remplissage.
- **STRUCTURE.** La fin du dernier champ (89) est arrondie au multiple suivant du plus grand alignement (4) : 92. Un `BOOL` après trois poses coûte donc quatre octets, pas un.
- **DATAGRAMME.** 92 + 28 octets d'en-têtes (8 pour UDP et 20 pour IP) donnent 120 octets.

## **Détail du débit**

| Personnes | Cadence | Octets par seconde | Kilo-octets par seconde |
|---|---|---|---|
| 2 | 20 | 92 × 2 × 20 = 3680 | 3.6 |
| 8 | 20 | 92 × 8 × 20 = 14720 | 14.4 |
| 16 | 72 | 92 × 16 × 72 = 105984 | 103.5 |

Huit personnes à 20 Hz tiennent dans 14,4 Ko par seconde : on envoie des poses, pas des images.

## **Bilan**

- La structure fait 92 octets, soit 3 de plus que la somme des champs.
- Le débit total reste très faible, même à 16 personnes et 72 envois par seconde.

## **Cas limite testé**
Ce cas limite utilise six champs de tailles et d'alignements variés, avec un `F64` qui impose un alignement de 8. Il permet de voir et de comprendre cinq choses :

- **Le remplissage avant un champ.** Le `F64` suit un `BOOL` qui finit à 1 : il saute à 8 (7 octets de remplissage). Le `VEC3` suit un `U16` qui finit à 18 : il commence à 20. Le `QUAT` suit un `U8` qui finit à 33 : il commence à 36.
- **Un champ déjà aligné ne coûte rien.** Le `U16` commence à 16, juste après le `F64`, et le `U8` commence à 32, juste après le `VEC3`.
- **La structure s'arrondit sur le plus grand alignement.** Le dernier champ finit à 52, et le plus grand alignement vaut 8 (celui du `F64`), donc la structure fait 56 octets. Avec un alignement de 4, elle en aurait fait 52.
- **L'ordre des champs compte.** Cette structure compte 16 octets de remplissage (56 moins 40). En rangeant les mêmes champs du plus gros au plus petit (`F64 QUAT VEC3 U16 BOOL U8`), la structure tombe à 40 octets, sans aucun remplissage.
- **Le débit en entiers.** 1792 octets par seconde font exactement 1,75 Ko : une moitié de dixième, arrondie vers le haut en 1.8. Zéro personne ou zéro envoi donne 0 octet (0.0), et 64512 octets font exactement 63,0 Ko, avec le « .0 » affiché.

Les entrées effectuées sont les suivantes :

```cmd
6
BOOL F64 U16 VEC3 U8 QUAT
4
2 16
0 20
5 0
16 72
```

Le résultat obtenu est le suivant :

```cmd
1 BOOL 0
2 F64 8
3 U16 16
4 VEC3 20
5 U8 32
6 QUAT 36
BRUT 40
STRUCTURE 56
DATAGRAMME 84
2 16 1792 1.8
0 20 0 0.0
5 0 0 0.0
16 72 64512 63.0
```

| Champ | Taille | Alignement | Début | Fin | Remplissage avant |
|---|---|---|---|---|---|
| BOOL | 1 | 1 | 0 | 1 | 0 |
| F64 | 8 | 8 | 8 | 16 | 7 |
| U16 | 2 | 2 | 16 | 18 | 0 |
| VEC3 | 12 | 4 | 20 | 32 | 2 |
| U8 | 1 | 1 | 32 | 33 | 0 |
| QUAT | 16 | 4 | 36 | 52 | 3 |

La fin du dernier champ (52) est arrondie à 56 : 4 octets de remplissage final, ce qui fait 7 + 2 + 3 + 4 = 16 octets de remplissage en tout.

| Personnes | Cadence | Octets par seconde | Kilo-octets exacts | Affiché |
|---|---|---|---|---|
| 2 | 16 | 1792 | 1,75 | 1.8 |
| 0 | 20 | 0 | 0 | 0.0 |
| 5 | 0 | 0 | 0 | 0.0 |
| 16 | 72 | 64512 | 63 | 63.0 |
