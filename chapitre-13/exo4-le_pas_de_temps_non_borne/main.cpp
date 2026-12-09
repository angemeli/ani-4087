#include <iostream>

using namespace std;

// Valeur absolue d'un entier 64 bits
long long abs64(long long val) {
   return (val < 0) ? -val : val;
}

int main() {
   long long v, b, d;
   cin >> v >> b >> d;

   long long t0;
   int n;
   cin >> t0 >> n;

   // Aucune image : une seule ligne
   if (n == 0) {
      cout << "AUCUNE IMAGE\n";
      return 0;
   }

   long long tPrecedent = t0;

   long long distSans = 0;
   long long maxSautSans = 0;
   int imageSautSans = 0;

   long long distAvec = 0;
   long long maxSautAvec = 0;
   int imageSautAvec = 0;

   long long remplaces = 0;

   for (int i = 1; i <= n; i++) {
      long long t;
      int p;
      cin >> t >> p;

      long long pas = t - tPrecedent;
      tPrecedent = t;

      long long push = static_cast<long long>(p);

      // Version sans borne
      long long depSans = v * pas * push;
      distSans += depSans;

      long long absSans = abs64(depSans);
      if (absSans > maxSautSans) {
         maxSautSans = absSans;
         imageSautSans = i;
      }

      // Version avec borne : un pas négatif ou strictement supérieur à B est remplacé par D
      long long pasBorne = pas;
      if (pas < 0 || pas > b) {
         pasBorne = d;
         remplaces++;
      }

      long long depAvec = v * pasBorne * push;
      distAvec += depAvec;

      long long absAvec = abs64(depAvec);
      if (absAvec > maxSautAvec) {
         maxSautAvec = absAvec;
         imageSautAvec = i;
      }
   }

   cout << "SANS_BORNE DISTANCE " << distSans << " SAUT " << maxSautSans << " IMAGE ";
   if (maxSautSans == 0) {
      cout << "AUCUNE\n";
   }
   else {
      cout << imageSautSans << "\n";
   }

   cout << "AVEC_BORNE DISTANCE " << distAvec << " SAUT " << maxSautAvec << " IMAGE ";
   if (maxSautAvec == 0) {
      cout << "AUCUNE\n";
   }
   else {
      cout << imageSautAvec << "\n";
   }

   cout << "REMPLACES " << remplaces << "\n";

   return 0;
}
