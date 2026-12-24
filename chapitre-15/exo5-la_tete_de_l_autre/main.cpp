#include <cmath>
#include <iostream>
#include <string>

using namespace std;

struct Vec3 {
   double x;
   double y;
   double z;
};

struct Quat {
   double x;
   double y;
   double z;
   double w;
};

static const double PI_VAL = 3.14159265358979323846;

Vec3 produitVectoriel(Vec3 p, Vec3 q) {
   return {
      p.y * q.z - p.z * q.y,
      p.z * q.x - p.x * q.z,
      p.x * q.y - p.y * q.x
   };
}

Vec3 tournerVecteur(Vec3 v, Quat q) {
   Vec3 u = {q.x, q.y, q.z};
   Vec3 c1 = produitVectoriel(u, v);
   Vec3 c2 = produitVectoriel(u, c1);
   return {
      v.x + 2.0 * q.w * c1.x + 2.0 * c2.x,
      v.y + 2.0 * q.w * c1.y + 2.0 * c2.y,
      v.z + 2.0 * q.w * c1.z + 2.0 * c2.z
   };
}

long long arrondirMilliemes(double val) {
   double scaled = val * 1000.0;
   if (scaled >= 0.0) {
      return static_cast<long long>(floor(scaled + 0.5));
   }
   return -static_cast<long long>(floor(-scaled + 0.5));
}

int main() {
   string mode;
   if (!(cin >> mode)) {
      return 0;
   }

   int n;
   cin >> n;

   if (n == 0) {
      cout << "ERREURS 0 SUR 0\n";
      return 0;
   }

   Vec3 avantRepos = {0.0, 0.0, -1.0};
   Vec3 hautRepos = {0.0, 1.0, 0.0};
   int erreurs = 0;

   for (int i = 1; i <= n; i++) {
      double aDeg, bDeg;
      cin >> aDeg >> bDeg;

      double ha = (aDeg * PI_VAL / 180.0) * 0.5;
      double hb = (bDeg * PI_VAL / 180.0) * 0.5;

      Quat qEnvoye = {
         cos(ha) * sin(hb),
         sin(ha) * cos(hb),
         -sin(ha) * sin(hb),
         cos(ha) * cos(hb)
      };

      Quat qRelu = qEnvoye;
      if (mode == "WXYZ") {
         // Flux reçu dans l'ordre (x, y, z, w) relu comme (w, x, y, z)
         qRelu = {qEnvoye.y, qEnvoye.z, qEnvoye.w, qEnvoye.x};
      }

      Vec3 avE = tournerVecteur(avantRepos, qEnvoye);
      Vec3 haE = tournerVecteur(hautRepos, qEnvoye);
      Vec3 avR = tournerVecteur(avantRepos, qRelu);
      Vec3 haR = tournerVecteur(hautRepos, qRelu);

      long long eax = arrondirMilliemes(avE.x);
      long long eay = arrondirMilliemes(avE.y);
      long long eaz = arrondirMilliemes(avE.z);
      long long ehx = arrondirMilliemes(haE.x);
      long long ehy = arrondirMilliemes(haE.y);
      long long ehz = arrondirMilliemes(haE.z);

      long long rax = arrondirMilliemes(avR.x);
      long long ray = arrondirMilliemes(avR.y);
      long long raz = arrondirMilliemes(avR.z);
      long long rhx = arrondirMilliemes(haR.x);
      long long rhy = arrondirMilliemes(haR.y);
      long long rhz = arrondirMilliemes(haR.z);

      bool avantEgaux = (eax == rax && eay == ray && eaz == raz);
      bool hautEgaux = (ehx == rhx && ehy == rhy && ehz == rhz);

      string verdict;
      if (avantEgaux && hautEgaux) {
         verdict = "JUSTE";
      }
      else if (!avantEgaux) {
         verdict = "FAUX";
         erreurs++;
      }
      else {
         verdict = "RENVERSE";
         erreurs++;
      }

      cout << i << " ENVOYE " << eax << " " << eay << " " << eaz << " "
           << ehx << " " << ehy << " " << ehz << "\n";
      cout << i << " RECU " << rax << " " << ray << " " << raz << " "
           << rhx << " " << rhy << " " << rhz << " " << verdict << "\n";
   }

   cout << "ERREURS " << erreurs << " SUR " << n << "\n";

   return 0;
}
