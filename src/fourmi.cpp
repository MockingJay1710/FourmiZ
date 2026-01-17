//
// Created by otto on 1/17/26.
//
#include "proba.h"
#include "constantes.h"
#include "fourmi.h"
#include "monde.h"

Fourmi::Fourmi() : x(0), y(0), mode(0) {}

Fourmi::Fourmi(int x_, int y_, int mode_)
    : x(x_), y(y_), mode(mode_), direction(nalea(8)) {}


void Fourmi::deplace0() {
    int al = nalea(8);
    x+=TDX[al];
    y+=TDY[al];
}

// déplacement probabilisé d’une fourmi
// x, y et direction représentent ici les champs de la fourmi
// (à adapter en fonction de vos choix)
void Fourmi::deplace1(const t_monde & environnement)
{
vector<int> poids(8);
// 1) détermination des pondérations
// en privilégiant la direction "tout droit"
for (int i = 0; i < 8; ++i)
{
int d = modulo8(i - direction);
poids[i] = TOUT_DROIT[d];
}
// en annulant quand le déplacement est impossible
for (int i = 0; i < 8; ++i)
{
if (!position_possible(x + TDX[i], y + TDY[i], environnement)) poids[i] = 0;
}
// 2) tirage aléatoire et mise à jour des champs de la fourmi
direction = nalea_pondere(poids);
x += TDX[direction];
y += TDY[direction];
}


void Fourmi::deplace2(t_monde & environnement)
{
vector<int> poids(8);
if (mode == 1) { // recherche de nourriture
	// en privilégiant la direction "tout droit"
	for (int i = 0; i < 8; ++i)
	{
		int d = modulo8(i - direction);
		if (!position_possible(x + TDX[i], y + TDY[i], environnement)) poids[i] = 0;
		else if (environnement.mat[y+TDY[i]][x+TDX[i]] > 1 && !(x+TDX[i] != environnement.Fx && y+TDY[i] != environnement.Fy)) poids[i] = 100000;
		else poids[i] = TOUT_DROIT[d];
	}
// 2) tirage aléatoire et mise à jour des champs de la fourmi
bool aucun = true;
for (int p : poids)
    if (p != 0) { aucun = false; break; }

if (aucun) {
    direction = modulo8(direction + 4); // demi-tour
} else {
    direction = nalea_pondere(poids);
}
// direction = nalea_pondere(poids);
x += TDX[direction];
y += TDY[direction];
if (environnement.mat[y][x] > 1 && !(x != environnement.Fx && y != environnement.Fy)){
	environnement.mat[y][x]--;
	mode = (mode +1)%2;
	direction = dir_fourmiliere(x, y, environnement.Fx, environnement.Fy);
}
}

else { // retour a la fourmiliere
	// en privilégiant la direction "tout droit"
	for (int i = 0; i < 8; ++i)
	{
		int d = modulo8(i - direction);
		if (!position_possible(x + TDX[i], y + TDY[i], environnement)) poids[i] = 0;
		else if (x+TDX[i] == environnement.Fx && y+TDY[i] == environnement.Fy) poids[i] = 100000;
		else poids[i] = TOUT_DROIT[d];
	}
// 2) tirage aléatoire et mise à jour des champs de la fourmi
bool aucun = true;
for (int p : poids)
    if (p != 0) { aucun = false; break; }

if (aucun) {
    direction = modulo8(direction + 4); // demi-tour
} else {
    direction = nalea_pondere(poids);
}
// direction = nalea_pondere(poids);
x += TDX[direction];
y += TDY[direction];
if (x == environnement.Fx && y == environnement.Fy){
	environnement.mat[y][x]++;
	mode = (mode +1)%2;
	direction = modulo8(direction+4);
}
}


}

inline bool isNest(int x, int y, const t_monde& e) {
    return x == e.Fx && y == e.Fy;
}

inline bool hasFood(int x, int y, const t_monde& e) {
    return e.mat[y][x] > 1;
}

inline bool anyPositive(const vector<int>& v) {
    for (int p : v) if (p > 0) return true;
    return false;
}


void Fourmi::deplace3(t_monde& env, t_matrice& pheromones)
{
    vector<int> poids(8, 0);

    // 1) Calcul des poids
    for (int i = 0; i < 8; ++i) {
        int nx = x + TDX[i];
        int ny = y + TDY[i];

        if (!position_possible(nx, ny, env)) continue;

        int d = modulo8(i - direction);

        if (mode == 1) { // recherche nourriture
            if (hasFood(nx, ny, env) && !isNest(nx, ny, env))
                poids[i] = 100000;
            else
                poids[i] = TOUT_DROIT[d];
        }
        else { // retour fourmilière
            if (isNest(nx, ny, env))
                poids[i] = 100000;
            else
                poids[i] = TOUT_DROIT[d];
        }
    }

    // 2) Choix de direction
    direction = anyPositive(poids)
                ? nalea_pondere(poids)
                : modulo8(direction + 4);

    // 3) Déplacement
    x += TDX[direction];
    y += TDY[direction];

    // 4) Interaction avec l’environnement
    if (mode == 1) { // prise de nourriture
        if (hasFood(x, y, env) && !isNest(x, y, env)) {
            env.mat[y][x]--;
            mode = 0;
            direction = dir_fourmiliere(x, y, env.Fx, env.Fy);
        }
    }
    else { // retour + phéromones
        if (isNest(x, y, env)) {
            env.mat[y][x]++;
            mode = 1;
            direction = modulo8(direction + 4);
        }
        else {
            // dépôt phéromones (sécurisé)
            pheromones[y][x] = std::min(100, pheromones[y][x] + 10);

            for (int i = 0; i < 8; ++i) {
                int nx = x + TDX[i];
                int ny = y + TDY[i];
                if (position_possible(nx, ny, env)) {
                    pheromones[ny][nx] =
                        std::min(100, pheromones[ny][nx] + 8);
                }
            }
        }
    }
}
