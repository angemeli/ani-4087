#include <iostream>
#include <string>

using namespace std;

// Affiche une ligne d'étape, précédée du numéro de la machine
void afficher(int numero, const string& texte) {
   cout << numero << " " << texte << "\n";
}

int main() {
   int k;
   cin >> k;

   // Aucune machine : une seule ligne
   if (k == 0) {
      cout << "AUCUNE MACHINE\n";
      return 0;
   }

   for (int i = 1; i <= k; i++) {
      string d, v, l, r, b, g;
      cin >> d >> v >> l >> r >> b >> g;

      int chargees = 0;
      int liberees = 0;
      bool enMemoire = false; // une bibliothèque est chargée et pas encore libérée
      bool pointEntree = false; // le backend OpenXR a trouvé son point d'entrée
      bool casque = false; // backend OpenXR avec liaison réussie
      string source; // VARIABLE, LOADER ou DIRECT

      if (d == "SIMULATEUR") {
         // Aucun chemin n'est essayé : V, L, R et B ne comptent pas
         afficher(i, "BACKEND SIMULATEUR DEMANDE");

      } 
      
      else {
         // Règle 2 : la variable d'environnement
         if (v == "BON" || v == "SANS") {
            afficher(i, "VARIABLE CHARGEE");
            chargees++;
            enMemoire = true;
            pointEntree = (v == "BON");

            if (pointEntree) {
               source = "VARIABLE";
            }
         } 
         
         else if (v == "ABSENT") {
            afficher(i, "VARIABLE IGNOREE");
         }

         // Règle 3 : le loader standard, seulement si rien n'est chargé
         if (!enMemoire) {
            if (l == "BON" || l == "SANS") {
               afficher(i, "LOADER CHARGE");
               chargees++;
               enMemoire = true;
               pointEntree = (l == "BON");
               
               if (pointEntree) {
                  source = "LOADER";
               }
            } 
            
            else {
               afficher(i, "LOADER ABSENT");
            }
         }

         // Règle 4 : une bibliothèque chargée sans point d'entrée est libérée
         if (enMemoire && !pointEntree) {
            afficher(i, "SANS_ENTREE");
            liberees++;
            enMemoire = false;
         }

         // Règle 5 : la découverte directe, s'il n'y a toujours pas de point d'entrée
         if (!pointEntree) {
            afficher(i, "DIRECT " + r);
            if (r == "NEGO_KO" || r == "BON") {
               chargees++;
               enMemoire = true;
               
               if (r == "BON") {
                  pointEntree = true;
                  source = "DIRECT";
               }
            }
         }

         // Règle 6 : le bilan du backend
         if (!pointEntree) {
            afficher(i, "BACKEND INDISPONIBLE");
            if (enMemoire) {
               liberees++;
               enMemoire = false;
            }
         } 
         
         else {
            afficher(i, "BACKEND OPENXR " + source);
            if (b == "NON") {
               // La session est détruite et sa bibliothèque libérée
               afficher(i, "LIAISON ECHOUEE");
               liberees++;
               enMemoire = false;
            } 
            else {
               casque = true;
            }
         }
      }

      // Règle 7 : le niveau, le programme finit toujours sur l'un des trois
      if (casque) {
         afficher(i, "NIVEAU 1 CASQUE");
      } 
      else if (g == "OUI") {
         afficher(i, "NIVEAU 2 SIMULATEUR CARTE");
      } 
      else {
         afficher(i, "NIVEAU 3 SIMULATEUR LOGICIEL");
      }

      // Règle 8 : les compteurs
      afficher(i, "CHARGEES " + to_string(chargees) + " LIBEREES " + to_string(liberees));
   }

   return 0;
}
