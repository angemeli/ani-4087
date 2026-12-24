#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

struct Echantillon {
   long long t;
   long long x;
   long long l;
};

// Modulo positif en entier
long long modPosEntier(long long val, long long mod) {
   long long r = val % mod;
   if (r < 0) {
      r += mod;
   }
   return r;
}

// Modulo positif en flottant dans [0.0, 360.0)
double modPosAngle(double deg) {
   double r = fmod(deg, 360.0);
   if (r < 0.0) {
      r += 360.0;
   }
   return r;
}

// Arrondi au dixième le plus proche en conservant le signe
double arrondirDixieme(double val) {
   double scaled = val * 10.0;
   if (scaled >= 0.0) {
      return floor(scaled + 0.5) / 10.0;
   }
   return -floor(-scaled + 0.5) / 10.0;
}

int main() {
   int n;
   if (!(cin >> n)) {
      return 0;
   }

   vector<Echantillon> poses(n);
   for (int i = 0; i < n; i++) {
      cin >> poses[i].t >> poses[i].x >> poses[i].l;
   }

   int m;
   cin >> m;

   vector<long long> instants(m);
   for (int j = 0; j < m; j++) {
      cin >> instants[j];
   }

   cout << fixed << setprecision(1);

   if (m == 0) {
      cout << "SAUT_MAX BRUT 0.0 LISSE 0.0\n";
      return 0;
   }

   double sautBrutMax = 0.0;
   double sautLisseMax = 0.0;
   bool hasPrev = false;
   double prevXBrut = 0.0;
   double prevXLisse = 0.0;

   for (int j = 0; j < m; j++) {
      long long u = instants[j];

      // BRUT : dernier échantillon avec t <= u, sinon le premier
      Echantillon brut = poses[0];
      for (int i = 0; i < n; i++) {
         if (poses[i].t <= u) {
            brut = poses[i];
         }
         else {
            break;
         }
      }

      // LISSE : interpolation linéaire sur x et chemin le plus court sur l
      double xLisse = 0.0;
      double lLisse = 0.0;

      if (u <= poses[0].t) {
         xLisse = static_cast<double>(poses[0].x);
         lLisse = static_cast<double>(poses[0].l);
      }
      else if (u >= poses[n - 1].t) {
         xLisse = static_cast<double>(poses[n - 1].x);
         lLisse = static_cast<double>(poses[n - 1].l);
      }
      else {
         int idx = 0;
         for (int i = 0; i < n - 1; i++) {
            if (poses[i].t <= u && u < poses[i + 1].t) {
               idx = i;
               break;
            }
         }
         const Echantillon& a = poses[idx];
         const Echantillon& b = poses[idx + 1];
         double f = static_cast<double>(u - a.t) / static_cast<double>(b.t - a.t);
         xLisse = static_cast<double>(a.x) + f * static_cast<double>(b.x - a.x);

         long long e = modPosEntier(b.l - a.l + 540, 360) - 180;
         lLisse = modPosAngle(static_cast<double>(a.l) + f * static_cast<double>(e));
      }

      double xBrutDouble = static_cast<double>(brut.x);
      if (hasPrev) {
         double diffBrut = fabs(xBrutDouble - prevXBrut);
         double diffLisse = fabs(xLisse - prevXLisse);
         if (diffBrut > sautBrutMax) {
            sautBrutMax = diffBrut;
         }
         if (diffLisse > sautLisseMax) {
            sautLisseMax = diffLisse;
         }
      }
      prevXBrut = xBrutDouble;
      prevXLisse = xLisse;
      hasPrev = true;

      cout << u << " BRUT " << brut.x << " " << brut.l
           << " LISSE " << arrondirDixieme(xLisse) << " " << arrondirDixieme(lLisse) << "\n";
   }

   cout << "SAUT_MAX BRUT " << sautBrutMax << " LISSE " << sautLisseMax << "\n";

   return 0;
}
