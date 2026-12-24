# **Sprint 15 - Exercice 10 : l'objet partagé**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
8
0 1 PRENDRE 5
0 2 PRENDRE 30
100 1 LACHER 5
100 2 PRENDRE 30
200 2 LACHER 30
200 1 PRENDRE 5
240 1 PRENDRE 5
300 2 LACHER 30
```

## **Sortie obtenue**

```cmd
5 1 PRENDRE ACCORDE
30 2 PRENDRE REFUSE
105 1 LACHER RENDU
130 2 PRENDRE ACCORDE
205 1 PRENDRE REFUSE
230 2 LACHER RENDU
245 1 PRENDRE ACCORDE
330 2 LACHER IGNORE
ACCORDES 3 REFUSES 2 IGNORES 1
PROPRIETAIRE 1
```

## **Détail par arrivée**

| Arrivée | Émetteur | Action | Résultat | Propriétaire après |
|---|---|---|---|---|
| `5` | `1` | `PRENDRE` | `ACCORDE` | `1` |
| `30` | `2` | `PRENDRE` | `REFUSE` | `1` |
| `105` | `1` | `LACHER` | `RENDU` | `0` |
| `130` | `2` | `PRENDRE` | `ACCORDE` | `2` |
| `205` | `1` | `PRENDRE` | `REFUSE` | `2` |
| `230` | `2` | `LACHER` | `RENDU` | `0` |
| `245` | `1` | `PRENDRE` | `ACCORDE` | `1` |
| `330` | `2` | `LACHER` | `IGNORE` | `1` |

- **Tri stable sur `t + lat`.** Les messages sont traités dans l'ordre d'arrivée chez l'hôte, non dans l'ordre d'envoi.
- **Lâcher tardif.** À `330 ms`, la personne `2` n'est plus propriétaire (`IGNORE`), laissant l'objet à `1`.

## **Bilan**

- Le programme `propriete.cpp` trie de façon stable les messages par `t + lat`, applique les règles d'arbitrage de l'hôte (`0` = libre) et produit la sortie exacte (`resultat.txt`).
- `reponse.txt` contient les trois paragraphes étiquetés `La course :`, `L'arbitre :` et `L'injustice :`.

## **Cas limite testé**
Ce cas limite regroupe plusieurs pièges de l'énoncé sur l'égalité stricte d'arrivée, le tri stable et le rejet des `LACHER` non autorisés. Il permet de vérifier quatre points précis :

- **Égalité à `20 ms`.** L'ordre d'entrée est strictement préservé (`IGNORE`, `ACCORDE`, `REFUSE`).
- **`LACHER` sur objet libre.** Ne modifie pas le propriétaire et incrémente `IGNORES`.
- **`LACHER` d'un non-propriétaire.** Ignoré à `30 ms`.
- **Bilan final.** `ACCORDES 1 REFUSES 1 IGNORES 2`, `PROPRIETAIRE 0`.

Les entrées effectuées sont les suivantes :

```cmd
5
10 2 LACHER 10
15 1 PRENDRE 5
15 2 PRENDRE 5
25 2 LACHER 5
25 1 LACHER 5
```

Le résultat obtenu est le suivant :

```cmd
20 2 LACHER IGNORE
20 1 PRENDRE ACCORDE
20 2 PRENDRE REFUSE
30 2 LACHER IGNORE
30 1 LACHER RENDU
ACCORDES 1 REFUSES 1 IGNORES 2
PROPRIETAIRE 0
```

| Arrivée | Émetteur | Action | Résultat | Propriétaire après |
|---|---|---|---|---|
| `20` | `2` | `LACHER` | `IGNORE` | `0` |
| `20` | `1` | `PRENDRE` | `ACCORDE` | `1` |
| `20` | `2` | `PRENDRE` | `REFUSE` | `1` |
| `30` | `2` | `LACHER` | `IGNORE` | `1` |
| `30` | `1` | `LACHER` | `RENDU` | `0` |

La sortie confirme la stabilité du tri à arrivée égale et la restitution finale à `0`.
