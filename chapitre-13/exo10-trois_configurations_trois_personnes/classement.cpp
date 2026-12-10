#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
   int p, c;
   if (!(cin >> p >> c)) {
      return 0;
   }

   if (p == 0) {
      cout << "AUCUNE PERSONNE\n";
      return 0;
   }

   vector<string> nomsConfigs(c);
   for (int j = 0; j < c; j++) {
      cin >> nomsConfigs[j];
   }

   vector<long long> sommeConfig(c, 0);
   vector<long long> sommePassage(c, 0);
   vector<vector<int>> classements(p, vector<int>(c));

   for (int i = 0; i < p; i++) {
      string nomPersonne;
      cin >> nomPersonne;

      vector<long long> notePersonne(c, 0);

      for (int rang = 0; rang < c; rang++) {
         string cfg;
         long long note;
         cin >> cfg >> note;

         sommePassage[rang] += note;

         for (int j = 0; j < c; j++) {
            if (nomsConfigs[j] == cfg) {
               notePersonne[j] = note;
               sommeConfig[j] += note;
               break;
            }
         }
      }

      // Initialisation des indices 0..C-1 dans l'ordre de la ligne des noms
      vector<int> ordre(c);
      for (int j = 0; j < c; j++) {
         ordre[j] = j;
      }

      // Tri décroissant par note, puis par ordre de la ligne des noms en cas d'égalité
      sort(ordre.begin(), ordre.end(), [&](int a, int b) {
         if (notePersonne[a] != notePersonne[b]) {
            return notePersonne[a] > notePersonne[b];
         }
         return a < b;
      });

      classements[i] = ordre;

      cout << nomPersonne;
      for (int j = 0; j < c; j++) {
         cout << " " << nomsConfigs[ordre[j]];
      }
      cout << "\n";
   }

   // Vérification si tous les classements sont identiques
   bool tousIdentiques = true;
   for (int i = 1; i < p; i++) {
      if (classements[i] != classements[0]) {
         tousIdentiques = false;
         break;
      }
   }
   cout << "IDENTIQUES " << (tousIdentiques ? "OUI" : "NON") << "\n";

   // Moyennes en dixièmes par configuration dans l'ordre de la ligne des noms
   for (int j = 0; j < c; j++) {
      long long moy = (sommeConfig[j] * 10) / p;
      cout << "MOYENNE " << nomsConfigs[j] << " " << moy << "\n";
   }

   // Moyennes en dixièmes par rang de passage
   for (int rang = 0; rang < c; rang++) {
      long long moy = (sommePassage[rang] * 10) / p;
      cout << "PASSAGE " << (rang + 1) << " " << moy << "\n";
   }

   // Premier partout
   bool premierPartout = (c >= 1);
   for (int i = 1; i < p && premierPartout; i++) {
      if (classements[i][0] != classements[0][0]) {
         premierPartout = false;
      }
   }
   if (premierPartout) {
      cout << "PREMIER_PARTOUT " << nomsConfigs[classements[0][0]] << "\n";
   }
   else {
      cout << "PREMIER_PARTOUT AUCUNE\n";
   }

   // Second partout
   bool secondPartout = (c >= 2);
   for (int i = 1; i < p && secondPartout; i++) {
      if (classements[i][1] != classements[0][1]) {
         secondPartout = false;
      }
   }
   if (secondPartout) {
      cout << "SECOND_PARTOUT " << nomsConfigs[classements[0][1]] << "\n";
   }
   else {
      cout << "SECOND_PARTOUT AUCUNE\n";
   }

   return 0;
}
