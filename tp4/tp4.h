#include <stdbool.h>

typedef struct Sommet {
    int borninf;
    int bornsup;
    struct Sommet *filsGauche;
    struct Sommet *filsDroit;
} T_Sommet;

typedef T_Sommet* T_Arbre;

typedef struct SommetArbreSimple {
    int valeur;
    struct SommetArbreSimple *filsGauche;
    struct SommetArbreSimple *filsDroit;
} T_SommetArbreSimple;

T_Sommet *creerSommet(int element);
T_Arbre insererElement(T_Arbre abr, int element);
// fonctions auxiliaires de insererElement
T_Arbre fusionAvecSousArbre(T_Arbre fils, T_Arbre parent, char dir);
T_Arbre mergeChildren(T_Arbre fils);

T_Sommet *rechercherElement(T_Arbre abr, int element);
void afficherSommets(T_Arbre abr);
void afficherElements(T_Arbre abr);
T_Arbre supprimerElement(T_Arbre abr, int element,bool* supprimé);
void tailleMemoire(T_Arbre abr);
// fonction auxiliaires de tailleMemoire
int tailleArbreIntervalles(T_Arbre abr);
int tailleArbreClassique(T_Arbre abr);

void libererArbre(T_Arbre abr);

