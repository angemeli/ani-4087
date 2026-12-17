#include <iostream>

using namespace std;

int main() {
   // Le panneau : centre, plan z = zp, largeur et hauteur en millimètres
   long long cx, cy, zp, w, h;
   cin >> cx >> cy >> zp >> w >> h;

   // L'image de l'interface, en pixels
   long long px, py;
   cin >> px >> py;

   int r;
   cin >> r;

   // Bords du panneau : W / 2 et H / 2 peuvent ne pas être entiers
   double gauche = static_cast<double>(cx) - static_cast<double>(w) / 2.0;
   double haut = static_cast<double>(cy) + static_cast<double>(h) / 2.0;

   int touches = 0;

   for (int i = 1; i <= r; i++) {
      long long ox, oy, oz, dx, dy, dz;
      cin >> ox >> oy >> oz >> dx >> dy >> dz;

      // Les trois refus, dans l'ordre, avant tout calcul
      if (oz <= zp) {
         cout << i << " DOS\n";
      }
      else if (dz == 0) {
         cout << i << " PARALLELE\n";
      }
      else if (dz > 0) {
         cout << i << " OPPOSE\n";
      }
      else {
         // Point où le rayon touche le plan, en nombres à virgule
         double t = static_cast<double>(zp - oz) / static_cast<double>(dz);
         double x = static_cast<double>(ox) + t * static_cast<double>(dx);
         double y = static_cast<double>(oy) + t * static_cast<double>(dy);

         // u va de 0 (bord gauche) à 1 (bord droit), v de 0 (haut) à 1 (bas)
         double u = (x - gauche) / static_cast<double>(w);
         double v = (haut - y) / static_cast<double>(h);

         // Le bord droit et le bord bas sont exclus
         if (u < 0.0 || u >= 1.0 || v < 0.0 || v >= 1.0) {
            cout << i << " HORS\n";
         }
         else {
            long long col = static_cast<long long>(u * static_cast<double>(px));
            long long lig = static_cast<long long>(v * static_cast<double>(py));
            cout << i << " PIXEL " << col << " " << lig << "\n";
            touches++;
         }
      }
   }

   cout << "TOUCHES " << touches << " SUR " << r << "\n";

   return 0;
}
