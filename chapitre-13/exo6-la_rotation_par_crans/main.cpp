#include <iostream>

using namespace std;

// Valeur absolue d'un entier 64 bits
long long abs64(long long val) {
   return (val < 0) ? -val : val;
}

int main() {
   long long s, c;
   cin >> s >> c;

   int n;
   cin >> n;

   // Aucune image : une seule ligne
   if (n == 0) {
      cout << "AUCUNE IMAGE\n";
      return 0;
   }

   bool arme = false;
   long long cumul = 0;
   long long crans = 0;
   long long sansArmement = 0;

   for (int i = 1; i <= n; i++) {
      long long a;
      cin >> a;

      long long absA = abs64(a);

      // Compte les crans qu'aurait donnés un programme sans armement
      if (absA > s) {
         sansArmement++;
      }

      long long pivot = 0;

      // Déclenchement uniquement si non armé et seuil strictement franchi
      if (!arme && absA > s) {
         pivot = (a > 0) ? c : -c;
         arme = true;
         crans++;
      }
      else if (arme && 2 * absA < s) {
         // Désarmement uniquement strictement sous la moitié du seuil
         arme = false;
      }

      cumul += pivot;
      long long lacet = ((cumul % 360) + 360) % 360;

      cout << i << " " << pivot << " " << lacet << "\n";
   }

   cout << "CRANS " << crans << " SANS_ARMEMENT " << sansArmement << "\n";

   return 0;
}
