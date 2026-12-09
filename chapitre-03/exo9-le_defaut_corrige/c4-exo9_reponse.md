# **Exercice 9 : le défaut corrigé**

## **L'accumulateur**

Nous avons écrit un petit accumulateur qui garde deux totaux, `x` et `y`. Un rappel enregistré sur `NkMouseRawEvent` y ajoute le delta de chaque événement brut reçu. Une fois par image, la boucle appelle la consommation : elle lit le total, puis le remet à zéro. Ainsi, une image où aucun événement n'est arrivé voit un total nul.

## **La mesure**

Nous avons repris le geste de l'exercice précédent : un mouvement de la souris vers la gauche, puis la main posée. À chaque image, le programme affiche deux colonnes côte à côte : `brut`, qui est la valeur lue avec `NkInput.MouseRawDeltaX()`, et `consomme`, qui est le total pris dans l'accumulateur.

## **Les deux séries**

À l'image 5069, le dernier mouvement est reçu : les deux colonnes le voient.

```
image  5069 brut=  -1 consomme=  -1
```

Voici les vingt images qui suivent l'arrêt de la main :

```
image  5070 brut=  -1 consomme=  +0
image  5071 brut=  -1 consomme=  +0
image  5072 brut=  -1 consomme=  +0
image  5073 brut=  -1 consomme=  +0
image  5074 brut=  -1 consomme=  +0
image  5075 brut=  -1 consomme=  +0
image  5076 brut=  -1 consomme=  +0
image  5077 brut=  -1 consomme=  +0
image  5078 brut=  -1 consomme=  +0
image  5079 brut=  -1 consomme=  +0
image  5080 brut=  -1 consomme=  +0
image  5081 brut=  -1 consomme=  +0
image  5082 brut=  -1 consomme=  +0
image  5083 brut=  -1 consomme=  +0
image  5084 brut=  -1 consomme=  +0
image  5085 brut=  -1 consomme=  +0
image  5086 brut=  -1 consomme=  +0
image  5087 brut=  -1 consomme=  +0
image  5088 brut=  -1 consomme=  +0
image  5089 brut=  -1 consomme=  +0
```

## **Ce que cela montre**

Sur ces vingt images, la colonne `brut` reste figée à −1 alors que la main ne bouge plus, tandis que la colonne `consomme` retombe à 0 dès l'image suivante. Le moteur n'écrit `rawDeltaX` que lorsqu'un événement arrive, donc la valeur brute reste en place. L'accumulateur règle ce défaut : le total n'est non nul que s'il est arrivé un mouvement pendant l'image, et la consommation le remet à zéro ensuite.

Une caméra pilotée par `consomme` s'arrête donc avec la main, alors qu'une caméra pilotée par `brut` aurait continué de tourner.
