# Chapitre 11 - Exercice 1 : la première passe

## Compilation et exécution
La commande suivante nous a permis de compiler notre programme, sans aucun avertissement

```cmd
clang++ -std=c++17 -Wall main.cpp -o programme
```

## Entrée
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
9
//
// MonBackend.h
// Le backend du casque. Etape 1 livree ici : la decouverte.
// Etape 2 viendra ensuite.
// Crochets d'environnement :
//   NK_XR_LOADER=<chemin>   loader a charger en priorite
#pragma once
// NK_XR_TRACE=1 active la trace
class MonBackend;
```

## Sortie obtenue

```cmd
ENTETE 6
IGNOREES 3
VARIABLE NK_XR_LOADER
PART 66
```

## Détail par ligne

| Ligne | Contenu | Rôle |
|---|---|---|
| 1 | `//` | En-tête : un commentaire seul en fait partie |
| 2 à 5 | `// MonBackend.h`, `// Le backend du casque...`, `// Etape 2...`, `// Crochets d'environnement :` | En-tête |
| 6 | `//   NK_XR_LOADER=<chemin> ...` | En-tête, annonce la variable `NK_XR_LOADER` |
| 7 | `#pragma once` | Arrête l'en-tête : première ligne qui n'est pas un commentaire `//` |
| 8 | `// NK_XR_TRACE=1 ...` | Ignorée : elle vient après le code, donc `NK_XR_TRACE` n'est pas retenue |
| 9 | `class MonBackend;` | Ignorée |

## Bilan

- `ENTETE` affiche la valeur 6, car les lignes 1 à 6 commencent par `//`.
- `IGNOREES` affiche la valeur 3, soit les 9 lignes du fichier moins les 6 de l'en-tête.
- `VARIABLE` affiche `NK_XR_LOADER`, la seule variable annoncée dans l'en-tête.
- `PART` affiche la valeur 66, car 100 × 6 / 9 = 66,6, arrondi à l'entier inférieur.

## Cas limite testé
Ce cas limite regroupe plusieurs pièges de l'énoncé dans un seul fichier. Il permet de voir et de comprendre six choses :

- **Les espaces du début sont ôtés.** Un commentaire indenté fait bien partie de l'en-tête.
- **Une variable n'est affichée qu'une fois.** `NK_A` est écrite deux fois, mais n'apparaît qu'une seule fois, à sa première apparition.
- **Un nom sans `=` n'est qu'un nom cité.** `NK_HZ` est écrite dans l'en-tête, mais n'est pas une variable annoncée.
- **Le signe avant `NK_` compte.** `XNK_C=` est collé à une lettre, donc rejeté, alors que `(NK_E=1)` entre parenthèses est accepté.
- **Le nom doit avoir au moins un signe valide.** `NK_d=` (minuscule) et `NK_=` (aucun signe) ne sont pas des variables.
- **Une ligne vide arrête l'en-tête.** Tout ce qui suit est ignoré, même un autre commentaire avec une variable valide (`NK_Z`, `NK_Y`).

Les entrées effectuées sont les suivantes (la ligne 7 est vide) :

```cmd
10
   // indente par des espaces
// NK_A=1 puis NK_B=2 puis NK_A=3
// NK_HZ sans egal n'est pas une variable
// XNK_C=1 est colle a une lettre
// NK_d=1 et NK_=2 minuscule ou vide
// (NK_E=1) entre parentheses

// NK_Z=9 apres la ligne vide
#pragma once
// NK_Y=1
```

Le résultat obtenu est le suivant :

```cmd
ENTETE 6
IGNOREES 4
VARIABLE NK_A
VARIABLE NK_B
VARIABLE NK_E
PART 60
```

| Ligne | Ce qui est testé | Résultat |
|---|---|---|
| 1 | Commentaire indenté par des espaces | Dans l'en-tête |
| 2 | `NK_A=1`, `NK_B=2`, `NK_A=3` : une variable répétée | `NK_A` et `NK_B` retenues, `NK_A` une seule fois |
| 3 | `NK_HZ` sans `=` | Nom cité, pas une variable |
| 4 | `XNK_C=1` collé à une lettre | Rejeté |
| 5 | `NK_d=1` (minuscule) et `NK_=2` (aucun signe) | Rejetés |
| 6 | `(NK_E=1)` entre parenthèses | `NK_E` retenue |
| 7 | Ligne vide | Arrête l'en-tête |
| 8 à 10 | `NK_Z=9`, `#pragma once`, `NK_Y=1` | Ignorées |

L'en-tête compte donc 6 lignes sur 10, ce qui donne 100 × 6 / 10 = 60.
