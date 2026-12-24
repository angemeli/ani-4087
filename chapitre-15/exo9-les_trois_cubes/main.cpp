#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct CouleurIdentifiant {
   long long id;
   string couleur;
};

int normaliserQuart(long long k) {
   int r = static_cast<int>(k % 4);
   if (r < 0) {
      r += 4;
   }
   return r;
}

void repereTete(int k, long long& fx, long long& fz, long long& rx, long long& rz) {
   if (k == 0) {
      fx = 0;
      fz = -1;
      rx = 1;
      rz = 0;
   }
   else if (k == 1) {
      fx = -1;
      fz = 0;
      rx = 0;
      rz = -1;
   }
   else if (k == 2) {
      fx = 0;
      fz = 1;
      rx = -1;
      rz = 0;
   }
   else {
      fx = 1;
      fz = 0;
      rx = 0;
      rz = 1;
   }
}

string trouverOuAttribuerCouleur(long long id, const vector<string>& palette, vector<CouleurIdentifiant>& table) {
   for (size_t i = 0; i < table.size(); i++) {
      if (table[i].id == id) {
         return table[i].couleur;
      }
   }
   string couleur = palette[table.size() % palette.size()];
   table.push_back({id, couleur});
   return couleur;
}

int main() {
   long long monId;
   string mode;
   if (!(cin >> monId >> mode)) {
      return 0;
   }

   long long ex, ey, ez;
   cin >> ex >> ey >> ez;

   int cCount;
   cin >> cCount;
   vector<string> palette(cCount);
   for (int i = 0; i < cCount; i++) {
      cin >> palette[i];
   }

   int n;
   cin >> n;

   vector<CouleurIdentifiant> tableCouleurs;
   long long dessines = 0;
   bool ecranUni = false;

   for (int i = 0; i < n; i++) {
      long long id, hx, hy, hz, k;
      cin >> id >> hx >> hy >> hz >> k;

      if (mode == "FILTRE" && id == monId) {
         cout << id << " SOI IGNORE\n";
         continue;
      }

      string couleur = trouverOuAttribuerCouleur(id, palette, tableCouleurs);

      int kNorm = normaliserQuart(k);
      long long fx, fz, rx, rz;
      repereTete(kNorm, fx, fz, rx, rz);

      long long regX = hx + 100 * fx;
      long long regY = hy;
      long long regZ = hz + 100 * fz;

      long long vx = ex - hx;
      long long vy = ey - hy;
      long long vz = ez - hz;

      long long g = vx * rx + vz * rz;
      long long f = vx * fx + vz * fz;

      if (llabs(g) < 90 && llabs(vy) < 110 && llabs(f) < 100) {
         ecranUni = true;
      }

      dessines++;
      cout << id << " COULEUR " << couleur
           << " REGARD " << regX << " " << regY << " " << regZ << "\n";
   }

   cout << "DESSINES " << dessines << " CUBES " << (3 * dessines) << "\n";
   cout << (ecranUni ? "ECRAN UNI" : "ECRAN NORMAL") << "\n";

   return 0;
}
