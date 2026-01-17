#include <iostream>
#include <string>
using namespace std;

int main(int argc, char **argv) 
{
  // Valeurs par défaut
  int nbFourmis = 1; 
  string nomFichier = "./data/monde1.dat"; 

  // Traitement des arguments de la ligne de commande 
  for (int i = 0; i < argc; ++i)
  {
    if (argv[i] == string("-m")) // Option pour spécifier le fichier monde
       nomFichier = argv[i + 1];
    if (argv[i] == string("-n")) // Option pour spécifier le nombre de fourmis
      nbFourmis = stoi(argv[i + 1]);
  } 

  // Affichage des paramètres pour vérification
  cout << "Simulation lancée sur le monde " << nomFichier << " avec " << nbFourmis << " fourmi(s)" << endl;

  // TO DO 

  return 0;
}
