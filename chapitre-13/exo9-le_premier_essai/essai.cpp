#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Mouvement {
   long long t;
   string genre;
};

// Associe un niveau de risque au genre de mouvement
string risqueDuGenre(const string& genre) {
   if (genre == "TETE" || genre == "MARCHE") {
      return "NUL";
   }
   if (genre == "CONSTANTE") {
      return "FAIBLE";
   }
   if (genre == "ACCELERE" || genre == "VERTICAL") {
      return "FORT";
   }
   return "TRES_FORT";
}

int main() {
   long long tTotal;
   int n;
   cin >> tTotal >> n;

   vector<Mouvement> mouvements;
   bool aSigne = false;
   long long premierSigneT = tTotal;
   string premierSigneGenre;

   for (int i = 0; i < n; i++) {
      long long t;
      string type, genre;
      cin >> t >> type >> genre;

      if (type == "MOUVEMENT") {
         mouvements.push_back({t, genre});
      }
      else if (type == "SIGNE") {
         if (!aSigne) {
            aSigne = true;
            premierSigneT = t;
            premierSigneGenre = genre;
         }
      }
   }

   // Affichage des segments de mouvement
   if (mouvements.empty()) {
      cout << "SEGMENT AUCUN\n";
   }
   else {
      for (size_t i = 0; i < mouvements.size(); i++) {
         long long debut = mouvements[i].t;
         long long fin = (i + 1 < mouvements.size()) ? mouvements[i + 1].t : tTotal;
         string risque = risqueDuGenre(mouvements[i].genre);

         cout << "SEGMENT " << debut << " " << fin << " "
              << mouvements[i].genre << " " << risque << "\n";
      }
   }

   // Détermination de l'instant d'arrêt au premier signe
   long long arret = tTotal;
   if (aSigne) {
      arret = premierSigneT;
      cout << "PREMIER_SIGNE " << premierSigneT << " " << premierSigneGenre << "\n";
   }
   else {
      cout << "PREMIER_SIGNE AUCUN\n";
   }

   // Cumul des secondes FORT ou TRES_FORT strictement avant ARRET
   long long conflit = 0;
   for (size_t i = 0; i < mouvements.size(); i++) {
      long long debut = mouvements[i].t;
      long long fin = (i + 1 < mouvements.size()) ? mouvements[i + 1].t : tTotal;
      string risque = risqueDuGenre(mouvements[i].genre);

      if (risque == "FORT" || risque == "TRES_FORT") {
         long long finUtile = (fin < arret) ? fin : arret;
         if (finUtile > debut) {
            conflit += (finUtile - debut);
         }
      }
   }

   long long deTrop = tTotal - arret;

   cout << "ARRET " << arret << "\n";
   cout << "CONFLIT " << conflit << "\n";
   cout << "DE_TROP " << deTrop << "\n";

   return 0;
}
