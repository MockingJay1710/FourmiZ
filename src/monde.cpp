
#include "monde.h"
#include <cmath>

using namespace std;

ifstream& operator>>(ifstream& ifs, t_monde& monde)
{
    ifs >> monde.L >> monde.H;
    ifs >> monde.Fx >> monde.Fy;

    monde.mat.resize(monde.H, vector<int>(monde.L));

    for (int i = 0; i < monde.H; ++i) {
        for (int j = 0; j < monde.L; ++j) {
            ifs >> monde.mat[i][j];
        }
    }
    return ifs;
}



t_monde lire_environnement(const string& filename)
{
    t_monde monde;
    ifstream ifs(filename);

    ifs >> monde;
    return monde;
}

bool position_possible(int x, int y, const t_monde & monde) {
    return !(x<0 || x>monde.L-1 || y<0 || y>monde.H-1 || monde.mat[x][y]==-1);
}

// fonction: dir_fourmiliere
// argument: entiers x,y : position de la fourmi
// entiers Fx,Fy : position de la fourmilière
// problème: donner la direction de la fourmilière (entre 0 et 7)
// principe: calculer le vecteur direction normé
// et regarder à quelle direction il se réfère
int dir_fourmiliere(int x, int y, int Fx, int Fy)
{
    int resultat;
    int dx = Fx - x;
    int dy = Fy - y;
    float norme = sqrt(dx*dx + dy*dy);
    // round retourne un réel qu’il faut transformer en entier
    dx = (int)round(dx/norme);
    dy = (int)round(dy/norme);
    // vérifier pour les 8 directions possibles
    // celle qui oriente au mieux vers la fourmilière
    for (int i = 0; i < 8; ++i) {
        if (TDX[i] == dx && TDY[i] == dy) resultat = i;
    }
    return resultat;
}


void evaporation_pheromones(t_matrice & env) {
    for (int i = 0; i < env.size(); ++i) {
        for (int j = 0; j < env[i].size(); ++j) {
            if (env[i][j] > 0) env[i][j]--;
        }
    }
}
