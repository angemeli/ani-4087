#include <cmath>
#include <iostream>
#include <string>

using namespace std;

const double PI = 3.14159265358979323846;

// Convertit des degrés en radians
double enRadians(double degres) {
   return degres * PI / 180.0;
}

int main() {
   long long v;
   int n;
   cin >> v >> n;

   // Aucune pose : une seule ligne
   if (n == 0) {
      cout << "AUCUNE POSE\n";
      return 0;
   }

   // Nombre de poses touchées par chaque symptôme
   int plonge = 0;
   int monte = 0;
   int lent = 0;
   int roule = 0;
   int garde = 0;

   double vitesse = static_cast<double>(v);

   for (int i = 1; i <= n; i++) {
      long long lacet, tangage, roulis;
      cin >> lacet >> tangage >> roulis;

      // Angles en radians
      double lacetRad = enRadians(static_cast<double>(lacet));
      double tangageRad = enRadians(static_cast<double>(tangage));
      double roulisRad = enRadians(static_cast<double>(roulis));

      // Avant de la tête, et composante verticale de sa droite
      double fx = -cos(tangageRad) * sin(lacetRad);
      double fy = sin(tangageRad);
      double fz = -cos(tangageRad) * cos(lacetRad);
      double ry = sin(roulisRad) * cos(tangageRad);

      // Longueur de l'avant dans le plan du sol, gardée avant tout arrondi
      double plat = sqrt(fx * fx + fz * fz);

      // Les trois mesures de la version naïve, arrondies au plus proche
      long long vy = llround(vitesse * fy);
      long long h = llround(vitesse * plat);
      long long ly = llround(vitesse * ry);

      // Symptômes, dans l'ordre imposé, comparés sur les valeurs arrondies
      string symptomes;

      if (vy < 0) {
         symptomes += " PLONGE";
         plonge++;
      }

      if (vy > 0) {
         symptomes += " MONTE";
         monte++;
      }

      if (h < v) {
         symptomes += " LENT";
         lent++;
      }

      if (ly != 0) {
         symptomes += " ROULE";
         roule++;
      }

      if (plat <= 0.0001) {
         symptomes += " GARDE";
         garde++;
      }
      
      if (symptomes.empty()) {
         symptomes = " AUCUNE";
      }

      cout << i << " " << vy << " " << h << " " << ly << symptomes << "\n";
   }

   cout << "PLONGE " << plonge << " MONTE " << monte << " LENT " << lent
        << " ROULE " << roule << " GARDE " << garde << "\n";

   return 0;
}
