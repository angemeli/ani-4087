# **Sprint 15 - Exercice 4 : la découverte**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
3000
13
0 BALISE 10.0.0.5 A17
400 BALISE 10.0.0.9 B02
1000 BALISE 10.0.0.5 A17
1400 BALISE 10.0.0.9 B02
1500 LISTE
2000 BALISE 10.0.0.5 A17
2400 BALISE 10.0.0.5 C33
3000 BALISE 10.0.0.5 A17
4000 BALISE 10.0.0.5 A17
4400 LISTE
4500 BALISE 10.0.0.5 A17
5000 LISTE
6000 LISTE
```

## **Sortie obtenue**

```cmd
1500 HOTE 10.0.0.5 A17 500
1500 HOTE 10.0.0.9 B02 100
4400 HOTE 10.0.0.5 A17 400
4400 HOTE 10.0.0.9 B02 3000
4400 HOTE 10.0.0.5 C33 2000
4500 PARTI 10.0.0.9 B02
5000 HOTE 10.0.0.5 A17 500
5000 HOTE 10.0.0.5 C33 2600
6000 PARTI 10.0.0.5 C33
6000 HOTE 10.0.0.5 A17 1500
ARRIVEES 3 PARTIS 2
```

## **Détail par événement notable**

Avec `T = 3000` ms, chaque hôte est identifié par le couple `(ip, code)` et purgé avant traitement si `t - derniere > 3000` :

| Instant `t` | Action / État observé | Détail |
|---|---|---|
| `1500` | `LISTE` | `A17` (âge `500`), `B02` (âge `100`) |
| `4400` | `LISTE` | `A17` (âge `400`), `B02` (âge `3000` $\rightarrow$ encore présent), `C33` (âge `2000`) |
| `4500` | `BALISE` `A17` | Purge préalable de `B02` (`4500 - 1400 = 3100 > 3000` $\rightarrow$ `PARTI`) |
| `5000` | `LISTE` | `A17` (âge `500`), `C33` (âge `2600`) |
| `6000` | `LISTE` | Purge préalable de `C33` (`6000 - 2400 = 3600 > 3000` $\rightarrow$ `PARTI`), `A17` (âge `1500`) |

- **Clé `(ip, code)`.** `10.0.0.5 A17` et `10.0.0.5 C33` partagent la même IP mais forment deux hôtes distincts (`ARRIVEES 3`).
- **Purge différée.** `B02` n'est retiré qu'à `4500` ms, soit `3100` ms après sa dernière balise (`1400` ms), car à `4400` ms son âge atteignait exactement `T = 3000`.

## **Bilan**

- Le programme `decouverte.cpp` applique les expirations strictes (`t - derniere > T`) dans l'ordre de la liste avant chaque événement, met à jour ou ajoute les hôtes par `(ip, code)` et produit la sortie exacte (`resultat.txt`).
- `reponse.txt` répond aux trois rubriques attendues (`Le silence :`, `Le délai :` et `Le diagnostic :`).

## **Cas limite testé**
Ce cas limite regroupe plusieurs pièges de l'énoncé sur la gestion des listes vides, des bornes exactes de délai et des retours d'hôtes. Il permet de vérifier quatre points précis :

- **Liste vide (`VIDE`).** À `t = 100`, aucune balise n'a encore été reçue.
- **Borne exacte `age == T`.** À `t = 3000`, `192.168.1.1 X01` (`derniere = 1000`, `age = 2000 == T`) reste actif.
- **Retrait sur passage suivant (`age == T + 1`).** À `t = 3001`, il est marqué `PARTI` avant l'affichage `VIDE`.
- **Nouvelle arrivée après retrait.** La balise à `t = 4000` incrémente `ARRIVEES` à `2` (`ARRIVEES 2 PARTIS 1`).

Les entrées effectuées sont les suivantes :

```cmd
2000
6
100 LISTE
1000 BALISE 192.168.1.1 X01
3000 LISTE
3001 LISTE
4000 BALISE 192.168.1.1 X01
4000 LISTE
```

Le résultat obtenu est le suivant :

```cmd
100 VIDE
3000 HOTE 192.168.1.1 X01 2000
3001 PARTI 192.168.1.1 X01
3001 VIDE
4000 HOTE 192.168.1.1 X01 0
ARRIVEES 2 PARTIS 1
```

| Instant `t` | Résultat | Compteur cumulé (`ARRIVEES` / `PARTIS`) |
|---|---|---|
| `100` | `VIDE` | `0 / 0` |
| `3000` | `HOTE 192.168.1.1 X01 2000` | `1 / 0` |
| `3001` | `PARTI`, puis `VIDE` | `1 / 1` |
| `4000` | `HOTE 192.168.1.1 X01 0` | `2 / 1` |

La sortie confirme le maintien à `age == T`, l'expiration à `age > T` et le recomptage des arrivées.
