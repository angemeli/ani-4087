#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>

using namespace std;

long long arrondirEntier(double val) {
   if (val >= 0.0) {
      return static_cast<long long>(floor(val + 0.5));
   }
   return -static_cast<long long>(floor(-val + 0.5));
}

int main() {
   long long b, d, w;
   if (!(cin >> b >> d >> w)) {
      return 0;
   }

   long long t1, x1, t2, x2;
   cin >> t1 >> x1 >> t2 >> x2;

   int m;
   cin >> m;

   double v = static_cast<double>(x2 - x1) / static_cast<double>(t2 - t1);

   long long dehorsSans = 0;
   long long dehorsAvec = 0;

   for (int i = 0; i < m; i++) {
      long long u;
      cin >> u;

      long long e = u - t2;

      long long xSans = arrondirEntier(static_cast<double>(x2) + v * static_cast<double>(e));
      const char* etatSans = (llabs(xSans) > w) ? "DEHORS" : "DEDANS";
      if (llabs(xSans) > w) {
         dehorsSans++;
      }

      if (e > d) {
         cout << u << " SANS " << xSans << " " << etatSans << " AVEC ABSENT\n";
      }
      else {
         long long eBorne = min(e, b);
         long long xAvec = arrondirEntier(static_cast<double>(x2) + v * static_cast<double>(eBorne));
         const char* etatAvec = (llabs(xAvec) > w) ? "DEHORS" : "DEDANS";
         if (llabs(xAvec) > w) {
            dehorsAvec++;
         }
         cout << u << " SANS " << xSans << " " << etatSans
              << " AVEC " << xAvec << " " << etatAvec << "\n";
      }
   }

   cout << "DEHORS SANS " << dehorsSans << " AVEC " << dehorsAvec << "\n";

   return 0;
}
