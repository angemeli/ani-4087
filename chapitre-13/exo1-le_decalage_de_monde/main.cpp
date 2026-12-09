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
   long long v, dz;
   int n;
   cin >> v >> dz >> n;

   // Aucune image : une seule ligne
   if (n == 0) {
      cout << "AUCUNE IMAGE\n";
      return 0;
   }

   // Décalage de monde et distance parcourue : on les garde en double
   // et on n'arrondit qu'à l'affichage
   double x = 0.0;
   double z = 0.0;
   double distance = 0.0;

   for (int i = 1; i <= n; i++) {
      long long lacet, tangage, sx, sy, dt;
      cin >> lacet >> tangage >> sx >> sy >> dt;

      string etat;

      // Zone morte : on compare les carrés, en entiers, sans racine
      if (sx * sx + sy * sy < dz * dz) {
         etat = "ZONE_MORTE";
      }
      else {
         // L'avant du regard, aplati : la composante verticale est laissée de côté
         double lacetRad = enRadians(static_cast<double>(lacet));
         double tangageRad = enRadians(static_cast<double>(tangage));
         double fx = -sin(lacetRad) * cos(tangageRad);
         double fz = -cos(lacetRad) * cos(tangageRad);
         double longueur = sqrt(fx * fx + fz * fz);

         // Garde-fou : regard vertical, on n'avance pas
         if (longueur <= 0.0001) {
            etat = "VERTICAL";
         }
         else {
            // Renormalisation, puis la droite dans le plan du sol
            fx /= longueur;
            fz /= longueur;
            double rx = -fz;
            double rz = fx;

            // Part utile du manche, une fois la zone morte retirée
            double a = sqrt(static_cast<double>(sx * sx + sy * sy)) / 1000.0;
            double m = static_cast<double>(dz) / 1000.0;
            double u = (a - m) / (1.0 - m);
            double d = static_cast<double>(v) * u * static_cast<double>(dt) / 1000.0;

            // Direction du manche, puis pas dans le plan du sol
            double nx = static_cast<double>(sx) / (1000.0 * a);
            double ny = static_cast<double>(sy) / (1000.0 * a);
            double px = (fx * ny + rx * nx) * d;
            double pz = (fz * ny + rz * nx) * d;

            x += px;
            z += pz;
            distance += sqrt(px * px + pz * pz);
            etat = "MARCHE";
         }
      }

      cout << i << " " << llround(x) << " " << llround(z) << " " << etat << "\n";
   }

   cout << "DISTANCE " << llround(distance) << "\n";

   return 0;
}
