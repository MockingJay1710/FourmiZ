#include <iostream>
#include <string>
#include "monde.h"
#include "affichage.h"
#include "fourmi.h"
#include "proba.h"
using namespace std;

int main(int argc, char **argv)
{
  // Valeurs par défaut
  int nbFourmis = 2000;
  string nomFichier = "./data/monde1.dat";

  // Traitement des arguments de la ligne de commande
    for (int i = 1; i < argc; ++i)
    {
        if (argv[i] == string("-m") && i + 1 < argc)
        {
            nomFichier = argv[++i];
        }
        else if (argv[i] == string("-n") && i + 1 < argc)
        {
            nbFourmis = stoi(argv[++i]);
        }
    }

  // Affichage des paramètres pour vérification
    cout << "Simulation lancée sur le monde "
           << nomFichier << " avec "
           << nbFourmis << " fourmi(s)" << endl;

    // Lecture du monde
    t_monde monde = lire_environnement(nomFichier);

    // Initialisation affichage
    int retour = init_affichage(monde.L, monde.H);

    // Initialisation des phéromones
    t_matrice pheromones(monde.H, vector<int>(monde.L, 0));

    // Création des fourmis
    vector<Fourmi> fs(nbFourmis);
    for (int i = 0; i < nbFourmis; ++i) {
        int x, y;
        do {
            x = nalea(monde.L);
            y = nalea(monde.H);
        } while (monde.mat[y][x] == OBSTACLE);

        fs[i] = Fourmi(x, y, 1); // 1 = recherche nourriture
    }

    // Boucle principale
    int tour = 0;
    while (retour == 1)
    {
        tour++;

        // Évaporation tous les 70 tours
        if (tour % 70 == 0)
            evaporation_pheromones(pheromones);

        // Déplacement des fourmis
        for (int i = 0; i < nbFourmis; ++i) {
            fs[i].deplace3(monde, pheromones);
            mise_a_jour_fourmi(fs[i].x, fs[i].y, fs[i].mode);
        }

        // Affichage
        mise_a_jour_environnement(monde);
        mise_a_jour_pheromones(pheromones);
        retour = affichage();
    }

    return 0;
}