# **Chapitre 11 - Exercice 4 : une question, un itinéraire**

## **Compilation et exécution**
La commande suivante nous a permis de compiler notre programme, sans aucun avertissement

```cmd
clang++ -std=c++17 -Wall main.cpp -o programme
```

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
2
C:\Rt\oculus.json
6
{
  "file_format_version": "1.0.0",
  "runtime": {
    "library_path": ".\\bin\\RtVr64.dll"
  }
}
-
0
```

## **Sortie obtenue**

```cmd
1 MANIFESTE C:\Rt\oculus.json
1 VALEUR .\bin\RtVr64.dll
1 RELATIF
1 CHARGE C:\Rt\.\bin\RtVr64.dll
2 REGISTRE AUCUN
```

## **Détail par machine**

| Machine | Registre | Valeur lue | Type | Chemin chargé |
|---|---|---|---|---|
| 1 | `C:\Rt\oculus.json` | `.\bin\RtVr64.dll` (chaque `\\` du manifeste devient un seul `\`) | RELATIF | `C:\Rt\.\bin\RtVr64.dll` |
| 2 | `-` | Aucune | Aucun runtime actif | Aucun |

Pour la machine 1, le deuxième signe de la valeur est `\` et non `:`, et le premier est `.` et non un séparateur : la valeur est donc relative. On garde le dossier du manifeste, `C:\Rt\`, jusqu'à son dernier séparateur compris, et on y ajoute la valeur telle quelle.

## **Bilan**

- La machine 1 trouve la bibliothèque `.\bin\RtVr64.dll` dans son manifeste, la reconnaît comme relative, et la charge depuis le dossier du manifeste.
- La machine 2 n'a aucun runtime actif : seule la ligne `REGISTRE AUCUN` s'affiche, sans lecture de manifeste.

## **Cas limite testé**
Ce cas limite couvre chaque branche du programme avec dix machines. Il permet de voir et de comprendre sept choses :

- **Un chemin absolu est chargé tel quel.** Un deuxième signe `:` (machine 1) ou un début par `\` ou `/` (machine 2) rend la valeur absolue.
- **Une suite d'antislashs n'en donne qu'un seul.** Le chemin réseau de la machine 2 commence par quatre antislashs dans le fichier et en garde un seul, mais reste absolu.
- **Le dernier séparateur du manifeste peut être `\` ou `/`.** Dans la machine 3, le chemin `C:\Rt/vr.json` est coupé après son `/`, et les espaces d'un chemin (machine 2) sont conservés.
- **Le scan cherche du texte, pas une vraie clé.** Dans la machine 4, le mot `"library_path"` écrit comme une valeur trompe le scan : il prend `autre.dll` au lieu de `vrai.dll`.
- **Un guillemet précédé d'un antislash arrête quand même la valeur.** Dans la machine 5, la valeur s'arrête après `ab\`.
- **Chaque échec a sa raison.** Valeur vide (6), fichier illisible (7), clé sans ses guillemets (8), absence de `:` (9), guillemet manquant (10).
- **Le manifeste est toujours annoncé avant un échec.** Seul le cas `-` n'affiche que `REGISTRE AUCUN`.

Les entrées effectuées sont les suivantes :

```cmd
10
D:\Runtimes\rt.json
3
{
  "library_path": "E:\\Drivers\\rt64.dll"
}
C:\Program Files\Rt\rt.json
1
{"library_path": "\\\\serveur\\partage\\rt.dll"}
C:\Rt/vr.json
1
{ "library_path" : "lib/rt.so" }
C:\Rt\trap.json
5
{
  "comment": "library_path",
  "other": "autre.dll",
  "library_path": "vrai.dll"
}
C:\Rt\q.json
1
{"library_path": "ab\"cd.dll"}
C:\Rt\v.json
1
{"library_path": ""}
C:\Rt\absent.json
-1
C:\Rt\c.json
3
{
  library_path: "x.dll"
}
C:\Rt\d.json
3
{
  "library_path" "x.dll"
}
C:\Rt\g.json
3
{
  "library_path": "x.dll
}
```

Le résultat obtenu est le suivant :

```cmd
1 MANIFESTE D:\Runtimes\rt.json
1 VALEUR E:\Drivers\rt64.dll
1 ABSOLU
1 CHARGE E:\Drivers\rt64.dll
2 MANIFESTE C:\Program Files\Rt\rt.json
2 VALEUR \serveur\partage\rt.dll
2 ABSOLU
2 CHARGE \serveur\partage\rt.dll
3 MANIFESTE C:\Rt/vr.json
3 VALEUR lib/rt.so
3 RELATIF
3 CHARGE C:\Rt/lib/rt.so
4 MANIFESTE C:\Rt\trap.json
4 VALEUR autre.dll
4 RELATIF
4 CHARGE C:\Rt\autre.dll
5 MANIFESTE C:\Rt\q.json
5 VALEUR ab\
5 RELATIF
5 CHARGE C:\Rt\ab\
6 MANIFESTE C:\Rt\v.json
6 ECHEC VIDE
7 MANIFESTE C:\Rt\absent.json
7 ECHEC ILLISIBLE
8 MANIFESTE C:\Rt\c.json
8 ECHEC CLE
9 MANIFESTE C:\Rt\d.json
9 ECHEC DEUX_POINTS
10 MANIFESTE C:\Rt\g.json
10 ECHEC GUILLEMET
```

| Machine | Ce qui est testé | Résultat |
|---|---|---|
| 1 | Deuxième signe `:` (lecteur `E:`) | ABSOLU, chargé tel quel |
| 2 | Chemin réseau à quatre antislashs, et espaces dans le chemin du registre | `\serveur\partage\rt.dll`, ABSOLU |
| 3 | Espace avant le `:`, et dernier séparateur `/` dans `C:\Rt/vr.json` | RELATIF, chargé depuis `C:\Rt/` |
| 4 | Le mot `"library_path"` écrit comme une valeur de `"comment"` | Le scan prend `autre.dll` |
| 5 | Guillemet précédé d'un antislash : `"ab\"cd.dll"` | La valeur s'arrête après `ab\` |
| 6 | Valeur entre guillemets vide | ECHEC VIDE |
| 7 | Fichier qui ne s'ouvre pas (`L` vaut −1) | ECHEC ILLISIBLE |
| 8 | Clé écrite sans ses guillemets | ECHEC CLE |
| 9 | Aucun `:` après la clé | ECHEC DEUX_POINTS |
| 10 | Un seul guillemet après le `:` | ECHEC GUILLEMET |