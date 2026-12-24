#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Hote {
   string ip;
   string code;
   long long derniere;
};

int main() {
   long long delaiRetrait;
   if (!(cin >> delaiRetrait)) {
      return 0;
   }

   int n;
   cin >> n;

   vector<Hote> hotes;
   long long arrivees = 0;
   long long partis = 0;

   for (int i = 0; i < n; i++) {
      long long t;
      string type;
      cin >> t >> type;

      // 1. Retraits avant traitement de l'événement, dans l'ordre de la liste
      vector<Hote> restants;
      restants.reserve(hotes.size());
      for (size_t j = 0; j < hotes.size(); j++) {
         long long age = t - hotes[j].derniere;
         if (age > delaiRetrait) {
            cout << t << " PARTI " << hotes[j].ip << " " << hotes[j].code << "\n";
            partis++;
         }
         else {
            restants.push_back(hotes[j]);
         }
      }
      hotes.swap(restants);

      // 2. Traitement de l'événement courant
      if (type == "BALISE") {
         string ip, code;
         cin >> ip >> code;

         bool trouve = false;
         for (size_t j = 0; j < hotes.size(); j++) {
            if (hotes[j].ip == ip && hotes[j].code == code) {
               hotes[j].derniere = t;
               trouve = true;
               break;
            }
         }
         if (!trouve) {
            hotes.push_back({ip, code, t});
            arrivees++;
         }
      }
      else if (type == "LISTE") {
         if (hotes.empty()) {
            cout << t << " VIDE\n";
         }
         else {
            for (size_t j = 0; j < hotes.size(); j++) {
               long long age = t - hotes[j].derniere;
               cout << t << " HOTE " << hotes[j].ip << " " << hotes[j].code << " " << age << "\n";
            }
         }
      }
   }

   cout << "ARRIVEES " << arrivees << " PARTIS " << partis << "\n";

   return 0;
}
