# **Sprint 15 - Exercice 2 : le compte des pertes**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
50 100
10
0 1 2 4 3 3 7 8 9 12
```

## **Sortie obtenue**

```cmd
RECUS 9
DOUBLONS 1
ATTENDUS 13
PERDUS 4
TAUX 30.77
RAFALE 2
SILENCE 150
VERDICT FIGE
```

## **Détail du calcul**

Un envoi part toutes les 50 ms, et la borne d'extrapolation est de 100 ms.

| Valeur | Résultat | Explication |
|---|---|---|
| RECUS | 9 | Les numéros différents sont 0, 1, 2, 3, 4, 7, 8, 9 et 12 |
| DOUBLONS | 1 | 10 numéros lus moins 9 différents : le 3 arrive deux fois |
| ATTENDUS | 13 | De 0 à 12, on attendait 13 numéros |
| PERDUS | 4 | Les numéros absents sont 5, 6, 10 et 11 |
| TAUX | 30.77 | 4 × 100 / 13 = 30,769 %, arrondi au centième le plus proche |
| RAFALE | 2 | 5 et 6 manquent d'affilée, comme 10 et 11 : la plus longue suite d'absents fait 2 |
| SILENCE | 150 | Entre le paquet 4 et le paquet 7, 3 intervalles passent : (2 + 1) × 50 = 150 ms |
| VERDICT | FIGE | 150 est strictement plus grand que la borne de 100 |

Le paquet 3 arrive après le paquet 4 : il est en retard, mais pas perdu, car on ignore l'ordre d'arrivée pour compter les pertes.

## **Bilan**

- Le taux moyen de 30,77 % cache l'essentiel : ce sont deux rafales de deux pertes qui créent un silence de 150 ms.
- Ce silence dépasse la borne d'extrapolation de 100 ms : la tête du partenaire se figerait.

## **Cas limite testé**
Ce cas limite utilise un envoi toutes les 50 ms, une borne de 150 ms, et 32 numéros lus, de 100 à 131. Il permet de voir et de comprendre quatre choses :

- **Une moitié de centième s'arrondit vers le haut.** Les 3 paquets perdus sur 32 attendus donnent un taux de 3 × 100 / 32 = 9,375 %, exactement à mi-chemin entre 9,37 et 9,38 : le résultat est 9.38.
- **L'ordre d'arrivée et les doublons n'influencent pas le compte des pertes.** Le numéro 131 arrive en premier, et les numéros 100 et 125 arrivent plusieurs fois (125 trois fois, 100 deux fois) : cela fait 3 doublons, et les numéros absents restent 110, 111 et 120.
- **La rafale n'est pas le nombre de trous.** Il y a 3 numéros perdus en 2 endroits : 110 et 111 d'affilée, puis 120 seul. La plus longue suite est donc de 2, et non de 3.
- **Un silence égal à la borne ne fige pas.** Le silence vaut (2 + 1) × 50 = 150, exactement la borne : le verdict est FLUIDE.

Les entrées effectuées sont les suivantes :

```cmd
50 150
32
131 100 101 102 103 104 105 106 107 108 109 112 113 114 115 116 117 118 119 125 121 122 123 124 125 126 127 128 129 130 100 125
```

Le résultat obtenu est le suivant :

```cmd
RECUS 29
DOUBLONS 3
ATTENDUS 32
PERDUS 3
TAUX 9.38
RAFALE 2
SILENCE 150
VERDICT FLUIDE
```

| Valeur | Résultat | Explication |
|---|---|---|
| RECUS | 29 | De 100 à 131, 32 numéros attendus moins les 3 absents |
| DOUBLONS | 3 | 32 numéros lus moins 29 différents |
| ATTENDUS | 32 | De 100 à 131 |
| PERDUS | 3 | Les numéros absents sont 110, 111 et 120 |
| TAUX | 9.38 | 3 × 100 / 32 = 9,375 %, moitié de centième arrondie vers le haut |
| RAFALE | 2 | 110 et 111 se suivent, 120 est seul |
| SILENCE | 150 | (2 + 1) × 50 |
| VERDICT | FLUIDE | 150 n'est pas strictement plus grand que la borne de 150 |
