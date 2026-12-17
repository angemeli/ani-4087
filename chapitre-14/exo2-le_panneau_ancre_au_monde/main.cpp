#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

int main() {
   double l, c;
   if (!(cin >> l >> c)) {
      return 0;
   }

   long long px, pz, nx, nz, h;
   cin >> px >> pz >> nx >> nz >> h;

   int pCount;
   cin >> pCount;

   if (pCount == 0) {
      cout << "LISIBLE 0 SUR 0\n";
      cout << "HAUTEUR_MIN AUCUNE\n";
      return 0;
   }

   const double pi = acos(-1.0);
   const double densite = l / c;
   const double angleMinDeg = 20.0 / densite;
   const double demiAngleMinRad = (angleMinDeg / 2.0) * (pi / 180.0);

   int nbLisibles = 0;
   bool aDistanceValide = false;
   double maxDistance = 0.0;

   for (int i = 1; i <= pCount; i++) {
      long long x, z;
      cin >> x >> z;

      long long vx = x - px;
      long long vz = z - pz;
      long long dot = vx * nx + vz * nz;

      // Derrière le panneau ou dans son plan
      if (dot <= 0) {
         cout << i << " DOS\n";
         continue;
      }

      long long distCarre = vx * vx + vz * vz;
      double d = sqrt(static_cast<double>(distCarre));
      long long dArrondi = static_cast<long long>(llround(d));

      // Moins de 500 mm (carré < 250000)
      if (distCarre < 250000LL) {
         cout << i << " " << dArrondi << " TROP_PRES\n";
         continue;
      }

      double angleRad = 2.0 * atan(static_cast<double>(h) / (2.0 * d));
      double angleDeg = angleRad * (180.0 / pi);
      double pixels = angleDeg * densite;

      string verdict;
      if (pixels < 12.0) {
         verdict = "ILLISIBLE";
      }
      else if (pixels < 20.0) {
         verdict = "PENIBLE";
      }
      else {
         verdict = "LISIBLE";
         nbLisibles++;
      }

      if (!aDistanceValide || d > maxDistance) {
         maxDistance = d;
         aDistanceValide = true;
      }

      cout << i << " " << dArrondi << " "
           << fixed << setprecision(1) << pixels << " "
           << verdict << "\n";
   }

   cout << "LISIBLE " << nbLisibles << " SUR " << pCount << "\n";

   if (!aDistanceValide) {
      cout << "HAUTEUR_MIN AUCUNE\n";
   }
   else {
      double mExact = 2.0 * maxDistance * tan(demiAngleMinRad);
      long long hMin = static_cast<long long>(ceil(mExact));
      cout << "HAUTEUR_MIN " << hMin << "\n";
   }

   return 0;
}
