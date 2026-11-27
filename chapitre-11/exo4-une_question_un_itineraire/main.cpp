#include <iostream>
#include <string>

using namespace std;

// Lit une ligne telle quelle, en retirant le \r d'un fichier aux fins de ligne Windows
bool lireLigne(string& ligne) {
   if (!getline(cin, ligne)) {
      return false;
   }
   
   if (!ligne.empty() && ligne.back() == '\r') {
      ligne.pop_back();
   }

   return true;
}

// Recopie la valeur signe par signe, mais saute un antislash quand le signe suivant est aussi un antislash
string nettoyerValeur(const string& brute) {
   string valeur;
   for (size_t i = 0; i < brute.size(); i++) {
      if (brute[i] == '\\' && i + 1 < brute.size() && brute[i + 1] == '\\') {
         continue;
      }
      valeur += brute[i];
   }

   return valeur;
}

int main() {
   string ligne;
   lireLigne(ligne);
   int k = stoi(ligne);

   for (int i = 1; i <= k; i++) {
      // Valeur lue dans le registre : le chemin du manifeste (ou -)
      string registre;
      lireLigne(registre);

      // Nombre de lignes du manifeste, puis les lignes elles-mêmes
      string ligneL;
      lireLigne(ligneL);
      int l = stoi(ligneL);

      // Le texte du manifeste : chaque ligne suivie d'un saut de ligne
      string manifeste;
      for (int j = 0; j < l; j++) {
         string contenu;
         lireLigne(contenu);
         manifeste += contenu + "\n";
      }

      // Aucun runtime actif : rien d'autre pour cette machine
      if (registre == "-") {
         cout << i << " REGISTRE AUCUN\n";
         continue;
      }

      cout << i << " MANIFESTE " << registre << "\n";

      // Le fichier ne s'ouvre pas
      if (l == -1) {
         cout << i << " ECHEC ILLISIBLE\n";
         continue;
      }

      // Étape 1 : la clé, guillemets compris
      const string cle = "\"library_path\"";
      size_t posCle = manifeste.find(cle);
      if (posCle == string::npos) {
         cout << i << " ECHEC CLE\n";
         continue;
      }

      // Étape 2 : le premier deux-points après la clé
      size_t posDeuxPoints = manifeste.find(':', posCle + cle.size());
      if (posDeuxPoints == string::npos) {
         cout << i << " ECHEC DEUX_POINTS\n";
         continue;
      }

      // Étape 3 : le guillemet ouvrant, puis le guillemet suivant
      size_t debut = manifeste.find('"', posDeuxPoints + 1);
      if (debut == string::npos) {
         cout << i << " ECHEC GUILLEMET\n";
         continue;
      }

      size_t fin = manifeste.find('"', debut + 1);
      if (fin == string::npos) {
         cout << i << " ECHEC GUILLEMET\n";
         continue;
      }

      // Étape 4 : la valeur, sans les antislashs doublés
      string valeur = nettoyerValeur(manifeste.substr(debut + 1, fin - debut - 1));
      if (valeur.empty()) {
         cout << i << " ECHEC VIDE\n";
         continue;
      }

      cout << i << " VALEUR " << valeur << "\n";

      // Absolue : deuxième signe ':' ou début par \ ou /
      bool absolu = (valeur.size() >= 2 && valeur[1] == ':') ||
                    valeur[0] == '\\' || valeur[0] == '/';

      if (absolu) {
         cout << i << " ABSOLU\n";
         cout << i << " CHARGE " << valeur << "\n";
      } 
      
      else {
         // Relative : le dossier du manifeste (jusqu'à son dernier séparateur
         // compris), suivi de la valeur telle quelle
         cout << i << " RELATIF\n";
         size_t dernier = registre.find_last_of("\\/");
         string dossier = (dernier == string::npos) ? "" : registre.substr(0, dernier + 1);
         cout << i << " CHARGE " << dossier << valeur << "\n";
      }
   }

   return 0;
}
