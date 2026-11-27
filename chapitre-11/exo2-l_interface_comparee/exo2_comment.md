# **Chapitre 11 - Exercice 2 : l'interface comparée**

## **Compilation et exécution**
Les commandes suivantes nous ont permis de compiler notre programme sans aucun avertissement, puis de l'exécuter en écrivant sa sortie dans `resultat.txt`

```cmd
clang++ -std=c++17 -Wall comparer.cpp -o comparer
comparer < entree.txt > resultat.txt
```

## **Entrée**
Les deux listes relevées dans les en-têtes du module : la liste A (backend du vrai casque, 31 noms) puis la liste B (simulateur, 21 noms)

```cmd
31
Initialize Shutdown GetVulkanRequirements GetVulkanPhysicalDevice
BindVulkan CreateHmdSwapchains SubmitEyes GetSystemInfo GetState
PollEvent BeginSession EndSession RequestExit WaitFrame BeginFrame
EndFrame LocateViews LocateSpace AttachActions SyncActions ApplyHaptic
LocateHand GetPerfMetrics GetDisplayRefreshRates GetDisplayRefreshRate
RequestDisplayRefreshRate GetVisibilityMask GetActionStateBool
GetActionStateFloat GetActionStateVec2 LocateActionPose
21
Initialize Shutdown GetSystemInfo GetState PollEvent BeginSession
EndSession RequestExit WaitFrame BeginFrame EndFrame LocateViews
LocateSpace AttachActions SyncActions GetActionStateBool
GetActionStateFloat GetActionStateVec2 LocateActionPose DebugSetHead
DebugPushSample
```

## **Sortie obtenue**

```cmd
DEUX 19
SEUL_A GetVulkanRequirements
SEUL_A GetVulkanPhysicalDevice
SEUL_A BindVulkan
SEUL_A CreateHmdSwapchains
SEUL_A SubmitEyes
SEUL_A ApplyHaptic
SEUL_A LocateHand
SEUL_A GetPerfMetrics
SEUL_A GetDisplayRefreshRates
SEUL_A GetDisplayRefreshRate
SEUL_A RequestDisplayRefreshRate
SEUL_A GetVisibilityMask
SEUL_B DebugSetHead
SEUL_B DebugPushSample
DIFFERENTES 14 SUR 33
```

## **Détail de la comparaison**

| Catégorie | Nombre | Méthodes |
|---|---|---|
| Dans les deux listes | 19 | Initialize, Shutdown, GetSystemInfo, GetState, PollEvent, BeginSession, EndSession, RequestExit, WaitFrame, BeginFrame, EndFrame, LocateViews, LocateSpace, AttachActions, SyncActions, GetActionStateBool, GetActionStateFloat, GetActionStateVec2, LocateActionPose |
| Casque seul (`SEUL_A`) | 12 | GetVulkanRequirements, GetVulkanPhysicalDevice, BindVulkan, CreateHmdSwapchains, SubmitEyes, ApplyHaptic, LocateHand, GetPerfMetrics, GetDisplayRefreshRates, GetDisplayRefreshRate, RequestDisplayRefreshRate, GetVisibilityMask |
| Simulateur seul (`SEUL_B`) | 2 | DebugSetHead, DebugPushSample |

## **Bilan**

- `DEUX` affiche la valeur 19 : les 19 noms présents dans les deux listes.
- `SEUL_A` compte 12 noms (31 − 19) et `SEUL_B` en compte 2 (21 − 19).
- `DIFFERENTES` affiche `14 SUR 33` : 14 noms présents dans une seule liste (12 + 2), sur 33 noms différents en tout (31 + 21 − 19, et non 52, la somme des deux listes).

## **Cas limite testé**
Ce cas limite permet de voir et de comprendre trois choses :

- **Les listes peuvent être écrites sur plusieurs lignes.** Les noms sont séparés indifféremment par des espaces ou des sauts de ligne, et la liste B est coupée en trois lignes.
- **L'ordre d'origine est conservé.** Les `SEUL_A` sortent dans l'ordre de A (`Beta` avant `Alpha`) et les `SEUL_B` dans l'ordre de B (`Gamma` avant `Delta`), pas dans l'ordre alphabétique.
- **`u` compte les noms réunis, pas la somme des listes.** Les deux listes ont 4 noms chacune, mais 2 sont communs : il y a 6 noms différents, et non 8.

Les entrées effectuées sont les suivantes :

```cmd
4
Zeta Beta
Mu Alpha
4 Mu Gamma
Zeta
Delta
```

Le résultat obtenu est le suivant :

```cmd
DEUX 2
SEUL_A Beta
SEUL_A Alpha
SEUL_B Gamma
SEUL_B Delta
DIFFERENTES 4 SUR 6
```

| Catégorie | Nombre | Noms |
|---|---|---|
| Dans les deux listes | 2 | Zeta, Mu |
| Liste A seule | 2 | Beta, Alpha |
| Liste B seule | 2 | Gamma, Delta |

On obtient 4 noms présents dans une seule liste (2 + 2), sur 6 noms différents en tout.