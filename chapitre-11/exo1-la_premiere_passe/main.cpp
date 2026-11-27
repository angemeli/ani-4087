#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Un signe d'un nom de variable : majuscule, chiffre ou _
bool estSigneDeNom(char c) {
   return (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_';
}

// Un caractère qui ne peut pas précéder NK_ : lettre, chiffre ou _
bool collerAvecNom(char c) {
   return (c >= 'a' && c <= 'z') || estSigneDeNom(c);
}

// Une ligne est un commentaire si // vient après les espaces et tabulations du début
bool commenceParCommentaire(const string& ligne) {
   size_t debut = ligne.find_first_not_of(" \t");
   return debut != string::npos && ligne.compare(debut, 2, "//") == 0;
}

// Ajoute à la liste les variables annoncées dans la ligne, sans doublon
void ajouterVariables(const string& ligne, vector<string>& variables) {
   for (size_t p = 0; p + 3 <= ligne.size(); p++) {
      if (ligne.compare(p, 3, "NK_") != 0) {
         continue;
      }

      // Le signe juste avant NK_ ne doit pas être une lettre, un chiffre ou _
      if (p > 0 && collerAvecNom(ligne[p - 1])) {
         continue;
      }

      // Lecture du nom : au moins un signe valide après NK_
      size_t fin = p + 3;
      while (fin < ligne.size() && estSigneDeNom(ligne[fin])) {
         fin++;
      }
      
      if (fin == p + 3) {
         continue;
      }

      // Le nom doit être suivi tout de suite d'un =
      if (fin >= ligne.size() || ligne[fin] != '=') {
         continue;
      }

      // Chaque variable n'est retenue qu'une fois, dans l'ordre d'apparition
      string nom = ligne.substr(p, fin - p);
      bool dejaVue = false;
      for (const string& v : variables) {
         if (v == nom) {
            dejaVue = true;
         }
      }

      if (!dejaVue) {
         variables.push_back(nom);
      }
   }
}

int main() {
   int n = 0;
   cin >> n;

   // Consomme la fin de la première ligne, puis lit le fichier tel quel
   string reste;
   getline(cin, reste);

   vector<string> lignes;
   for (int i = 0; i < n; i++) {
      string ligne;
      if (!getline(cin, ligne)) {
         break;
      }

      // Tolère un fichier aux fins de ligne Windows
      if (!ligne.empty() && ligne.back() == '\r') {
         ligne.pop_back();
      }

      lignes.push_back(ligne);
   }

   // L'en-tête s'arrête à la première ligne qui n'est pas un commentaire //
   int total = static_cast<int>(lignes.size());
   int entete = 0;
   while (entete < total && commenceParCommentaire(lignes[entete])) {
      entete++;
   }

   // Les variables ne se cherchent que dans l'en-tête
   vector<string> variables;
   for (int i = 0; i < entete; i++) {
      ajouterVariables(lignes[i], variables);
   }

   // Part du fichier lue, arrondie à l'entier inférieur (0 si fichier vide)
   long long part = (n > 0) ? 100LL * entete / n : 0;

   cout << "ENTETE " << entete << "\n";
   cout << "IGNOREES " << n - entete << "\n";
   if (variables.empty()) {
      cout << "VARIABLE AUCUNE\n";
   } 
   
   else {
      for (const string& v : variables) {
         cout << "VARIABLE " << v << "\n";
      }
   }
   cout << "PART " << part << "\n";

   return 0;
}
