# **Chapitre 13 - Exercice 10 : trois configurations, trois personnes**

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
3 3
continu sauts melange
awa continu 8 melange 6 sauts 5
bello sauts 9 continu 3 melange 6
chen melange 7 sauts 8 continu 4
```

## **Sortie obtenue**

```cmd
awa continu melange sauts
bello sauts melange continu
chen sauts melange continu
IDENTIQUES NON
MOYENNE continu 50
MOYENNE sauts 73
MOYENNE melange 63
PASSAGE 1 80
PASSAGE 2 56
PASSAGE 3 50
PREMIER_PARTOUT AUCUNE
SECOND_PARTOUT melange
```

## **Détail par personne, configuration et rang de passage**

On évalue `C = 3` configurations (`continu`, `sauts`, `melange`) auprès de `P = 3` personnes (`awa`, `bello`, `chen`), avec des notes sur `10`.

| Personne | 1er essai | 2e essai | 3e essai | Classement personnel (du mieux noté au moins bien noté) |
|---|---|---|---|---|
| `awa` | `continu` (`8`) | `melange` (`6`) | `sauts` (`5`) | `continu melange sauts` |
| `bello` | `sauts` (`9`) | `continu` (`3`) | `melange` (`6`) | `sauts melange continu` |
| `chen` | `melange` (`7`) | `sauts` (`8`) | `continu` (`4`) | `sauts melange continu` |

- **Comparaison des classements (`IDENTIQUES NON`).** Awa préfère `continu` (`8`), alors que Bello (`9`) et Chen (`8`) préfèrent `sauts` : aucune configuration n'est première chez tout le monde (`PREMIER_PARTOUT AUCUNE`). En revanche, `melange` arrive deuxième chez chacune des trois personnes (`SECOND_PARTOUT melange`).
- **Moyennes par configuration (en dixièmes, tronquées).**
  - `continu` : `(8 + 3 + 4) × 10 / 3 = 150 / 3 = 50` (soit `5,0 / 10`).
  - `sauts` : `(5 + 9 + 8) × 10 / 3 = 220 / 3 = 73` (soit `7,3 / 10`).
  - `melange` : `(6 + 6 + 7) × 10 / 3 = 190 / 3 = 63` (soit `6,3 / 10`).
- **Effet de l'ordre de passage (`PASSAGE`).**
  - Rang 1 : `(8 + 9 + 7) × 10 / 3 = 240 / 3 = 80`.
  - Rang 2 : `(6 + 3 + 8) × 10 / 3 = 170 / 3 = 56`.
  - Rang 3 : `(5 + 6 + 4) × 10 / 3 = 150 / 3 = 50`.

## **Bilan**

- Le programme trie les configurations de chaque testeur, vérifie l'identité globale des classements (`IDENTIQUES NON`), calcule les moyennes en dixièmes par configuration et par ordre de passage, et détecte `PREMIER_PARTOUT AUCUNE` et `SECOND_PARTOUT melange`.
- Dans `reponse.txt`, l'analyse montre que l'absence de gagnant unanime impose de laisser le choix à l'utilisateur, qu'une configuration seconde partout ne satisfait pleinement personne, et que la chute des moyennes selon l'ordre de passage (`80` $\rightarrow$ `56` $\rightarrow$ `50`) traduit l'accumulation de la fatigue, qu'il faut neutraliser en équilibrant l'ordre des essais.

## **Cas limite testé**
Ce cas limite regroupe plusieurs pièges de l'énoncé sur `P = 2` personnes et `C = 3` configurations. Il permet de vérifier quatre points précis :

- **Le départage à note égale selon l'ordre de la ligne des noms.** Pour Lina (`alpha = 8`, `beta = 8`) et Omar (`alpha = 7`, `beta = 7`), `alpha` est placé devant `beta` car il apparaît avant lui sur la ligne `alpha beta gamma`.
- **Des classements tous identiques (`IDENTIQUES OUI`).** Lina et Omar aboutissent au même ordre `alpha beta gamma`.
- **La détection simultanée d'un premier et d'un second partout.** `PREMIER_PARTOUT alpha` et `SECOND_PARTOUT beta` sont tous deux trouvés.
- **La troncature des moyennes en dixièmes.** Toutes les sommes multipliées par `10` et divisées par `2` donnent des résultats exacts (`75`, `75`, `55` et `65`, `65`, `75`).

Les entrées effectuées sont les suivantes :

```cmd
2 3
alpha beta gamma
lina gamma 6 alpha 8 beta 8
omar beta 7 gamma 5 alpha 7
```

Le résultat obtenu est le suivant :

```cmd
lina alpha beta gamma
omar alpha beta gamma
IDENTIQUES OUI
MOYENNE alpha 75
MOYENNE beta 75
MOYENNE gamma 55
PASSAGE 1 65
PASSAGE 2 65
PASSAGE 3 75
PREMIER_PARTOUT alpha
SECOND_PARTOUT beta
```

| Personne | 1er essai | 2e essai | 3e essai | Classement retenu |
|---|---|---|---|---|
| `lina` | `gamma` (`6`) | `alpha` (`8`) | `beta` (`8`) | `alpha beta gamma` |
| `omar` | `beta` (`7`) | `gamma` (`5`) | `alpha` (`7`) | `alpha beta gamma` |

Les deux classements sont identiques (`IDENTIQUES OUI`) avec `alpha` en tête partout et `beta` en deuxième position partout.
