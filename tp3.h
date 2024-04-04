//type sommet associé à une structure de liste chainée: un indice int, un pointeur vers le sommet suivant et un pointeur vers la liste des voisins
typedef struct sommet {
    int indice;
    struct sommet *suivant;
    struct voisin *voisins;
} sommet;


//un type voisin associé à une structure de liste chainée: un pointeur vers le sommet suivant de type voisin et un indice int
typedef struct voisin {
    int indice;
    struct voisin *suivant;
} voisin;


// type graphe associé à une structure représentant un pointeur d'une liste chaînées
typedef struct graphe {
    struct sommet* s;
} graphe;


//fonction qui crée un graphe vide
graphe* creerGraphe();

//fonction qui crée un nouveau sommet dans le graphe (l'utilisateur doit indiquer l'indice du sommet et également ses voisins)
void creerSommet(graphe *g, int id);

/* fonction qui recherche un sommet dans le graphe par son indice
 et renvoie un pointeur vers ce sommet s'il existe,sinon renvoie NULL */
int rechercherVoisin(sommet* s, int id);
sommet* rechercherSommet(graphe* g, int id);

//fonction qui ajoute une arête entre deux sommets d’identifiants id1 et id2
// on ajoute au sommet id1 le voisin id2 s'il ne l'est pas déjà
// on ajoute au sommet id2 le voisin id1 s'il ne l'est pas déjà

void ajouterArete(graphe *g, int id1, int id2);

// fonction permettant de construire un graphe

graphe* construireGraphe(int N);

/* fonction qui renvoie le degré maximal de tous les sommets du graphe (c'est-à-dire
le nombre maximal de voisins qu'un sommet possède).*/

int rechercherDegre(graphe *g);

/* fonction qui supprime un sommet du graphe.*/

void supprimerSommet(graphe *g, int id);

/*fonction qui vérifie si le graphe contient au moins une boucle et renvoie “1” si le
graphe contient une boucle, sinon renvoie “0 */

int contientBoucle(graphe *g);

/* fonction qui fusionne deux sommets du graphe (l’identifiant du nouveau sommet
sera celui du sommet qui a l’identifiant le plus bas).*/

void fusionnerSommet(graphe *g, int idSommet1, int idSommet2);