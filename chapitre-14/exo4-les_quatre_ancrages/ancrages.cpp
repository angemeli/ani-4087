#include <cstdlib>
#include <iostream>
#include <string>
#include <utility>

using namespace std;

// Ramène un lacet exprimé en quarts de tour dans {0, 1, 2, 3}
int normaliserQuart(long long k) {
   int r = static_cast<int>(k % 4);
   if (r < 0) {
      r += 4;
   }
   return r;
}

// Tourne un décalage local (a, b) de k quarts de tour (k dans 0..3)
pair<long long, long long> tournerQuarts(long long a, long long b, int k) {
   if (k == 0) {
      return {a, b};
   }
   if (k == 1) {
      return {b, -a};
   }
   if (k == 2) {
      return {-a, -b};
   }
   return {-b, a};
}

// Retourne l'avant (fx, fz) et la droite (rx, rz) de la tête pour un lacet k (0..3)
void repereTete(int k, long long& fx, long long& fz, long long& rx, long long& rz) {
   if (k == 0) {
      fx = 0; fz = -1;
      rx = 1; rz = 0;
   }
   else if (k == 1) {
      fx = -1; fz = 0;
      rx = 0; rz = -1;
   }
   else if (k == 2) {
      fx = 0; fz = 1;
      rx = -1; rz = 0;
   }
   else {
      fx = 1; fz = 0;
      rx = 0; rz = 1;
   }
}

int main() {
   long long mx, mz, bx, bz, tx, tz, ax, az;
   if (!(cin >> mx >> mz >> bx >> bz >> tx >> tz >> ax >> az)) {
      return 0;
   }

   int n;
   cin >> n;

   long long vuMonde = 0, vuCorps = 0, vuMain = 0, vuTete = 0;

   for (int t = 1; t <= n; t++) {
      long long hx, hz, hk, px, pz, pk;
      cin >> hx >> hz >> hk >> px >> pz >> pk;

      int kTete = normaliserQuart(hk);
      int kMain = normaliserQuart(pk);

      long long fx, fz, rx, rz;
      repereTete(kTete, fx, fz, rx, rz);

      pair<long long, long long> decTete = tournerQuarts(tx, tz, kTete);
      pair<long long, long long> decMain = tournerQuarts(ax, az, kMain);

      struct AncragePos {
         string nom;
         long long x;
         long long z;
         long long* compteur;
      };

      AncragePos ancrages[4] = {
         {"MONDE", mx, mz, &vuMonde},
         {"CORPS", hx + bx, hz + bz, &vuCorps},
         {"MAIN", px + decMain.first, pz + decMain.second, &vuMain},
         {"TETE", hx + decTete.first, hz + decTete.second, &vuTete}
      };

      for (int i = 0; i < 4; i++) {
         long long vx = ancrages[i].x - hx;
         long long vz = ancrages[i].z - hz;
         long long fVal = vx * fx + vz * fz;
         long long gVal = vx * rx + vz * rz;

         bool estVu = (fVal > 0 && llabs(gVal) <= fVal);
         if (estVu) {
            (*ancrages[i].compteur)++;
         }

         cout << t << " " << ancrages[i].nom << " "
              << ancrages[i].x << " " << ancrages[i].z << " "
              << (estVu ? "VU" : "HORS") << "\n";
      }
   }

   cout << "VU MONDE " << vuMonde
        << " CORPS " << vuCorps
        << " MAIN " << vuMain
        << " TETE " << vuTete << "\n";

   return 0;
}
