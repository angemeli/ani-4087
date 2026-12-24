#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Assemble quatre octets en un entier de 32 bits : l'octet de tête est le plus significatif
unsigned long long assembler(const vector<unsigned long long>& octets, int debut) {
   unsigned long long valeur = 0;
   for (int i = 0; i < 4; i++) {
      valeur = valeur * 256 + octets[debut + i];
   }
   return valeur;
}

int main() {
   // Notre propre identifiant, jusqu'à 4294967295 : un entier 64 bits suffit
   unsigned long long m;
   int n;
   cin >> m >> n;

   int recus = 0;
   int soi = 0;
   int invalides = 0;

   for (int i = 1; i <= n; i++) {
      int taille;
      cin >> taille;

      // Lecture des octets, écrits en hexadécimal : on les lit tous, même si le paquet est invalide
      vector<unsigned long long> octets;
      for (int j = 0; j < taille; j++) {
         string texte;
         cin >> texte;
         octets.push_back(stoull(texte, nullptr, 16));
      }

      // Un paquet valide fait exactement 8 octets
      if (taille != 8) {
         cout << i << " INVALIDE\n";
         invalides++;
      }
      else {
         unsigned long long id = assembler(octets, 0);
         unsigned long long compteur = assembler(octets, 4);

         // Notre propre envoi, revenu par la diffusion
         if (id == m) {
            cout << i << " SOI\n";
            soi++;
         }
         else {
            cout << i << " " << id << " " << compteur << "\n";
            recus++;
         }
      }
   }

   cout << "RECUS " << recus << " SOI " << soi << " INVALIDES " << invalides << "\n";

   return 0;
}
