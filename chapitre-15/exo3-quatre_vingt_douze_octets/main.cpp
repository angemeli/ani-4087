#include <iostream>
#include <map>
#include <string>
#include <utility>

using namespace std;

// Arrondit une valeur au premier multiple de "multiple" qui la suit (ou qui l'égale)
long long arrondirAuMultiple(long long valeur, long long multiple) {
   return (valeur + multiple - 1) / multiple * multiple;
}

int main() {
   // Taille et alignement de chaque type, en octets
   map<string, pair<long long, long long>> types = {
      {"U8", {1, 1}}, {"BOOL", {1, 1}}, {"U16", {2, 2}},
      {"U32", {4, 4}}, {"F32", {4, 4}}, {"F64", {8, 8}},
      {"VEC3", {12, 4}}, {"QUAT", {16, 4}}, {"POSE", {28, 4}}};

   int k;
   cin >> k;

   long long fin = 0;              // fin du dernier champ rangé
   long long brut = 0;             // somme des tailles, sans remplissage
   long long plusGrandAlignement = 1;

   // Rangement des champs dans l'ordre : chacun commence au premier multiple de son alignement
   for (int i = 1; i <= k; i++) {
      string nom;
      cin >> nom;

      long long taille = types[nom].first;
      long long alignement = types[nom].second;

      long long decalage = arrondirAuMultiple(fin, alignement);
      cout << i << " " << nom << " " << decalage << "\n";

      fin = decalage + taille;
      brut += taille;
      if (alignement > plusGrandAlignement) {
         plusGrandAlignement = alignement;
      }
   }

   // La structure se termine au multiple suivant du plus grand alignement (0 si elle est vide)
   long long structure = arrondirAuMultiple(fin, plusGrandAlignement);

   // Un datagramme porte 8 octets d'en-tête UDP et 20 d'en-tête IP
   long long datagramme = structure + 28;

   cout << "BRUT " << brut << "\n";
   cout << "STRUCTURE " << structure << "\n";
   cout << "DATAGRAMME " << datagramme << "\n";

   int l;
   cin >> l;

   // Une ligne de débit par couple (personnes, cadence)
   for (int i = 0; i < l; i++) {
      long long personnes, cadence;
      cin >> personnes >> cadence;

      long long octets = structure * personnes * cadence;

      // Kilo-octets arrondis au dixième, moitié vers le haut, en entiers
      long long dixiemes = (octets * 10 + 512) / 1024;

      cout << personnes << " " << cadence << " " << octets << " "
           << dixiemes / 10 << "." << dixiemes % 10 << "\n";
   }

   return 0;
}
