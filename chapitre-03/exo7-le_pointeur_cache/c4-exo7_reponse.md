**Exercice 7 : le pointeur caché**

**Montage**

Curseur caché avec `ShowMouse(false)`, confiné avec `ClipMouseToClient(true)`. À chaque image : `x`, `y` (`NkInput.MouseX/MouseY`) et `rawDelta` (`NkInput.MouseRawDeltaX/Y`). Geste : souris poussée vers la gauche sans s'arrêter.

**Série 1 : extrait de quelques valeurs avant le bord**

```
x= 152 y= 226 rawDelta=(  -7,  -1)
x= 131 y= 226 rawDelta=(  -6,  +0)
x=  93 y= 226 rawDelta=(  -9,  +0)
x=  49 y= 227 rawDelta=( -12,  +0)
x=  18 y= 228 rawDelta=( -12,  +0)
x=   1 y= 228 rawDelta=( -12,  +0)
```

`x` diminue et `rawDelta` est négatif : les deux séries bougent ensemble.

**Série 2 : extrait de quelques valeurs au bord**

```
x=   0 y= 228 rawDelta=( -12,  +0)  <-- BORD
x=   0 y= 228 rawDelta=( -11,  +0)  <-- BORD
x=   0 y= 227 rawDelta=(  -8,  -1)  <-- BORD
x=   0 y= 220 rawDelta=( -10,  +0)  <-- BORD
x=   0 y= 216 rawDelta=(  -8,  +0)  <-- BORD
x=   0 y= 212 rawDelta=( -10,  -1)  <-- BORD
```

`x` reste bloqué à 0, alors que `rawDelta` continue de varier (−8 à −12).

**Laquelle continue de bouger, et pourquoi c'est celle-là**

C'est `rawDelta` qui continue. La position `x`, `y` est bloquée par le bord de la zone client, car le curseur ne peut pas aller plus loin. `rawDelta` mesure le mouvement physique de la souris, sans accélération du système, et n'a pas de limite.

Pour tourner la tête ou la caméra, il faut un mouvement sans fin : une position bornée par l'écran arrêterait la rotation au bord. On utilise donc `rawDelta`.