/*************************************************************

              Définition de constantes Fourmiz

    ------------------------------------------------------

 Auteurs : équipe pédagogique ALGPR/ALGOR
 Modifié : 10/04/2013, 04/11/2013 (Vincent Tourre) 2024 (Hugues Digonnet)
 Fichier: constantes.h
 But: définition de constantes relatives à Fourmiz

*************************************************************/

#ifndef CONSTANTES_H
#define CONSTANTES_H

#include <vector>
using namespace std;

// définition de constantes de taille
const int PHEROMONES_MAX = 100;

// définition de constantes pour l'environnement
const int OBSTACLE = -1;
const int VIDE = 0;
const int NOURRITURE_MAX = 50;


// définition de constantes relatives auw déplacements
const vector<int> TDX = {+1, +1, 0, -1, -1, -1, 0, +1};
const vector<int> TDY = {0, +1, +1, +1, 0, -1, -1, -1};
const vector<int> TOUT_DROIT = {120, 20, 10, 10, 1, 10, 10, 20};
const vector<int> VERS_FOURMILIERE = {200, 32, 8, 2, 1, 2, 8, 32};

// définition d'un type de matrice comme un vecteur de vecteur d'entiers
using t_matrice = vector<vector<int>>;

// définition d'un type "t_monde" qui est une structure caractérisant le monde
// et permettant de stocker l'environnement. Elle est composée de :
// 	- une matrice de type t_matrice
// 	- une largeur
// 	- une hauteur
//	- la position de la fourmilière
struct t_monde
{
  t_matrice mat; // matrice
  int L;         // largeur
  int H;         // hauteur
  int Fx, Fy;    // position de la fourmilière
};

#endif
