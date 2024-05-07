typedef struct Sommet {
    int borninf;
    int bornsup;
    struct Sommet *filsGauche;
    struct Sommet *filsDroit;
} T_Sommet;

typedef T_Sommet* T_Arbre;

T_Sommet *creerSommet(int element);
T_Arbre insererElement(T_Arbre abr, int element);
void checkfusiongauche(T_Arbre abr, int bound, T_Arbre filsGauche);
void checkfusiondroit(T_Arbre abr, int bound, T_Arbre filsDroit);
void reattachParents(T_Arbre parent, T_Arbre toDetach);