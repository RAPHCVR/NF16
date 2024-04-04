#include <stdlib.h>
#include <stdio.h>
#include "tp3.h"

graphe* creerGraphe() {
    graphe* g = (graphe*)malloc(sizeof(graphe));
    if (!g) {
        printf("Allocation mémoire échouée.\n");
        return NULL;
    }
    g->s = NULL;
    return g;
}
//fonction qui recherche un sommet dans le graphe par son indice
sommet* rechercherSommet(graphe *g, int id){
    sommet *tmp = g->s;
    while (tmp != NULL && tmp->indice != id) {
        tmp = tmp->suivant;
    }
    return tmp;
}

int rechercherVoisin(sommet* s, int id){
    voisin* courant = s->voisins;
    while(courant != NULL && courant->indice != id){
        courant = courant->suivant;
    }
    if(courant == NULL){
        return 0;
    }
    return 1;
}


void ajouterVoisin(voisin* v, int id){
    if(!v){
        v = (voisin*)malloc(sizeof(voisin));
        v->indice = id;
    }
    else{
        voisin* courant = v;
        voisin* precedent = NULL;
        while(courant->indice < id && courant->suivant != NULL){
            precedent = courant;
            courant = courant->suivant;
        }
        voisin* nouveau = (voisin*)malloc(sizeof(voisin));
        nouveau->indice = id;
        if(v->suivant != NULL){
            nouveau->suivant = courant;
            precedent->suivant = nouveau;
        }
        else {
            courant->suivant = nouveau;
        }

    }
}
//fonction qui ajoute une arrête entre deux sommets (qui s'ajoutent mutuellement dans leur liste de voisins)
void ajouterArete(graphe *g, int id1, int id2){
    if(!g){
        printf("graphe vide");
    }
    else{
        sommet* s1 = rechercherSommet(g,id1);
        sommet* s2 = rechercherSommet(g,id2);
        if(!s1 && !s2){
            if(rechercherVoisin(s1,id2) == 0){

            }
        }

    }
}


//fonction qui crée un nouveau sommet dans le graphe (l'utilisateur doit indiquer l'indice du sommet et également ses voisins)
void creerSommet(graphe *g, int id) {
    sommet *nouveauSommet = (sommet*)malloc(sizeof(sommet));
    if (!nouveauSommet) {
        printf("Allocation mémoire échouée.\n");
        return;
    }
    nouveauSommet->indice = id;
    nouveauSommet->voisins = NULL; // Pas de voisins ajoutés pour l'instant
    nouveauSommet->suivant = NULL;

    // Insertion en fin de liste pour un graphe vide
    if (g->s == NULL) {
        g->s = nouveauSommet;
    } else {
        sommet *tmp = g->s;
        sommet *precedent = NULL;
        while (tmp->indice < id && tmp->suivant != NULL) {
            precedent = tmp;
            tmp = tmp->suivant;
        }
        if (tmp->indice == id) {
            printf("Le sommet [%d] existe déjà.\n", id);
            free(nouveauSommet);
            return;
        }
        if (precedent == NULL) {
            nouveauSommet->suivant = g->s;
            g->s = nouveauSommet;
        } else {
            nouveauSommet->suivant = tmp;
            precedent->suivant = nouveauSommet;
        }
    }

    char rep;
    printf("Voulez-vous ajouter des voisins à ce sommet ? (o/n) ");
    scanf(" %c", &rep);
    if (rep == 'o') {
        int idVoisin;
        do {
            printf("Indiquez l'indice du voisin: ");
            scanf("%d", &idVoisin);
            ajouterArete(g, id, idVoisin);
            printf("Voulez-vous ajouter un autre voisin ? (o/n) ");
            scanf(" %c", &rep);
        } while (rep == 'o');
    }
}

// fonction permettant de construire un graphe
graphe* construireGraphe(int N) {
    graphe *g = creerGraphe();
    if (!g) {
        return NULL;
    }
    int id;
    for (int i = 0; i < N; i++) {
        printf("Indiquez l'indice du sommet: ");
        scanf("%d", &id);
        creerSommet(g, id);
    }
    return g;
}

//fonction qui affiche un graphe
void afficherGraphe(graphe *g) {
    if (g == NULL || g->s == NULL) {
        printf("Le graphe est vide.\n");
        return;
    }
    sommet *courantSommet = g->s;
    while (courantSommet != NULL) {
        printf("Sommet [%d] : ", courantSommet->indice);
        voisin *courantVoisin = courantSommet->voisins;
        if (courantVoisin == NULL) {
            printf("Pas de voisins");
        }
        while (courantVoisin != NULL) {
            printf("[%d]", courantVoisin->indice);
            if (courantVoisin->suivant != NULL) {
                printf(" -> ");
            } else {
                printf(" -> NULL");
            }
            courantVoisin = courantVoisin->suivant;
        }
        printf("\n");
        courantSommet = courantSommet->suivant;
    }
}

//fonction qui renvoie le degré maximal de tous les sommets du graphe

int rechercherDegre(graphe *g) {
    if (g.s == NULL) {
        return 0;
    }
    int degreMax = 0;
    sommet *courantSommet = g.s;
    while (courantSommet != NULL) {
        int degre = 0;
        voisin *courantVoisin = courantSommet->voisins;
        while (courantVoisin != NULL) {
            degre++;
            courantVoisin = courantVoisin->suivant;
        }
        if (degre > degreMax) {
            degreMax = degre;
        }
        courantSommet = courantSommet->suivant;
    }
    return degreMax;
}

//fonction qui supprime un sommet du graphe

void supprimerSommet(graphe *g, int id) {
    if (g == NULL || g->s == NULL) {
        printf("Le graphe est vide.\n");
        return;
    }
    sommet *courantSommet = g->s;
    sommet *precedent = NULL;
    while (courantSommet != NULL && courantSommet->indice != id) {
        precedent = courantSommet;
        courantSommet = courantSommet->suivant;
    }
    if (courantSommet == NULL) {
        printf("Le sommet [%d] n'existe pas.\n", id);
        return;
    }
    if (precedent == NULL) {
        g->s = courantSommet->suivant;
    } else {
        precedent->suivant = courantSommet->suivant;
    }
    free(courantSommet);
    courantSommet = g->s;
    while (courantSommet != NULL) {
        voisin *courantVoisin = courantSommet->voisins;
        voisin *precedentVoisin = NULL;
        while (courantVoisin != NULL && courantVoisin->indice != id) {
            precedentVoisin = courantVoisin;
            courantVoisin = courantVoisin->suivant;
        }
        if (courantVoisin != NULL) {
            if (precedentVoisin == NULL) {
                courantSommet->voisins = courantVoisin->suivant;
            } else {
                precedentVoisin->suivant = courantVoisin->suivant;
            }
            free(courantVoisin);
        }
        courantSommet = courantSommet->suivant;
    }
}

//fonction qui vérifie si le graphe contient au moins une boucle, avec la fonction rechercher voisins

int contientBoucle(graphe *g) {
    if (g == NULL || g->s == NULL) {
        return 0;
    }
    sommet *courantSommet = g->s;
    while (courantSommet != NULL) {
        if (rechercherVoisin(courantSommet, courantSommet->indice)) {
            return 1;
        } else {
            courantSommet = courantSommet->suivant;
        }
        courantSommet = courantSommet->suivant;
    }
    return 0;
}