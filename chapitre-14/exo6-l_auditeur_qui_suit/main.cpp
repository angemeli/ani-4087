#include <cmath>
#include <iomanip>
#include <iostream>
#include <set>
#include <string>
#include <utility>

using namespace std;

const double PI = 3.14159265358979323846;

// Convertit des degrés en radians
double enRadians(double degres) {
   return degres * PI / 180.0;
}

int main() {
   // Positions en centimètres : la tête, puis la source
   long long hx, hy, hz, sx, sy, sz;
   cin >> hx >> hy >> hz >> sx >> sy >> sz;

   string mode;
   int n;
   cin >> mode >> n;

   // Aucune ligne : une seule ligne
   if (n == 0) {
      cout << "DIFFERENTES 0\n";
      return 0;
   }

   // Vecteur de la tête à la source, en mètres, et sa longueur
   double vx = static_cast<double>(sx - hx) / 100.0;
   double vy = static_cast<double>(sy - hy) / 100.0;
   double vz = static_cast<double>(sz - hz) / 100.0;
   double dist = sqrt(vx * vx + vy * vy + vz * vz);
   bool memePosition = (sx == hx && sy == hy && sz == hz);

   // Atténuation en 1 / dist, avec un plancher d'un mètre qui protège l'oreille
   double att = 1.0;
   if (dist > 1.0) {
      att = 1.0 / dist;
   }

   // Couples de gains différents, comptés sur les valeurs arrondies
   set<pair<long long, long long>> couples;
   long long premier = 0;

   cout << fixed << setprecision(3);

   for (int i = 0; i < n; i++) {
      long long lacet;
      cin >> lacet;

      if (i == 0) {
         premier = lacet;
      }

      // SUIVIE : l'auditeur prend le lacet de la ligne ; FIGEE : le premier lacet
      long long lacetAuditeur = premier;
      if (mode == "SUIVIE") {
         lacetAuditeur = lacet;
      }

      double g;
      double d;

      if (memePosition) {
         g = 1.0;
         d = 1.0;
      }
      else {
         // Position de la source de gauche (-1) à droite (1) de la tête
         double angle = enRadians(static_cast<double>(lacetAuditeur));
         double c = (vx * cos(angle) - vz * sin(angle)) / dist;
         g = att * (1.0 - c) / 2.0;
         d = att * (1.0 + c) / 2.0;
      }

      // Le côté se décide sur les gains exacts, avant l'arrondi
      string cote = "INCERTAIN";
      if (d > 1.3 * g) {
         cote = "DROITE";
      }
      else if (g > 1.3 * d) {
         cote = "GAUCHE";
      }

      // Arrondi au millième le plus proche
      long long gMilli = llround(g * 1000.0);
      long long dMilli = llround(d * 1000.0);
      couples.insert(make_pair(gMilli, dMilli));

      cout << lacet << " " << gMilli / 1000.0 << " " << dMilli / 1000.0 << " " << cote << "\n";
   }

   cout << "DIFFERENTES " << couples.size() << "\n";

   return 0;
}
