#include <iostream>

using namespace std;

int main() {
   long long l;
   cin >> l;

   long long px, pz;
   cin >> px >> pz;

   int n;
   cin >> n;

   // Avant la première image, la gâchette est lâchée
   bool gachettePrecedente = false;
   bool viseeValide = false;
   long long cibleX = 0;
   long long cibleZ = 0;
   long long sauts = 0;

   for (int i = 1; i <= n; i++) {
      int g;
      long long ox, oy, oz, dx, dy, dz;
      cin >> g >> ox >> oy >> oz >> dx >> dy >> dz;

      if (g == 1) {
         // On vise : le rayon doit descendre (dy < 0) et toucher le sol dans [-L, L]
         if (dy >= 0) {
            viseeValide = false;
            cout << i << " VISE HORS\n";
         }

         else {
            long long descente = -dy;
            long long x = ox + (dx * oy) / descente;
            long long z = oz + (dz * oy) / descente;

            if (x >= -l && x <= l && z >= -l && z <= l) {
               viseeValide = true;
               cibleX = x;
               cibleZ = z;
               cout << i << " VISE " << x << " " << z << "\n";
            }

            else {
               viseeValide = false;
               cout << i << " VISE HORS\n";
            }
         }
         gachettePrecedente = true;
      }

      else {
         // Relâchement si la gâchette était tenue à l'image précédente
         if (gachettePrecedente) {
            if (viseeValide) {
               px = cibleX;
               pz = cibleZ;
               sauts++;
               cout << i << " SAUT " << px << " " << pz << "\n";
            }

            else {
               cout << i << " ANNULE\n";
            }
         }
         gachettePrecedente = false;
      }
   }

   cout << "POSITION " << px << " " << pz << "\n";
   cout << "SAUTS " << sauts << "\n";

   return 0;
}
