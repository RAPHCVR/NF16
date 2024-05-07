#ifndef TP3_H // Vérifie que tp3.h n'est pas déjà inclus
#define TP3_H

// Déclaration des structures utilisées dans le graphe

// Structure pour représenter un sommet dans un graphe
typedef struct sommet {
    int indice;           // Identifiant unique du sommet
    struct sommet *suivant; // Pointeur vers le prochain sommet dans la liste des sommets du graphe
    struct voisin *voisins; // Pointeur vers la liste des voisins du sommet
} sommet;

// Structure pour représenter un voisin d'un sommet dans un graphe
typedef struct voisin {
    int indice;           // Identifiant du voisin
    struct voisin *suivant; // Pointeur vers le prochain voisin dans la liste
} voisin;

// Structure pour représenter un graphe complet
typedef struct graphe {
    struct sommet* s;    // Pointeur vers la liste des sommets du graphe
} graphe;

// Déclaration des fonctions pour interagir avec le graphe

//fonctions principales
graphe* creerGraphe(); // Créer un nouveau graphe vide
void creerSommet(graphe *g, int id); // Ajouter un nouveau sommet au graphe
sommet* rechercherSommet(graphe* g, int id); // Trouver un sommet par son identifiant dans le graphe
void ajouterArete(graphe *g, int id1, int id2); // Ajouter une arête bidirectionnelle entre deux sommets
graphe* construireGraphe(int N); // Construire un graphe avec N sommets
void afficherGraphe(graphe *g); // Afficher les sommets du graphe et leurs voisins
int rechercherDegre(graphe *g); // Trouver le degré maximal parmi tous les sommets du graphe
void supprimerSommet(graphe *g, int id); // Supprimer un sommet et toutes ses arêtes du graphe
int contientBoucle(graphe *g); // Vérifier si le graphe contient une boucle
void fusionnerSommet(graphe *g, int idSommet1, int idSommet2); // Fusionner deux sommets dans le graphe


// fonctions intermédiaires :
int rechercherVoisin(sommet* s, int id); // Vérifier si un sommet spécifique est un voisin
void ajouterVoisin(sommet* s, int id); // int nombresommets(graphe *g)
int nombresommets(graphe *g); // Retourner le nombre de sommet dans un graphe
void afficherSommet(sommet*s); // Afficher les informations concernant le sommet et leurs voisins
void supprimerVoisin(sommet *s, int id);// Supprimer un voisin d'un sommet

#endif