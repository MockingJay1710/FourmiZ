/*************************************************************

           Fonctions permettant de gérer l'affichage
              des fourmis et du monde environnant
                 (affichage effectue sous X11)

    ------------------------------------------------------

 Auteur: HILAIRE Thibault, BRIDAY Mikaël
 Date: 01/10/2003
 Révisé et porté en C par Didier LIME le 7/05/2009  2024 (Hugues Digonnet)
 modifié : 10/04/2013, 04/11/2013 (Vincent Tourre)
 Fichier: affichage.cpp
 But: prototypes des fonctions permettant de gérer l'affichage
      de fourmis, du monde dans lequel elles évoluent (nourriture
      et obstacles) et des phéromones

*************************************************************/

#include <X11/Xlib.h>   // pour XLib
#include <X11/keysym.h> // pour les touches XLib
#include <unistd.h>     // pour usleep

#include <iostream>  	// pour l'affichage des erreurs
#include <cstdlib> 	  // pour srand et malloc
#include <ctime> 	    // pour initialiser le générateur aléatoire avec l'heure courante
#include <chrono>
#include <thread>
using namespace std;


#include "constantes.h" 	//défini NOURRITURE_MAX
#include "affichage.h"		// déclaration des fonctions

// constantes (pour le graphique)
const int CASE = 7;
const int FOURMI = 2;
const int INDICE_COULEUR_PHERO_MAX = 100;

// type "t_pos" pour stocker une fourmi (sa position et son mode)
struct t_pos
{
  int x;
  int y;
  int recherche;
};

// Liste chaînée de t_pos
struct t_lpos
{
  t_pos pos;
  struct t_lpos* next;
};

// Variables X11
Display* display;
int screen;
GC gc;
Window w;
Colormap cmap;

// Pixmap
Pixmap pix;
Pixmap fond;

// couleurs
unsigned int CoulFourmis[2];
unsigned int CoulObstacle;
unsigned int CoulNourriture;
unsigned int CoulTabNourriture[NOURRITURE_MAX + 1];
unsigned int CoulFourmiliere;
unsigned int CoulPheromones[INDICE_COULEUR_PHERO_MAX + 1];
unsigned int CoulFond;

// Variables communes
int init = 0; // permet de savoir si on a lancé InitAffichage

t_lpos* fourmis = NULL; // liste de position de fourmi
t_monde env;            // copie de l'environnement

// t_pos fourmiliere;	// position de la fourmiliére

// fonction: alloue_couleur
// arguments: red,green,blue : quantité (16bits) de rouge,vert et bleu qui
// compose la couleur but: allocation d'une couleur dans la ColorMap principe:
// fonction XAllocColor - renvoit un entier non signé identifiant la couleur
// dans la ColorMap
unsigned int alloue_couleur(int red, int green, int blue)
{
  XColor coul;
  coul.green = green;
  coul.red = red;
  coul.blue = blue;
  XAllocColor(display, cmap, &coul);
  return coul.pixel;
}

// fonction: phero2indice
// arguments: phero : valeur de phéromones
//            x,y : position de la pheromone
// but: permettre la conversion entre la phéromone et la couleur à afficher
//      pour passer d'un indice de pheromones (entre -PHEROMONES_MAX et
//      PHEROMONES_MAX) à un indice de couleur (entre 0 et
//      INDICE_COULEUR_PHERO_MAX-1) permet aussi de faire les vérifications sur
//      le niveau de phéromones
// principe: indice <- phero*INDICE_COULEUR_PHERO_MAX/(PHEROMONES_MAX+1)
//           (fonction trés utile quand je testais une phéromone compris entre
//           -PHEROMONES_MAX et +PHEROMONES_MAX)
int phero2indice(int phero, int x, int y)
{
  if (phero < 0)
  {
    cerr << "Warning (MiseAJourPheromones) : l'indice de phéromone ne peut " <<
            "être négatif (x=" << x <<" y="<< y <<" phero=" << phero << ")" << endl;
    phero = 0;
  }
  if (phero > PHEROMONES_MAX)
  {
    cerr << "Warning (MiseAJourPheromones) : l'indice de phéromone ne peut "
            "être supérieur à " << PHEROMONES_MAX << " (x=" << x << " y=" << y << " phero="<< phero<<")" << endl;
    phero = PHEROMONES_MAX;
  }
  return phero * INDICE_COULEUR_PHERO_MAX / (PHEROMONES_MAX + 1);
}

// action: init_affichage
// arguments: L : largeur du monde à afficher
//            H : hauteur du monde à afficher
// but: préparer l'affichage du monde
//      cette fonction renvoit 0 si l'initialisation n'a pas marché
//      cette fonction doit être utilisée obligatoirement UNE SEULE FOIS, et
//      avant toutes les autres
// principe: création de la fenêtre X11, initialisation des couleurs, des
// pixmap, etc...
int init_affichage(int L, int H)
{
  int i, j;

  // Initialisation X11
  XInitThreads();

  if ((display = XOpenDisplay(NULL)) == NULL)
  {
    cerr << "Erreur (InitAffichage) : connection avec X impossible : X " << 
                    "est-il lancé ??" << endl;
    return 0;
  }

  // crée la fenetre
  screen = DefaultScreen(display);
  gc = DefaultGC(display, screen);
  cmap = DefaultColormap(display, screen);
  w = XCreateSimpleWindow(
    display, RootWindow(display, screen), 0, 0, L * CASE + 5, H * CASE + 5, 2,
    BlackPixel(display, screen), WhitePixel(display, screen));
  XStoreName(display, w, "FourmiZ");

  // crée la table de couleur
  CoulObstacle = alloue_couleur(5000, 5000, 65535);   // bleu
  CoulNourriture = alloue_couleur(5000, 65535, 5000); // vert
  for (i = 0; i <= NOURRITURE_MAX; i++)
  {
    int j = 30000 * i / NOURRITURE_MAX;
    CoulTabNourriture[i] = alloue_couleur(65535 - 2 * j, 65535 - j,
                                         65535 - 2 * j); // du blanc->jaune
  }
  CoulFourmiliere = alloue_couleur(65535, 5000, 65535); // violet
  CoulFourmis[1] = alloue_couleur(65535, 5000, 5000);   // rouge
  CoulFourmis[0] = alloue_couleur(8000, 8000, 65535);   // bleu clair
  CoulFond = alloue_couleur(50000, 50000, 50000);       // gris
  for (i = 0; i < INDICE_COULEUR_PHERO_MAX + 1; i++)
  {
    int j = (30000 / INDICE_COULEUR_PHERO_MAX) * i;
    CoulPheromones[i] = alloue_couleur(65535 - 2 * j, 65535 - j,
                                      65535 - j); // du blanc->grisvert
  }

  // crée le pixmap dans lequel on va tout dessiner
  int prof = XDefaultDepth(display, screen);
  pix = XCreatePixmap(display, RootWindow(display, screen), L * CASE + 1,
                      H * CASE + 1, prof);

  // crée le pixmap de fond (dans lequel on rajoutera les obstacles )
  fond = XCreatePixmap(display, RootWindow(display, screen), L * CASE + 1,
                       H * CASE + 1, prof);
  XSetForeground(display, gc, WhitePixel(display, screen));
  XFillRectangle(display, fond, gc, 0, 0, L * CASE + 1, H * CASE + 1);
  XSetForeground(display, gc, CoulFond);
  for (i = 0; i <= H; i++)
    XDrawLine(display, fond, gc, 0, i * CASE, L * CASE, i * CASE);
  for (j = 0; j <= L; j++)
    XDrawLine(display, fond, gc, j * CASE, 0, j * CASE, H * CASE);
  XCopyArea(display, fond, pix, gc, 0, 0, L * CASE + 1, H * CASE + 1, 0, 0);

  // initialisation de obstacles et cases réservées..
  env.L = L;
  env.H = H;
  env.Fx = env.Fy = 0;
  env.mat.resize(env.H);
  for (i = 0; i < H; i++)
  {
    env.mat[i].resize(env.L);
    for (j = 0; j < L; j++)
      env.mat[i][j] = VIDE;
  }
  // sélectionne les évennements que l'on va gérer (renouvellement de
  // l'affichage et gestion des touches)
  XSelectInput(display, w, ExposureMask | KeyPressMask);

  // affiche la fenetre
  XMapWindow(display, w);

  XFlush(display);


  // on en profite pour initialiser le générateur de nb aléatoire, avec la date
  // courante
  srand(time(0));

  // mise à jour d'init (qui indique si on est passé dans InitAffichage)
  init = 1;

  return 1;
}

// action: mise_a_jour_fourmi
// arguments: x : position en x de la fourmi à afficher
//            y : position en y de la fourmi à afficher
//            mode : indique dans quel mode se trouve la fourmi
//                   0 : la fourmi est en mode "j'ai trouvé de la nourriture, je retourne à la fourmilliére" 
//                   1 : la fourmi est en mode "je suis en recherche de nourriture"
// but: mettre à jour la fourmi dans le monde
// principe: on stocke les paramètres de la fourmi dans une liste, et on
// l'affichera dans Affichage
//           (on ne peut l'afficher qu'aprés avoir affiché la nourriture et la
//           phéromone, et on en profite pour toutes les afficher en meme temps)
void mise_a_jour_fourmi(int x, int y, int recherche)
{
  // vérifications
  if (!init)
    cerr << "Warning (MiseAJourFourmi) : InitAffichage n'a pas encore " <<
                    "été exécuté" << endl;
  if ((x < 0) || (x >= env.L) || (y < 0) || (y >= env.H))
    cerr << "Warning (MiseAJourFourmi) : coordonnées de fourmi incorrecte " << 
            "(x="<< x << "  y=" << y  <<" )" << endl;

  if (env.mat[y][x] == OBSTACLE)
    cerr << "Warning (MiseAJourFourmi) : une fourmi est sur un obstacle (x="<< x << "  "
            "y=" << y << ")" << endl;

  // Création et ajout de la fourmi
  t_lpos* nf = new t_lpos;
  nf->pos.x = x;
  nf->pos.y = y;
  nf->pos.recherche = recherche;
  nf->next = fourmis;
  fourmis = nf;
}

// action: mise_a_jour_fourmiliere
// arguments: x : position en x de la fourmiliere à afficher
//            y : position en y de la fourmiliere à afficher
// but: afficher la fourmiliere en (x,y)
// principe: stocke la position de la fourmilliére dans une liste
//           celle-si sera en fait affichée pendant Affichage
//  (on fait ça, parce que les fourmis déposent de la nourriture sur la
//  fourmilliére et qu'il est plus simple de la réafficher à chaque fois, que de
//  vérifier qu'on affiche pas de la nourriture sur une fourmilliére)
/*void mise_a_jour_fourmiliere(int x, int y)
{
        // vérifications
        if (!init)
                fprintf(stderr, "Warning (MiseAJourFourmiliere) : InitAffichage
n'a pas encore été exécuté\n"); if ( (x<0) || (x>env.L) || (y<0) || (y>env.H) )
                fprintf(stderr, "Warning (MiseAJourFourmiliere) : coordonnees
incorrectes (x=%d  y=%d)\n",x,y); if (FourmiliereDefinie) fprintf(stderr,
"Warning (MiseAJourFourmiliere) : On ne peut appeler qu'une fois
MiseAJourFourmilliére\n"); FourmiliereDefinie = true;
        // stocke dans une liste
        fourmiliere.x=x;
        fourmiliere.y=y;
}*/

// action: mise_a_jour_environnement
// argument: environnement : t_monde contenant l'environnement (obstacles et
// nourriture) 
// but: mettre à jour l'environnement en cours (obstacles en bleu et
// nourriture en vert : un point vert au milieu, et un rectangle dont
// l'intensité du vert indique la quantité de nourriture présente)
// principe: recopie de l'environnement dans la variable globale environnement
// (pour vérifier que les fourmis ne marchent pas sur les obstacles)
//           et affichage des rectangles (couleurs différentes)
void mise_a_jour_environnement(const t_monde & environ)
{
  int i, j;
  // vérifications
  if (!init)
    cerr << "Warning (MiseAJourEnvironnement) : InitAffichage n'a pas " <<
                    "encore été exécuté" << endl;

  if ((env.H != environ.H) || (env.L != environ.L))
  {
    cerr << "Warning (MiseAJourEnvironnement) : la taille de l'environnement " << 
            "passé en argument d'AfficheEnvironnemnt n'a pas la même taille " <<
            "celle donnée à la fonction InitAffichage" << endl;
    cerr << "\t\t taille donnée à InitAffichage : (" << env.L << ", "<< env.H<<")" << endl;
    cerr << "\t\t taille de cet environnement   : (" << environ.L << ", " << environ.H << ")" << endl;
  }

  // copie du tableau + affichage
  for (i = 0; i < env.H; i++)
    for (j = 0; j < env.L; j++)
    {
      if (environ.mat[i][j] == OBSTACLE)
      {
        // copie les obstacles sur pix
        XSetForeground(display, gc, CoulObstacle);
        XFillRectangle(display, pix, gc, j * CASE + 1, i * CASE + 1, CASE - 1,
                       CASE - 1);
      }
      else if ((environ.mat[i][j] <= NOURRITURE_MAX) &&
               (environ.mat[i][j] > VIDE))
      {
        // copie la nourriture sur pix
        XSetForeground(display, gc, CoulTabNourriture[environ.mat[i][j]]);
        XFillRectangle(display, pix, gc, j * CASE + 1, i * CASE + 1, CASE - 1,
                       CASE - 1);
        XSetForeground(display, gc, CoulNourriture);
        XFillRectangle(display, pix, gc, j * CASE + 3, i * CASE + 3, FOURMI,
                       FOURMI);
      }
      else
      {
        if ((i != environ.Fy) && (j != environ.Fx) &&
            (environ.mat[i][j] != VIDE))
          cerr << "Warning (mise_a_jour_environnement) : le tableau environnement " <<
                  "contient d'autres valeurs que OBSTACLE, VIDE  ou bien une " <<
                  "quantite de nourriture supérieure à " << NOURRITURE_MAX << endl;
      }
      env.mat[i][j] = environ.mat[i][j];
    }

  // copie la fourmiliére sur pix
  XSetForeground(display, gc, CoulFourmiliere);
  XFillRectangle(display, pix, gc, environ.Fx * CASE + 1, environ.Fy * CASE + 1,
                 CASE - 1, CASE - 1);
  env.Fx = environ.Fx;
  env.Fy = environ.Fy;
}

// action: mise_a_jour_pheromones
// argument: pheromones : matrice représentant le niveau de phéromones
// but: mettre à jour la quantité de phéromones du monde
// principe: afficher (couleur suivant la quantité de phéromones) un rectangle
// sur les cases qui sont vides
//           (on n'affiche pas de phéromones ailleurs, ni sur les obstacles, la
//           nourriture ou la fourmilliére)
void mise_a_jour_pheromones(const t_matrice & phero)
{
  int i, j;
  // vérification
  if (!init)
    cerr << "Warning (MiseAJourPheromones) : InitAffichage n'a pas " << 
            "encore été exécuté" << endl;

  // parcourt du tableau
  for (i = 0; i < env.H; i++)
    for (j = 0; j < env.L; j++)
    {
      if ((env.mat[i][j] == VIDE) && ((i != env.Fy) || (j != env.Fx)))
      {
        XSetForeground(display, gc,
                       CoulPheromones[phero2indice(phero[i][j], j, i)]);
        XFillRectangle(display, pix, gc, j * CASE + 1, i * CASE + 1, CASE - 1,
                       CASE - 1);
      }
    }
}

// action: affichage
// but: permet de faire une pause en fin d'affichage
//      nécessaire pour gérer les événement graphiques (déplacement de fenêtre,
//      touche pressée au clavier, etc...) renvoit 0 si l'utilisateur a pressé
//      la touche ESC (et 1 sinon)
// principe: on affiche les fourmis sur le pix, puis on affiche le pix à l'écran
// (les fourmis, les obstacles, la nourriture sont donc affichés
//           tous ensembles, et en une seule fois)
//           une boucle d'attente (delai fixé par argument) permet de gérer les
//           événements/signaux qui peuvent intervenir : fenêtre cachée ou
//           réaffichée, touche pressée, etc...
int affichage()
{
  static int nb_iter = 1;
  static uint tempoAffichage = 200000; // en us.

  // vérifications
  if (!init)
    cerr << "Warning (Affichage) : InitAffichage n'a pas encore été exécuté" << endl;

  // affiche les fourmis en parcourant la liste des fourmis
  t_lpos* it;
  t_lpos* its;
  it = fourmis;
  while (it != NULL)
  {
    // Affiche la fourmi
    XSetForeground(display, gc, CoulFourmis[it->pos.recherche]);
    XFillRectangle(display, pix, gc, it->pos.x * CASE + 3, it->pos.y * CASE + 3,
                   FOURMI, FOURMI);

    // et la retire de la liste
    its = it;
    it = it->next;
    delete its;
  }
  fourmis = NULL;

  // affiche tout à l'écran
  XCopyArea(display, pix, w, gc, 0, 0, env.L * CASE + 1, env.H * CASE + 1, 2,
            2);

  // copie du fond (grille) sur pix pour le tour suivant
  XCopyArea(display, fond, pix, gc, 0, 0, env.L * CASE + 1, env.H * CASE + 1, 0,
            0);

  // attente et gestion des évenements
  time_t time = clock();
  XEvent e;
  while (XPending(display)) // y'a-t-il un event qui nous attend
  {
    XNextEvent(display, &e);
    switch (e.type)
    {
      case Expose: // réaffichage demandé
        XCopyArea(display, pix, w, gc, 0, 0, env.L * CASE + 1, env.H * CASE + 1,
                  2, 2);
        break;
      case KeyPress: // touche pressée
        if (XLookupKeysym(&e.xkey, 0) == XK_equal ||
            XLookupKeysym(&e.xkey, 0) == XK_KP_Add) // ('+') plus vite
        {
          tempoAffichage *= 0.9; //+10%
        }
        else if (XLookupKeysym(&e.xkey, 0) == /*XK_j*/
                   XK_KP_Subtract ||
                 XLookupKeysym(&e.xkey, 0) == XK_minus) // ('-') moins vite
        {
          tempoAffichage *= 1.1; //-10%
        }
        else if (XLookupKeysym(&e.xkey, 0) == XK_Escape)
        {
          XCloseDisplay(display);

          // teste si la fourmiliére est correctement placée
          if ((env.Fx < 0) || (env.Fx > env.L) || (env.Fy < 0) ||
              (env.Fy > env.H))
          {
            cerr << "Warning (Affichage) : la fourmiliére est placée en (" << 
                    env.Fx << ", " <<  env.Fy << ")" << endl;
          }
          else
          {
            // affiche les conclusions : nourriture par fourmilliére
            cout << "Simulation en " << nb_iter << " itérations" << endl;
            cout << "Nourriture rapportée à la fourmilliére = " << env.mat[env.Fy][env.Fx] << endl;
          }
          return 0;
        }
        break;
    }
  }
  // vérification si on a attendu suffisamment longtemps
  // (façon de faire absolument horrible, j'ai honte; mais faire "propre" me
  // demanderait trop de temps)
  const unsigned int attenteUS = ((clock() - time) * 1000000 / CLOCKS_PER_SEC);
  if (attenteUS < tempoAffichage)
  {
    //usleep(tempoAffichage - attenteUS);
    std::this_thread::sleep_for(std::chrono::microseconds(tempoAffichage - attenteUS));
  }
  //usleep(1000);
  std::this_thread::sleep_for(std::chrono::microseconds(1000));

  nb_iter++; // compte le nombre d'itérations
  return 1;
}
