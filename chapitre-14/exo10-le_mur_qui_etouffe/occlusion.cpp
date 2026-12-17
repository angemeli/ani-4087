#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <vector>

using namespace std;

struct Segment {
   long long x1;
   long long z1;
   long long x2;
   long long z2;
};

// Produit vectoriel (b - a) x (c - a) en 2D (axes x et z)
long long orientation(long long ax, long long az,
                      long long bx, long long bz,
                      long long cx, long long cz) {
   return (bx - ax) * (cz - az) - (bz - az) * (cx - ax);
}

// Vérifie si le point p (colinéaire avec [a, b]) appartient au segment fermé [a, b]
bool surSegment(long long ax, long long az,
                long long bx, long long bz,
                long long px, long long pz) {
   return px >= min(ax, bx) && px <= max(ax, bx) &&
          pz >= min(az, bz) && pz <= max(az, bz);
}

// Teste si deux segments [a, b] et [c, d] se coupent ou se touchent (bouts compris)
bool segmentsSeCroisent(long long ax, long long az,
                         long long bx, long long bz,
                         long long cx, long long cz,
                         long long dx, long long dz) {
   long long o1 = orientation(ax, az, bx, bz, cx, cz);
   long long o2 = orientation(ax, az, bx, bz, dx, dz);
   long long o3 = orientation(cx, cz, dx, dz, ax, az);
   long long o4 = orientation(cx, cz, dx, dz, bx, bz);

   // Croisement strict en croix
   if (((o1 > 0 && o2 < 0) || (o1 < 0 && o2 > 0)) &&
       ((o3 > 0 && o4 < 0) || (o3 < 0 && o4 > 0))) {
      return true;
   }

   // Cas colinéaires / extrémités touchées
   if (o1 == 0 && surSegment(ax, az, bx, bz, cx, cz)) {
      return true;
   }
   if (o2 == 0 && surSegment(ax, az, bx, bz, dx, dz)) {
      return true;
   }
   if (o3 == 0 && surSegment(cx, cz, dx, dz, ax, az)) {
      return true;
   }
   if (o4 == 0 && surSegment(cx, cz, dx, dz, bx, bz)) {
      return true;
   }

   return false;
}

// Retourne 1 si le segment (lx, lz) -> (tx, tz) est bloqué par au moins un mur, sinon 0
int rayonBloque(long long lx, long long lz,
                long long tx, long long tz,
                const vector<Segment>& murs) {
   for (size_t w = 0; w < murs.size(); w++) {
      if (segmentsSeCroisent(lx, lz, tx, tz,
                             murs[w].x1, murs[w].z1,
                             murs[w].x2, murs[w].z2)) {
         return 1;
      }
   }
   return 0;
}

int main() {
   long long e, sx, sz;
   if (!(cin >> e >> sx >> sz)) {
      return 0;
   }

   int wCount;
   cin >> wCount;
   vector<Segment> murs(wCount);
   for (int w = 0; w < wCount; w++) {
      cin >> murs[w].x1 >> murs[w].z1 >> murs[w].x2 >> murs[w].z2;
   }

   int n;
   cin >> n;
   vector<pair<long long, long long>> auditeurs(n);
   for (int i = 0; i < n; i++) {
      cin >> auditeurs[i].first >> auditeurs[i].second;
   }

   long long s1Max = 0;
   long long s3Max = 0;
   bool hasPrev = false;
   long long prevV1 = 0;
   long long prevV3 = 0;

   for (int i = 0; i < n; i++) {
      long long lx = auditeurs[i].first;
      long long lz = auditeurs[i].second;

      int r1 = rayonBloque(lx, lz, sx, sz, murs);
      int r2 = rayonBloque(lx, lz, sx + e, sz, murs);
      int r3 = rayonBloque(lx, lz, sx, sz + e, murs);

      long long b1 = r1;
      long long b3 = static_cast<long long>(r1 + r2 + r3);

      long long v1 = 1000 - 700 * b1;
      long long c1 = 1000 - 900 * b1;

      long long v3 = static_cast<long long>(llround(1000.0 - (700.0 * static_cast<double>(b3)) / 3.0));
      long long c3 = 1000 - 300 * b3;

      if (hasPrev) {
         long long diff1 = llabs(v1 - prevV1);
         long long diff3 = llabs(v3 - prevV3);
         if (diff1 > s1Max) {
            s1Max = diff1;
         }
         if (diff3 > s3Max) {
            s3Max = diff3;
         }
      }
      prevV1 = v1;
      prevV3 = v3;
      hasPrev = true;

      cout << (i + 1) << " UN " << b1 << " " << v1 << " " << c1
           << " TROIS " << b3 << " " << v3 << " " << c3 << "\n";
   }

   cout << "SAUT_MAX UN " << s1Max << " TROIS " << s3Max << "\n";

   return 0;
}
