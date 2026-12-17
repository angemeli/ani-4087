#include <iostream>
#include <string>

using namespace std;

struct Vecteur {
   long long x;
   long long y;
   long long z;
};

// Produit scalaire de deux vecteurs, en entiers
long long produitScalaire(const Vecteur& a, const Vecteur& b) {
   return a.x * b.x + a.y * b.y + a.z * b.z;
}

// Produit vectoriel a x b, dans cet ordre
Vecteur produitVectoriel(const Vecteur& a, const Vecteur& b) {
   Vecteur r;
   r.x = a.y * b.z - a.z * b.y;
   r.y = a.z * b.x - a.x * b.z;
   r.z = a.x * b.y - a.y * b.x;
   return r;
}

// Vrai si les trois composantes sont nulles
bool estNul(const Vecteur& v) {
   return v.x == 0 && v.y == 0 && v.z == 0;
}

int main() {
   int n;
   cin >> n;

   // Aucun auditeur : une seule ligne
   if (n == 0) {
      cout << "INCOMPLETS 0 SUR 0\n";
      return 0;
   }

   int incomplets = 0;

   for (int i = 1; i <= n; i++) {
      // L'avant et le haut donnés à l'auditeur, puis la direction de la source
      Vecteur f, u, s;
      cin >> f.x >> f.y >> f.z >> u.x >> u.y >> u.z >> s.x >> s.y >> s.z;

      // La droite se déduit de l'avant et du haut : r = f x u
      Vecteur r = produitVectoriel(f, u);

      // Le côté : sans droite, la gauche et la droite se confondent
      string cote;
      if (estNul(r)) {
         cote = "SANS_DROITE";
      }
      else {
         long long dr = produitScalaire(s, r);
         if (dr > 0) {
            cote = "DROITE";
         }
         else if (dr < 0) {
            cote = "GAUCHE";
         }
         else {
            cote = "MILIEU";
         }
      }

      // La hauteur : sans haut donné, on ne peut pas la connaître
      string haut;
      if (estNul(u)) {
         haut = "INCONNU";
      }
      else {
         long long hu = produitScalaire(s, u);
         if (hu > 0) {
            haut = "DESSUS";
         }
         else if (hu < 0) {
            haut = "DESSOUS";
         }
         else {
            haut = "NIVEAU";
         }
      }

      // La profondeur, avec l'avant donné
      string avant;
      long long fa = produitScalaire(s, f);
      if (fa > 0) {
         avant = "DEVANT";
      }
      else if (fa < 0) {
         avant = "DERRIERE";
      }
      else {
         avant = "TRAVERS";
      }

      // Un auditeur est incomplet une seule fois, même s'il lui manque les deux
      if (estNul(r) || estNul(u)) {
         incomplets++;
      }

      cout << i << " " << cote << " " << haut << " " << avant << "\n";
   }

   cout << "INCOMPLETS " << incomplets << " SUR " << n << "\n";

   return 0;
}
