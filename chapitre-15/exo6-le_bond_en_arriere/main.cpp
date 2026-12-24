#include <algorithm>
#include <iostream>

using namespace std;

int main() {
   int n;
   if (!(cin >> n)) {
      return 0;
   }

   if (n == 0) {
      cout << "BONDS SANS 0 AVEC 0\n";
      cout << "RECUL_MAX SANS 0 AVEC 0\n";
      cout << "DESORDRE 0 SUR 0\n";
      cout << "JETES 0\n";
      return 0;
   }

   bool hasMaxSeq = false;
   long long maxSeqRecu = 0;
   long long desordre = 0;

   bool hasSans = false;
   long long lastSeqSans = 0;
   long long lastXSans = 0;
   long long bondsSans = 0;
   long long reculMaxSans = 0;

   bool hasAvec = false;
   long long lastSeqAvec = 0;
   long long lastXAvec = 0;
   long long bondsAvec = 0;
   long long reculMaxAvec = 0;
   long long jetes = 0;

   for (int i = 1; i <= n; i++) {
      long long seq, x;
      cin >> seq >> x;

      // Désordre : numéro strictement inférieur au plus grand reçu avant ce paquet
      if (hasMaxSeq && seq < maxSeqRecu) {
         desordre++;
      }
      if (!hasMaxSeq || seq > maxSeqRecu) {
         maxSeqRecu = seq;
         hasMaxSeq = true;
      }

      // Récepteur SANS : applique chaque paquet
      if (hasSans) {
         if (seq < lastSeqSans) {
            bondsSans++;
         }
         long long recul = lastXSans - x;
         if (recul > reculMaxSans) {
            reculMaxSans = recul;
         }
      }
      lastSeqSans = seq;
      lastXSans = x;
      hasSans = true;

      // Récepteur AVEC : applique le premier, puis rejette si seq < lastSeqAvec
      if (!hasAvec || seq >= lastSeqAvec) {
         if (hasAvec) {
            if (seq < lastSeqAvec) {
               bondsAvec++;
            }
            long long recul = lastXAvec - x;
            if (recul > reculMaxAvec) {
               reculMaxAvec = recul;
            }
         }
         lastSeqAvec = seq;
         lastXAvec = x;
         hasAvec = true;
         cout << i << " " << seq << " SANS " << x << " AVEC " << x << "\n";
      }
      else {
         jetes++;
         cout << i << " " << seq << " SANS " << x << " AVEC JETE\n";
      }
   }

   cout << "BONDS SANS " << bondsSans << " AVEC " << bondsAvec << "\n";
   cout << "RECUL_MAX SANS " << reculMaxSans << " AVEC " << reculMaxAvec << "\n";
   cout << "DESORDRE " << desordre << " SUR " << n << "\n";
   cout << "JETES " << jetes << "\n";

   return 0;
}
