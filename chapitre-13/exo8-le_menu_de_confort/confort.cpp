#include <iostream>
#include <string>

using namespace std;

// Vérifie qu'une chaîne non vide ne contient que des chiffres '0'..'9'
bool estEntierPositif(const string& texte) {
   if (texte.empty()) {
      return false;
   }
   for (char ch : texte) {
      if (ch < '0' || ch > '9') {
         return false;
      }
   }
   return true;
}

// Convertit une chaîne de chiffres en entier borné à 1000000 pour éviter tout débordement
long long parseBorne(const string& texte) {
   long long val = 0;
   for (char ch : texte) {
      val = val * 10 + (ch - '0');
      if (val > 1000000LL) {
         return val;
      }
   }
   return val;
}

int main() {
   int n;
   cin >> n;

   // Valeurs par défaut prudentes
   string valDeplacement = "teleportation";
   bool choisiDeplacement = false;

   string valRotation = "crans";
   bool choisiRotation = false;

   string valAngle = "30";
   bool choisiAngle = false;

   string valVignettage = "modere";
   bool choisiVignettage = false;

   string valVitesse = "2500";
   bool choisiVitesse = false;

   string refuses;
   string inconnues;

   for (int i = 0; i < n; i++) {
      string cle, valeur;
      cin >> cle >> valeur;

      if (cle == "deplacement") {
         if (valeur == "teleportation" || valeur == "continu") {
            valDeplacement = valeur;
            choisiDeplacement = true;
         }
         else {
            refuses += " " + cle;
         }
      }

      else if (cle == "rotation") {
         if (valeur == "crans" || valeur == "continue") {
            valRotation = valeur;
            choisiRotation = true;
         }
         else {
            refuses += " " + cle;
         }
      }

      else if (cle == "angle") {
         if (estEntierPositif(valeur)) {
            long long a = parseBorne(valeur);
            if (a >= 15 && a <= 90) {
               valAngle = to_string(a);
               choisiAngle = true;
            }
            else {
               refuses += " " + cle;
            }
         }
         else {
            refuses += " " + cle;
         }
      }

      else if (cle == "vignettage") {
         if (valeur == "aucun" || valeur == "leger" || valeur == "modere" || valeur == "fort") {
            valVignettage = valeur;
            choisiVignettage = true;
         }
         else {
            refuses += " " + cle;
         }
      }

      else if (cle == "vitesse") {
         if (estEntierPositif(valeur)) {
            long long v = parseBorne(valeur);
            if (v >= 1000 && v <= 3000) {
               valVitesse = to_string(v);
               choisiVitesse = true;
            }
            else {
               refuses += " " + cle;
            }
         }
         else {
            refuses += " " + cle;
         }
      }

      else {
         inconnues += " " + cle;
      }
   }

   cout << "deplacement " << valDeplacement << " " << (choisiDeplacement ? "CHOISI" : "DEFAUT") << "\n";
   cout << "rotation " << valRotation << " " << (choisiRotation ? "CHOISI" : "DEFAUT") << "\n";
   cout << "angle " << valAngle << " " << (choisiAngle ? "CHOISI" : "DEFAUT") << "\n";
   cout << "vignettage " << valVignettage << " " << (choisiVignettage ? "CHOISI" : "DEFAUT") << "\n";
   cout << "vitesse " << valVitesse << " " << (choisiVitesse ? "CHOISI" : "DEFAUT") << "\n";

   cout << "acceleration aucune FIXE\n";
   cout << "vertical jamais FIXE\n";

   if (refuses.empty()) {
      cout << "REFUSES AUCUN\n";
   }
   else {
      cout << "REFUSES" << refuses << "\n";
   }

   if (inconnues.empty()) {
      cout << "INCONNUES AUCUNE\n";
   }
   else {
      cout << "INCONNUES" << inconnues << "\n";
   }

   return 0;
}
