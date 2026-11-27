#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <string>
#include <vector>

using namespace std;

// Une unité de compilation est un fichier dont le nom finit par .cpp
bool estUnite(const string& nom) {
   const string suffixe = ".cpp";

   return nom.size() >= suffixe.size() &&
          nom.compare(nom.size() - suffixe.size(), suffixe.size(), suffixe) == 0;
}

int main() {
   // Les en-têtes externes, à installer à part
   int e;
   cin >> e;
   set<string> externes;

   for (int i = 0; i < e; i++) {
      string nom;
      cin >> nom;
      externes.insert(nom);
   }

   // Les fichiers du projet : nom -> liste des inclusions, dans l'ordre des #include
   int f;
   cin >> f;
   map<string, vector<string>> inclusions;
   vector<string> unites;

   for (int i = 0; i < f; i++) {
      string nom;
      int k;
      cin >> nom >> k;

      vector<string> liste;

      for (int j = 0; j < k; j++) {
         string inclus;
         cin >> inclus;
         liste.push_back(inclus);
      }

      inclusions[nom] = liste;

      if (estUnite(nom)) {
         unites.push_back(nom);
      }
   }

   int touchees = 0;

   for (const string& unite : unites) {
      map<string, string> parent;   // pour chaque nom, le fichier qui l'a fait rencontrer
      set<string> vus; // noms déjà rencontrés, l'unité comprise
      queue<string> file; // parcours par niveaux
      string trouve; // premier en-tête externe rencontré

      vus.insert(unite);
      file.push(unite);

      while (!file.empty() && trouve.empty()) {
         string courant = file.front();
         file.pop();

         // Un nom sans entrée est un en-tête du système : il n'inclut rien
         auto it = inclusions.find(courant);

         if (it == inclusions.end()) {
            continue;
         }

         for (const string& inclus : it->second) {
            if (vus.count(inclus)) {
               continue;
            }

            vus.insert(inclus);
            parent[inclus] = courant;

            // Un en-tête externe n'inclut rien : on s'arrête dès qu'on le rencontre
            if (externes.count(inclus)) {
               trouve = inclus;
               break;
            }

            file.push(inclus);
         }
      }

      if (trouve.empty()) {
         cout << unite << " NON\n";
      } 
      
      else {
         // Reconstruction du chemin en remontant de l'en-tête externe jusqu'à l'unité
         string chemin = trouve;
         string noeud = trouve;

         while (noeud != unite) {
            noeud = parent[noeud];
            chemin = noeud + ">" + chemin;
         }

         cout << unite << " OUI " << chemin << "\n";
         touchees++;
      }
   }

   cout << "TOUCHEES " << touchees << " SUR " << unites.size() << "\n";

   return 0;
}
