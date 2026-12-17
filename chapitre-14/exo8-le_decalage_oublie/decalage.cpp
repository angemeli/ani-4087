#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>

using namespace std;

// Ramène un lacet exprimé en quarts de tour dans {0, 1, 2, 3}
int normaliserQuart(long long k) {
   int r = static_cast<int>(k % 4);
   if (r < 0) {
      r += 4;
   }
   return r;
}

// Retourne le vecteur droite (rx, rz) de la tête pour un lacet k dans {0..3}
void droiteTete(int k, long long& rx, long long& rz) {
   if (k == 0) {
      rx = 1; rz = 0;
   }
   else if (k == 1) {
      rx = 0; rz = -1;
   }
   else if (k == 2) {
      rx = -1; rz = 0;
   }
   else {
      rx = 0; rz = 1;
   }
}

// Détermine le côté ("DROITE", "GAUCHE" ou "AXE") à partir du produit scalaire R
string determinerCote(long long r) {
   if (r > 0) {
      return "DROITE";
   }
   if (r < 0) {
      return "GAUCHE";
   }
   return "AXE";
}

// Calcule la racine carrée entière arrondie vers le bas d'un carré positif ou nul
long long racineEntiere(long long carre) {
   if (carre <= 0) {
      return 0;
   }
   long long r = static_cast<long long>(sqrt(static_cast<double>(carre)));
   while ((r + 1) * (r + 1) <= carre) {
      r++;
   }
   while (r * r > carre) {
      r--;
   }
   return r;
}

int main() {
   long long sx, sz;
   if (!(cin >> sx >> sz)) {
      return 0;
   }

   int n;
   cin >> n;

   long long decX = 0;
   long long decZ = 0;
   long long ecartMax = 0;

   for (int t = 1; t <= n; t++) {
      long long hx, hz, k, mx, mz;
      cin >> hx >> hz >> k >> mx >> mz;

      // Ajout du déplacement au décalage de monde avant tout calcul
      decX += mx;
      decZ += mz;

      int kNorm = normaliserQuart(k);
      long long rx, rz;
      droiteTete(kNorm, rx, rz);

      // Auditeur AVEC : position de la tête + décalage de monde
      long long audAvecX = hx + decX;
      long long audAvecZ = hz + decZ;
      long long avx = sx - audAvecX;
      long long avz = sz - audAvecZ;
      long long distAvec = racineEntiere(avx * avx + avz * avz);
      string coteAvec = determinerCote(avx * rx + avz * rz);

      // Auditeur SANS : position de la tête seule (décalage oublié)
      long long audSansX = hx;
      long long audSansZ = hz;
      long long svx = sx - audSansX;
      long long svz = sz - audSansZ;
      long long distSans = racineEntiere(svx * svx + svz * svz);
      string coteSans = determinerCote(svx * rx + svz * rz);

      long long ecart = llabs(distAvec - distSans);
      if (ecart > ecartMax) {
         ecartMax = ecart;
      }

      cout << t << " AVEC " << distAvec << " " << coteAvec
           << " SANS " << distSans << " " << coteSans << "\n";
   }

   cout << "ECART_MAX " << ecartMax << "\n";

   return 0;
}
