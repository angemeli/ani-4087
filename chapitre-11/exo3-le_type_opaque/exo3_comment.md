# **Chapitre 11 - Exercice 3 : le type opaque**

## **Compilation et exécution**
La commande suivante nous a permis de compiler notre programme, sans aucun avertissement

```cmd
clang++ -std=c++17 -Wall main.cpp -o programme
```

## **Entrée**
Les entrées effectuées pour l'exécution de l'exemple de l'énoncé, ligne par ligne

```cmd
1 openxr.h
5
main.cpp 2 MaSalle.h NKXR.h
NKXR.h 1 NkXrSession.h
NkXrSession.h 1 NkXrOpenXRBackend.h
NkXrOpenXRBackend.h 0
NkXrOpenXRBackend.cpp 3 NkXrOpenXRBackend.h openxr.h windows.h
```

## **Sortie obtenue**

```cmd
main.cpp NON
NkXrOpenXRBackend.cpp OUI NkXrOpenXRBackend.cpp>openxr.h
TOUCHEES 1 SUR 2
```

## **Détail par unité de compilation**

| Unité | Parcours par niveaux | Résultat |
|---|---|---|
| main.cpp | Niveau 1 : `MaSalle.h` (en-tête du système, il n'inclut rien) et `NKXR.h`. Niveau 2 : `NkXrSession.h`. Niveau 3 : `NkXrOpenXRBackend.h`, qui n'inclut rien. Aucun en-tête externe n'est atteint | NON |
| NkXrOpenXRBackend.cpp | Niveau 1 : `NkXrOpenXRBackend.h` et `openxr.h`, un en-tête externe | OUI, chemin `NkXrOpenXRBackend.cpp>openxr.h` |

C'est l'effet du type opaque : l'en-tête du backend ne dit rien d'OpenXR, seul son `.cpp` en a besoin.

## **Bilan**

- `main.cpp` affiche `NON` : aucun de ses fichiers, de proche en proche, n'inclut `openxr.h`.
- `NkXrOpenXRBackend.cpp` affiche `OUI` avec le chemin `NkXrOpenXRBackend.cpp>openxr.h`.
- `TOUCHEES` affiche `1 SUR 2` : une unité de compilation sur deux a besoin d'un en-tête externe.

## **Cas limite testé**
Ce cas limite regroupe plusieurs pièges de l'énoncé dans un seul projet, avec deux en-têtes externes (`openxr.h` et `vulkan.h`). Il permet de voir et de comprendre cinq choses :

- **Le parcours se fait par niveaux.** Dans `a.cpp`, le premier fichier écrit (`A.h`) mène à `openxr.h`, mais seulement au niveau 2. `vulkan.h`, écrit après, est un en-tête externe direct (niveau 1) : c'est lui qui est rencontré en premier.
- **Une inclusion circulaire ne fait pas tourner le programme en rond.** `B.h` et `C.h` s'incluent l'un l'autre, mais un nom déjà rencontré n'est pas repris, et le chemin traverse bien les trois fichiers.
- **Une unité n'est pas reprise.** `D.h` inclut `c.cpp`, l'unité de départ : elle est déjà rencontrée, donc ignorée.
- **Un nom inconnu est un en-tête du système.** `stdio.h` n'est ni un fichier du projet ni un en-tête externe : il n'inclut rien et ne gêne pas.
- **Un `.h` n'est jamais une unité.** `E.h` inclut `openxr.h`, mais il n'a pas de ligne dans la sortie et ne compte pas dans le nombre d'unités.

Les entrées effectuées sont les suivantes :

```cmd
2 openxr.h vulkan.h
9
a.cpp 3 A.h vulkan.h stdio.h
A.h 1 openxr.h
b.cpp 1 B.h
B.h 1 C.h
C.h 2 B.h openxr.h
c.cpp 2 stdio.h D.h
D.h 1 c.cpp
E.h 1 openxr.h
d.cpp 0
```

Le résultat obtenu est le suivant :

```cmd
a.cpp OUI a.cpp>vulkan.h
b.cpp OUI b.cpp>B.h>C.h>openxr.h
c.cpp NON
d.cpp NON
TOUCHEES 2 SUR 4
```

| Unité | Parcours par niveaux | Résultat |
|---|---|---|
| a.cpp | Niveau 1 : `A.h`, puis `vulkan.h`, un en-tête externe : on s'arrête là, sans aller voir `openxr.h` dans `A.h` | OUI, chemin `a.cpp>vulkan.h` |
| b.cpp | Niveau 1 : `B.h`. Niveau 2 : `C.h`. Niveau 3 : `B.h` (déjà vu, ignoré), puis `openxr.h`, un en-tête externe | OUI, chemin `b.cpp>B.h>C.h>openxr.h` |
| c.cpp | Niveau 1 : `stdio.h` (en-tête du système) et `D.h`. Niveau 2 : `c.cpp` (déjà vu, ignoré). Aucun en-tête externe n'est atteint | NON |
| d.cpp | Aucune inclusion | NON |

Le projet compte 4 unités de compilation (`a.cpp`, `b.cpp`, `c.cpp` et `d.cpp`) dont 2 sont touchées, d'où `TOUCHEES 2 SUR 4`.