#ifndef MONDE_H
#define MONDE_H

#include <string>
#include <fstream>
#include <vector>

#include "constantes.h"

using namespace std;


ifstream & operator>>(ifstream & ifs, t_monde & monde);

t_monde lire_environnement(const string&);

bool position_possible(int, int, const t_monde &);

int dir_fourmiliere(int x, int y, int Fx, int Fy);

void evaporation_pheromones(t_matrice & env);

#endif

