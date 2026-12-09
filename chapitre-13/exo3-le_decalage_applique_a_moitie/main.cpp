#include <iostream>
#include <string>

using namespace std;

int main() {
   int n;
   cin >> n;

   // Le décalage de monde est la somme des pas : la hauteur n'en reçoit jamais
   long long ox = 0;
   long long oz = 0;

   for (int i = 0; i < n; i++) {
      long long dx, dz;
      cin >> dx >> dz;
      ox += dx;
      oz += dz;
   }

   // Position suivie de la tête
   long long tx, ty, tz;
   cin >> tx >> ty >> tz;

   int m;
   cin >> m;

   cout << "DECALAGE " << ox << " " << oz << "\n";

   // Aucun objet : le décalage suffit
   if (m == 0) {
      cout << "AUCUN OBJET\n";
      return 0;
   }

   // La caméra est décalée de la même façon dans les deux versions
   long long cx = tx + ox;
   long long cy = ty;
   long long cz = tz + oz;

   string decroches;

   for (int i = 0; i < m; i++) {
      string nom, type;
      long long x, y, z;
      cin >> nom >> type >> x >> y >> z;

      // Version juste : ce qui est suivi reçoit le décalage, le décor non
      long long jx = x;
      long long jy = y;
      long long jz = z;

      if (type == "S") {
         jx += ox;
         jz += oz;
      }

      // Ce que voit l'utilisateur : la position de l'objet moins celle de la caméra
      long long vjx = jx - cx;
      long long vjy = jy - cy;
      long long vjz = jz - cz;

      // Version à moitié : l'objet reste à sa position suivie
      long long vmx = x - cx;
      long long vmy = y - cy;
      long long vmz = z - cz;

      cout << nom << " JUSTE " << vjx << " " << vjy << " " << vjz
           << " MOITIE " << vmx << " " << vmy << " " << vmz << "\n";

      // Un objet est décroché quand ses deux versions diffèrent
      if (vjx != vmx || vjy != vmy || vjz != vmz) {
         decroches += " " + nom;
      }
   }

   if (decroches.empty()) {
      cout << "DECROCHES AUCUN\n";
   }
   else {
      cout << "DECROCHES" << decroches << "\n";
   }

   return 0;
}
