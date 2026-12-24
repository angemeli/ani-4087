# **Sprint 15 - Exercice 1 : le premier paquet**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
7
4
8 00 00 00 2A 00 00 00 01
8 00 00 00 07 00 00 00 01
8 00 00 00 2A 00 00 01 00
6 00 00 00 2A 00 00
```

## **Sortie obtenue**

```cmd
1 42 1
2 SOI
3 42 256
4 INVALIDE
RECUS 2 SOI 1 INVALIDES 1
```

## **Détail par paquet**

Notre propre identifiant est M = 7. Un paquet valide fait exactement 8 octets : les 4 premiers forment l'identifiant de l'émetteur, les 4 suivants le compteur, avec l'octet de tête le plus significatif.

| Paquet | Octets | Identifiant | Compteur | Verdict |
|---|---|---|---|---|
| 1 | 00 00 00 2A 00 00 00 01 | 42 | 1 | 1 42 1 |
| 2 | 00 00 00 07 00 00 00 01 | 7 | 1 | SOI |
| 3 | 00 00 00 2A 00 00 01 00 | 42 | 256 | 3 42 256 |
| 4 | 00 00 00 2A 00 00 (6 octets) | Aucun | Aucun | INVALIDE |

- **Paquet 2.** L'identifiant vaut 7, c'est le nôtre, revenu par la diffusion : il est ignoré comme un autre émetteur.
- **Paquet 3.** L'octet 01 est en troisième place du compteur : il vaut 256, et non 1.
- **Paquet 4.** Il ne fait que 6 octets : il est invalide.

## **Bilan**

- `RECUS` affiche la valeur 2 : les paquets 1 et 3, affichés avec leur identifiant.
- `SOI` affiche la valeur 1 : le paquet 2.
- `INVALIDES` affiche la valeur 1 : le paquet 4.

## **Cas limite testé**
Ce cas limite utilise le plus grand identifiant possible, M = 4294967295, avec sept paquets. Il permet de voir et de comprendre cinq choses :

- **Les entiers de 32 bits sont gardés sans perte.** Le paquet 1 contient FF FF FF FF : il vaut 4294967295, il est reconnu comme le nôtre (SOI), et le paquet 2 garde ses deux valeurs maximales, 4294967294 et 4294967295. Avec un `int` signé, on aurait obtenu -1.
- **Un paquet vide ou trop long est invalide.** Le paquet 3 n'a aucun octet, et le paquet 4 en a 9. Les octets du paquet 4 sont tous lus quand même, sinon le paquet suivant serait décalé.
- **Un paquet à zéro n'est pas le nôtre.** Au paquet 5, l'identifiant 0 est affiché avec son compteur 0.
- **L'octet de tête est le plus significatif.** Au paquet 6, l'octet 01 en première place donne 16777216, et non 1.
- **Notre identifiant ailleurs qu'en tête ne compte pas.** Au paquet 7, le compteur vaut 4294967295, comme notre identifiant, mais l'identifiant de l'émetteur est 1 : ce n'est pas un SOI.

Les entrées effectuées sont les suivantes :

```cmd
4294967295
7
8 FF FF FF FF 00 00 00 05
8 FF FF FF FE FF FF FF FF
0
9 00 00 00 01 00 00 00 02 03
8 00 00 00 00 00 00 00 00
8 01 00 00 00 00 00 00 01
8 00 00 00 01 FF FF FF FF
```

Le résultat obtenu est le suivant :

```cmd
1 SOI
2 4294967294 4294967295
3 INVALIDE
4 INVALIDE
5 0 0
6 16777216 1
7 1 4294967295
RECUS 4 SOI 1 INVALIDES 2
```

| Paquet | Octets | Identifiant | Compteur | Verdict |
|---|---|---|---|---|
| 1 | FF FF FF FF 00 00 00 05 | 4294967295 | 5 | SOI |
| 2 | FF FF FF FE FF FF FF FF | 4294967294 | 4294967295 | 2 4294967294 4294967295 |
| 3 | Aucun octet | Aucun | Aucun | INVALIDE |
| 4 | 9 octets | Aucun | Aucun | INVALIDE |
| 5 | 00 00 00 00 00 00 00 00 | 0 | 0 | 5 0 0 |
| 6 | 01 00 00 00 00 00 00 01 | 16777216 | 1 | 6 16777216 1 |
| 7 | 00 00 00 01 FF FF FF FF | 1 | 4294967295 | 7 1 4294967295 |

Quatre paquets sont affichés avec leur identifiant (2, 5, 6 et 7), un est le nôtre (1) et deux sont invalides (3 et 4).
