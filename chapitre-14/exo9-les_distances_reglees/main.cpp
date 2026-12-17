#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct ConfigAudio {
   string modele;
   long long minDist;
   long long maxDist;
   long long rCentesimes;
};

// Ramène une valeur flottante dans l'intervalle [0.0, 1.0]
double bornerZeroUn(double valeur) {
   if (valeur < 0.0) {
      return 0.0;
   }
   if (valeur > 1.0) {
      return 1.0;
   }
   return valeur;
}

// Calcule le gain brut (avant arrondi au millième) pour une configuration et une distance
double calculerGainBrut(const ConfigAudio& cfg, long long dist) {
   double c = static_cast<double>(cfg.rCentesimes) / 100.0;
   double d = static_cast<double>(dist);
   double dMin = static_cast<double>(cfg.minDist);
   double dMax = static_cast<double>(cfg.maxDist);

   if (cfg.modele == "INVERSE") {
      if (d < dMin) {
         return 1.0;
      }
      if (d > dMax) {
         return 0.0;
      }
      return dMin / (dMin + c * (d - dMin));
   }

   if (cfg.modele == "LINEAIRE") {
      double brut = 1.0 - (c * (d - dMin)) / (dMax - dMin);
      return bornerZeroUn(brut);
   }

   if (cfg.modele == "EXPONENTIEL") {
      if (d < dMin) {
         return 1.0;
      }
      double brut = pow(d / dMin, -c);
      return bornerZeroUn(brut);
   }

   // Modèle "AUCUN"
   return 1.0;
}

int main() {
   int k;
   if (!(cin >> k)) {
      return 0;
   }

   vector<ConfigAudio> configs(k);
   for (int i = 0; i < k; i++) {
      cin >> configs[i].modele >> configs[i].minDist 
         >> configs[i].maxDist >> configs[i].rCentesimes;
   }

   int n;
   cin >> n;

   vector<long long> distances(n);
   for (int j = 0; j < n; j++) {
      cin >> distances[j];
   }

   cout << fixed << setprecision(3);

   for (int i = 0; i < k; i++) {
      int idx = i + 1;
      if (n == 0) {
         cout << idx << " ECART 0.000\n";
         continue;
      }

      double minArrondi = 2.0;
      double maxArrondi = -1.0;

      for (int j = 0; j < n; j++) {
         long long dist = distances[j];
         double brut = calculerGainBrut(configs[i], dist);
         double arrondi = round(brut * 1000.0) / 1000.0;

         if (arrondi < minArrondi) {
            minArrondi = arrondi;
         }
         if (arrondi > maxArrondi) {
            maxArrondi = arrondi;
         }

         cout << idx << " " << dist << " " << arrondi << "\n";
      }

      double ecart = maxArrondi - minArrondi;
      cout << idx << " ECART " << ecart << "\n";
   }

   return 0;
}
