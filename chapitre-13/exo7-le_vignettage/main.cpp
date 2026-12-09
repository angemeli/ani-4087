#include <iostream>

using namespace std;

// Division entière arrondie vers l'entier supérieur (pour distance > 0 et pas > 0)
long long ceilDiv(long long distance, long long pas) {
   return (distance + pas - 1) / pas;
}

int main() {
   long long vmax, f, pf, po, hz;
   int n;
   cin >> vmax >> f >> pf >> po >> hz >> n;

   // Temps théoriques pour fermer de 0 à F et rouvrir de F à 0
   long long nbFerme = ceilDiv(f, pf);
   long long msFerme = (nbFerme * 1000) / hz;

   long long nbOuvre = ceilDiv(f, po);
   long long msOuvre = (nbOuvre * 1000) / hz;

   long long c = 0;
   long long maxFermeture = 0;
   long long imagesAssombries = 0;

   for (int i = 1; i <= n; i++) {
      long long vitesse;
      cin >> vitesse;

      // Vitesse bornée à vmax, puis cible proportionnelle tronquée
      long long vBornee = (vitesse > vmax) ? vmax : vitesse;
      long long cible = (f * vBornee) / vmax;

      // Progression graduelle vers la cible sans jamais la dépasser
      if (cible > c) {
         long long suivant = c + pf;
         c = (suivant < cible) ? suivant : cible;
      }
      else if (cible < c) {
         long long suivant = c - po;
         c = (suivant > cible) ? suivant : cible;
      }

      cout << i << " " << cible << " " << c << "\n";

      if (c > maxFermeture) {
         maxFermeture = c;
      }
      if (c > 0) {
         imagesAssombries++;
      }
   }

   cout << "FERMETURE " << nbFerme << " IMAGES " << msFerme << " MS\n";
   cout << "OUVERTURE " << nbOuvre << " IMAGES " << msOuvre << " MS\n";
   cout << "MAX " << maxFermeture << " IMAGES_ASSOMBRIES " << imagesAssombries << "\n";

   return 0;
}
