#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Message {
   long long arrivee;
   int ordre;
   long long id;
   string action;
};

int main() {
   int n;
   if (!(cin >> n)) {
      return 0;
   }

   vector<Message> messages;
   messages.reserve(n);

   for (int i = 0; i < n; i++) {
      long long t, id, lat;
      string action;
      cin >> t >> id >> action >> lat;
      messages.push_back({t + lat, i, id, action});
   }

   stable_sort(messages.begin(), messages.end(),
               [](const Message& a, const Message& b) {
                  return a.arrivee < b.arrivee;
               });

   long long proprietaire = 0;
   long long accordes = 0;
   long long refuses = 0;
   long long ignores = 0;

   for (size_t i = 0; i < messages.size(); i++) {
      const Message& msg = messages[i];
      string resultat;

      if (msg.action == "PRENDRE") {
         if (proprietaire == 0) {
            proprietaire = msg.id;
            accordes++;
            resultat = "ACCORDE";
         }
         else {
            refuses++;
            resultat = "REFUSE";
         }
      }
      else if (msg.action == "LACHER") {
         if (proprietaire == msg.id) {
            proprietaire = 0;
            resultat = "RENDU";
         }
         else {
            ignores++;
            resultat = "IGNORE";
         }
      }

      cout << msg.arrivee << " " << msg.id << " " << msg.action << " " << resultat << "\n";
   }

   cout << "ACCORDES " << accordes
        << " REFUSES " << refuses
        << " IGNORES " << ignores << "\n";
   cout << "PROPRIETAIRE " << proprietaire << "\n";

   return 0;
}
