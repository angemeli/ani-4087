#include <iostream>
#include <set>
#include <string>
#include <vector>

using namespace std;

// Lit une liste : son nombre de noms, puis les noms eux-mêmes (séparés par des espaces ou des sauts de ligne)
vector<string> lireListe() {
   int n = 0;
   cin >> n;

   vector<string> noms;
   for (int i = 0; i < n; i++) {
      string nom;
      cin >> nom;
      noms.push_back(nom);
   }
   
   return noms;
}

int main() {
   // A : le backend du vrai casque, B : le simulateur
   vector<string> a = lireListe();
   vector<string> b = lireListe();

   // Des ensembles pour savoir vite si un nom est présent dans l'autre liste
   set<string> ensembleA(a.begin(), a.end());
   set<string> ensembleB(b.begin(), b.end());

   // Noms présents dans les deux listes
   int communs = 0;
   for (const string& nom : a) {
      if (ensembleB.count(nom)) {
         communs++;
      }
   }
   cout << "DEUX " << communs << "\n";

   int differentes = 0;

   // Noms de A absents de B, dans l'ordre de A
   for (const string& nom : a) {
      if (!ensembleB.count(nom)) {
         cout << "SEUL_A " << nom << "\n";
         differentes++;
      }
   }

   // Noms de B absents de A, dans l'ordre de B
   for (const string& nom : b) {
      if (!ensembleA.count(nom)) {
         cout << "SEUL_B " << nom << "\n";
         differentes++;
      }
   }

   // u compte les noms différents des deux listes réunies, pas la somme des tailles
   set<string> reunion(ensembleA);
   reunion.insert(ensembleB.begin(), ensembleB.end());

   cout << "DIFFERENTES " << differentes << " SUR " << reunion.size() << "\n";

   return 0;
}
