#ifndef FOURMI_H
#define FOURMI_H
#include "monde.h"

struct Fourmi {
    int x, y;
    int mode;
	int direction;
    Fourmi();

    Fourmi(int x, int y, int mode);
    void deplace0();
void deplace1(const t_monde & environnement);
void deplace2(t_monde & environnement);
void deplace3(t_monde & environnement, t_matrice & pheromones);
};


#endif