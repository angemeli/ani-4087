# **Exercice 10 : le retour de focus**

## **Ce que nous avons fait**

Nous sommes repartis de l'accumulateur de l'exercice précédent et nous avons suivi le focus de la fenêtre avec `NkWindowFocusLostEvent` et `NkWindowFocusGainedEvent`. Nous avons ensuite essayé deux variantes :

- **sans remise à zéro hors focus** : tant que la fenêtre n'a pas le focus, nous ne consommons pas l'accumulateur ;
- **avec remise à zéro hors focus** : nous consommons l'accumulateur à chaque image, et nous jetons la valeur quand la fenêtre n'a pas le focus.

Dans les deux cas, nous avons cliqué ailleurs, bougé la souris longuement, puis nous sommes revenus sur la fenêtre.

## **Variante sans remise à zéro hors focus**

```
image  7016 --- FOCUS PERDU
image 50472 --- FOCUS RETROUVE
image 50473 focus=1 consomme=(-880,+70)
image 54214 focus=1 consomme=(+1,+0)
image 54239 focus=1 consomme=(+2,+0)
image 54263 focus=1 consomme=(+1,+0)
image 54285 focus=1 consomme=(+2,+0)
```

Dès l'image qui suit le retour du focus, l'accumulateur livre d'un seul coup un total de (−880, +70). Ensuite, les valeurs redeviennent petites (+1, +2), ce qui correspond aux vrais mouvements de la main dans la fenêtre.

## **Variante avec remise à zéro hors focus**

Pendant que la fenêtre n'a pas le focus, des valeurs arrivent quand même et sont jetées :

```
image  4014 --- FOCUS PERDU
image  8583 focus=0 consomme=(-1,+0)  (jete)
image  8607 focus=0 consomme=(-1,+0)  (jete)
image  8632 focus=0 consomme=(-1,+0)  (jete)
image  8656 focus=0 consomme=(-1,+0)  (jete)
image  8680 focus=0 consomme=(-1,+0)  (jete)
```

Après le retour du focus, seules de petites valeurs apparaissent :

```
image 37902 --- FOCUS RETROUVE
image 41025 focus=1 consomme=(-1,+0)
image 41049 focus=1 consomme=(-1,+0)
image 41071 focus=1 consomme=(-2,+0)
image 41093 focus=1 consomme=(-1,+1)
image 41113 focus=1 consomme=(-2,+0)
```

Il n'y a plus aucun saut : au retour, l'accumulateur repart de zéro.

## **Ce que nous observons**

Les lignes marquées `(jete)` montrent que les événements bruts continuent d'arriver même quand la fenêtre n'a pas le focus : le moteur enregistre l'entrée brute avec l'option `RIDEV_INPUTSINK`, qui livre ces événements à la fenêtre sans qu'elle soit au premier plan. Si l'on ne consomme pas l'accumulateur pendant cette période, tous ces mouvements s'additionnent, et ils sont appliqués en une seule image au retour du focus. C'est ce qui produit le (−880, +70) de la première variante : la caméra aurait tourné brusquement d'un seul coup, alors que la main n'a rien fait dans la fenêtre.

## **Le rapprochement avec le simulateur**

Le simulateur du moteur (`NkXrSimulatorBackend`, dans `WaitFrame`) consomme l'accumulateur à chaque image, même quand il n'en fait rien, et le commentaire en donne la raison : sans cela, les mouvements faits hors focus frappent d'un coup au retour du focus. Notre première variante reproduit exactement ce défaut, et notre seconde applique la règle du simulateur. La remise à zéro hors focus n'est donc pas un détail : c'est elle qui sépare ce que la main a fait dans la fenêtre de ce qu'elle a fait ailleurs.
