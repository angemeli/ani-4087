# **Exercice 8 : le défaut reproduit**

## **Entrée**

Ce programme ne lit aucune donnée au clavier. Le geste a consisté à bouger la souris, puis à poser la main sans plus y toucher. Le programme affiche `rawDeltaX` à chaque image, lu directement avec `NkInput.MouseRawDeltaX()`, sans rien accumuler.

## **Sortie obtenue**

Voici les vingt lignes qui suivent l'arrêt de la main :

```
image  6909 rawDeltaX=  -1
image  6910 rawDeltaX=  -1
image  6911 rawDeltaX=  -1
image  6912 rawDeltaX=  -1
image  6913 rawDeltaX=  -1
image  6914 rawDeltaX=  -1
image  6915 rawDeltaX=  -1
image  6916 rawDeltaX=  -1
image  6917 rawDeltaX=  -1
image  6918 rawDeltaX=  -1
image  6919 rawDeltaX=  -1
image  6920 rawDeltaX=  -1
image  6921 rawDeltaX=  -1
image  6922 rawDeltaX=  -1
image  6923 rawDeltaX=  -1
image  6924 rawDeltaX=  -1
image  6925 rawDeltaX=  -1
image  6926 rawDeltaX=  -1
image  6927 rawDeltaX=  -1
image  6928 rawDeltaX=  -1
```

## **Ce que ces lignes prouvent**

Ces vingt lignes montrent que `rawDeltaX` garde la valeur −1 image après image alors que la main ne bouge plus : ce n'est donc pas le mouvement de l'image courante, mais la dernière valeur reçue, qui reste en place tant qu'aucun nouvel événement n'arrive.

## **Explication**

Dans le moteur, `rawDeltaX` n'est écrit que lorsqu'un événement brut de souris est reçu. `NewFrame()` remet seulement à zéro le delta de l'image (`frameDeltaX`), et jamais `rawDeltaX`. Un programme qui lit cette valeur à chaque image continue donc de voir un mouvement, par exemple pour tourner une caméra, même quand la main est immobile.