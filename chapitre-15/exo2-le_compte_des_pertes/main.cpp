#include <iostream>
#include <set>
#include <string>

using namespace std;

// Écrit un nombre de centièmes de pour cent avec toujours deux chiffres après le point
string formaterTaux(long long centiemes) {
   long long reste = centiemes % 100;
   string texte = to_string(centiemes / 100) + ".";
   if (reste < 10) {
      texte += "0";
   }
   texte += to_string(reste);
   return texte;
}

int main() {
   long long intervalle, borne;
   int n;
   cin >> intervalle >> borne >> n;

   // Chaque numéro n'est compté qu'une fois, et l'ordre d'arrivée est ignoré
   set<long long> numeros;
   for (int i = 0; i < n; i++) {
      long long numero;
      cin >> numero;
      numeros.insert(numero);
   }

   // Aucun paquet : toutes les valeurs valent 0
   if (numeros.empty()) {
      cout << "RECUS 0\n";
      cout << "DOUBLONS 0\n";
      cout << "ATTENDUS 0\n";
      cout << "PERDUS 0\n";
      cout << "TAUX 0.00\n";
      cout << "RAFALE 0\n";
      cout << "SILENCE 0\n";
      cout << "VERDICT FLUIDE\n";
      return 0;
   }

   long long recus = static_cast<long long>(numeros.size());
   long long doublons = n - recus;

   // Numéros attendus entre le plus petit et le plus grand reçu, et numéros absents
   long long attendus = *numeros.rbegin() - *numeros.begin() + 1;
   long long perdus = attendus - recus;

   // Taux en centièmes de pour cent, arrondi au plus proche (moitié vers le haut), en entiers
   long long centiemes = (perdus * 20000 + attendus) / (2 * attendus);

   // Plus longue suite de numéros absents qui se suivent
   long long rafale = 0;
   long long precedent = *numeros.begin();
   for (long long numero : numeros) {
      long long trou = numero - precedent - 1;
      if (trou > rafale) {
         rafale = trou;
      }
      precedent = numero;
   }

   // Plus long temps entre deux paquets reçus qui se suivent dans la numérotation
   long long silence = (rafale + 1) * intervalle;

   cout << "RECUS " << recus << "\n";
   cout << "DOUBLONS " << doublons << "\n";
   cout << "ATTENDUS " << attendus << "\n";
   cout << "PERDUS " << perdus << "\n";
   cout << "TAUX " << formaterTaux(centiemes) << "\n";
   cout << "RAFALE " << rafale << "\n";
   cout << "SILENCE " << silence << "\n";

   // Un silence égal à la borne ne fige pas encore la tête
   if (silence > borne) {
      cout << "VERDICT FIGE\n";
   }
   else {
      cout << "VERDICT FLUIDE\n";
   }

   return 0;
}
