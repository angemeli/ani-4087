#include <cmath>
#include <iomanip>
#include <iostream>

using namespace std;

int main() {
   double l, c;
   if (!(cin >> l >> c)) {
      return 0;
   }

   int n;
   cin >> n;

   if (n == 0) {
      cout << "LISIBLES 0 SUR 0\n";
      return 0;
   }

   const double pi = acos(-1.0);
   const double d = l / c;
   const double angleMinDeg = 20.0 / d;
   const double demiAngleMinRad = (angleMinDeg / 2.0) * (pi / 180.0);

   int lisibles = 0;

   cout << fixed << setprecision(1);

   for (int i = 0; i < n; i++) {
      long long h, dDist;
      cin >> h >> dDist;

      double hd = static_cast<double>(h);
      double dd = static_cast<double>(dDist);

      // Angle en degrés puis nombre de pixels couverts (non arrondi pour le verdict)
      double angleRad = 2.0 * atan(hd / (2.0 * dd));
      double angleDeg = angleRad * (180.0 / pi);
      double p = angleDeg * d;

      string verdict;
      if (p < 12.0) {
         verdict = "ILLISIBLE";
      }
      else if (p < 20.0) {
         verdict = "PENIBLE";
      }
      else {
         verdict = "LISIBLE";
         lisibles++;
      }

      // Hauteur minimale pour couvrir 20 pixels, arrondie à l'entier supérieur
      double mExact = 2.0 * dd * tan(demiAngleMinRad);
      long long m = static_cast<long long>(ceil(mExact));

      cout << h << " " << dDist << " " << p << " " << verdict << " " << m << "\n";
   }

   cout << "LISIBLES " << lisibles << " SUR " << n << "\n";

   return 0;
}
