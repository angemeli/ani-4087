#include <cstdlib>
#include <iostream>

using namespace std;

// Calcule le pas de rotation à partir de l'écart angulaire courant
long long calculerPas(long long ecart) {
   if (ecart == 0) {
      return 0;
   }
   long long pas = ecart / 2;
   if (pas == 0) {
      pas = (ecart > 0) ? 1 : -1;
   }
   return pas;
}

int main() {
   long long a, tol, k;
   if (!(cin >> a >> tol >> k)) {
      return 0;
   }

   long long lacetM = 0;
   long long ecartM = a;
   long long luM = -1;

   long long lacetT = 0;
   long long ecartT = a;
   long long luT = -1;

   for (long long t = 0; t <= k; t++) {
      if (t > 0) {
         long long pasM = calculerPas(ecartM);
         lacetM += pasM;
         ecartM = a - lacetM;

         long long pasT = calculerPas(ecartT);
         lacetT += pasT;
         ecartT = a;
      }

      if (luM == -1 && llabs(ecartM) <= tol) {
         luM = t;
      }
      if (luT == -1 && llabs(ecartT) <= tol) {
         luT = t;
      }

      cout << t << " " << lacetM << " " << ecartM << " "
           << lacetT << " " << ecartT << "\n";
   }

   if (luM != -1) {
      cout << "MONDE LU " << luM << "\n";
   }
   else {
      cout << "MONDE JAMAIS\n";
   }

   if (luT != -1) {
      cout << "TETE LU " << luT << "\n";
   }
   else {
      cout << "TETE JAMAIS\n";
   }

   return 0;
}
