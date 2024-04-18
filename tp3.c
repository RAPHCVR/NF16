#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include "tp3.h"

// Créer un nouveau graphe vide
graphe* creerGraphe() {
    graphe* g = (graphe*)malloc(sizeof(graphe));
    if (!g) {
        printf("Allocation memoire echouee.\n");
        return NULL;
    }
    g->s = NULL;
    return g;
}

// Modif rechercher sommet
// Rechercher un sommet dans le graphe par son indice
sommet* rechercherSommet(graphe *g, int id){
    if(nombresommets(g) == 0) return NULL;
    sommet *tmp = g->s;
    while (tmp != NULL && tmp->indice != id) {
        tmp = tmp->suivant;
    }
    if (tmp == NULL || tmp->indice != id) {
        printf("le sommet [%d] n'existe pas \n",id);
        return NULL;
    }
    return tmp;
}

// Rechercher si un sommet est voisin par son id
int rechercherVoisin(sommet* s, int id){
    voisin* courant = s->voisins;
    while(courant != NULL && courant->indice != id){
        courant = courant->suivant;
    }
    if (courant == NULL || courant->indice != id) {
        return 0;
    }
    return 1;
}

// Ajouter un voisin à un sommet de façon à maintenir la liste des voisins triée
void ajouterVoisin(sommet* s, int id) {
    voisin **ptr = &(s->voisins), *nouveauVoisin;

    // Trouver la bonne position pour l'insertion tout en gardant la liste triée
    while (*ptr != NULL && (*ptr)->indice < id) {
        ptr = &((*ptr)->suivant);
    }

    // Vérifier l'existence pour éviter les doublons
    if (*ptr == NULL || (*ptr)->indice > id) {
        nouveauVoisin = (voisin*)malloc(sizeof(voisin));
        if (!nouveauVoisin) {
            printf("Echec de l'allocation memoire pour le nouveau voisin.\n");
            return;
        }

        // Initialiser et insérer le nouveau voisin
        nouveauVoisin->indice = id;
        nouveauVoisin->suivant = *ptr;
        *ptr = nouveauVoisin;
    }
}

// Ajouter une arête entre deux sommets en s'assurant qu'une arête bidirectionnelle est créée
void ajouterArete(graphe *g, int id1, int id2){
    sommet* s1 = rechercherSommet(g, id1);
    sommet* s2 = rechercherSommet(g, id2);

    // Assurer l'existence des deux sommets et éviter les doublons dans les liens
    if(s1 && s2){
        if(!rechercherVoisin(s1, id2)){
            ajouterVoisin(s1, id2);
        }
        if(!rechercherVoisin(s2, id1)){
            ajouterVoisin(s2, id1);
        }
    } else {
        printf("L'un des deux sommets n'est pas present dans le graphe.\n");
    }
}
// Retourner le nombre de sommet dans un graphe
int nombresommets(graphe *g){
    int i = 0;
    // on parcourt la liste de sommets et on incrémente à chaque itération
    for (sommet* s = g->s; s != NULL ; s = s->suivant){
        i++;
    }
    return i;
};

// Créer un nouveau sommet dans le graphe avec insertion triée par son indice
void creerSommet(graphe *g, int id) {
    sommet *nouveauSommet = (sommet*)malloc(sizeof(sommet));
    if (!nouveauSommet) {
        printf("Allocation memoire echouee.\n");
        return;
    }

    // Initialisation du nouveau sommet
    nouveauSommet->indice = id;
    nouveauSommet->voisins = NULL;
    nouveauSommet->suivant = NULL;

    // Insertion triée du nouveau sommet
    if (g->s == NULL || id < g->s->indice) {
        nouveauSommet->suivant = g->s;
        g->s = nouveauSommet;
    } else {
        sommet *actuel = g->s;
        while (actuel->suivant != NULL && actuel->suivant->indice < id) {
            actuel = actuel->suivant;
        }

        nouveauSommet->suivant = actuel->suivant;
        actuel->suivant = nouveauSommet;
    }
    // insertion des voisins
    int nbvoisins;
    // on vérifie que le nombre rentré ne dépasse pas le nombre d'arêtes possibles
    do {
        printf("Entrez le nombre de voisins que vous voulez entrer : ");
        scanf("%d",&nbvoisins);
        if (nbvoisins <0){
            printf("Erreur ! Veuillez saisir un entier positif \n\n");
        }
        if (nbvoisins > nombresommets(g)){
            printf("Erreur ! le nombre de voisins ne doit pas dépasser %d \n\n",nombresommets(g));
        }
    }while (nbvoisins<0 || nbvoisins > nombresommets(g));
    sommet* voisin;

    for(int i = 0; i<nbvoisins; i++){
        int indv;
        do {
            printf("Entrez l'indice du sommet voisin n°%d: ",i+1);
            scanf("%d",&indv);
            voisin = rechercherSommet(g,indv);
            if (nbvoisins <=0){
                printf("sommet non présent dans le graphe \n");
            }
        } while(voisin == NULL);
        ajouterArete(g, nouveauSommet->indice, voisin->indice);
    }
    afficherGraphe(g);
}

// Construire un graphe avec N sommets, en demandant les indices à l'utilisateur
graphe* construireGraphe(int N) {
    graphe *g = creerGraphe();
    if (!g) {
        return NULL;
    }

    int id;
    for (int i = 0; i < N; i++) {
        // On vérifie si le sommet que l'on veut insérer est déjà présent dans le graphe
        do {
            printf("Indiquez l'indice du sommet n° %d: ", i + 1);
            scanf("%d", &id); // Remarque : la gestion des entrées non valides est ignorée ici pour la simplicité
            if(rechercherSommet(g,id)!=NULL){
                printf("le sommet [%d] est déjà présent ! veuillez choisir un autre indice \n ",id);
            }
        }while(rechercherSommet(g,id)!= NULL && nombresommets(g)!= 0);
        creerSommet(g, id);
    }

    return g;
}

void afficherSommet(sommet*s){
    printf("Sommet [%d] : ", s->indice);
    voisin *courantVoisin = s->voisins;
    while (courantVoisin != NULL) {
        printf("[%d] -> ", courantVoisin->indice);
        courantVoisin = courantVoisin->suivant;
    }
    printf("NULL\n");
}

// Afficher les informations du graphe, telles que les sommets et leurs voisins

void afficherGraphe(graphe *g) {
    if (g == NULL) {
        printf("Il faudra créer un graphe.\n");
        return;
    }
    if (g->s == NULL) {
        printf("Le graphe est vide.\n");
        return;
    }
    sommet *courantSommet = g->s;
    while (courantSommet->suivant != NULL) {
        afficherSommet(courantSommet);
        printf("| \n");
        printf("v \n");

        courantSommet = courantSommet->suivant;
    }
    afficherSommet(courantSommet);
}

// Calculer le degré maximal parmi tous les sommets du graphe
int rechercherDegre(graphe *g) {
    if (g == NULL) {
        return -1;
    }
    if (g->s == NULL) {
        return 0; // Graphe vide a un degré de 0
    }
    int degreMax = 0;
    for (sommet *cur = g->s; cur != NULL; cur = cur->suivant) {
        int degre = 0;
        for (voisin *v = cur->voisins; v != NULL; v = v->suivant) {
            ++degre;
        }
        if (degre > degreMax) {
            degreMax = degre; // Mise à jour du degré maximal trouvé
        }
    }
    return degreMax;
}

// Supprimer un sommet du graphe, y compris toutes ses arêtes associées
void supprimerVoisin(sommet *s, int id){
    voisin *c = s->voisins;
    voisin *p = s->voisins;
    while (c != NULL && c->indice != id) {
        p = c;
        c = c->suivant;
    }
    if (c == NULL) {
        printf("Sommet [%d] n'existe pas.\n", id);
        return;
    } else if (p == c) {
        s->voisins = c->suivant;
    } else {
        p->suivant = c->suivant;
        c->suivant = NULL;
    }
    free(c);
}

void supprimerSommet(graphe *g, int id) {
    if (g == NULL) {
        printf("Il faudra créer un graphe.\n");
        return;
    }
    if (g->s == NULL) {
        printf("Le graphe est vide.\n");
        return;
    }
    else {
        sommet *c = g->s;
        sommet *p = g->s;
        while (c != NULL && c->indice != id) {
            p = c;
            c = c->suivant;
        }
        if (c == NULL) {
            printf("Sommet [%d] n'existe pas.\n", id);
            return;
        } else if (p == c) {
            g->s = c->suivant;
        } else {
            p->suivant = c->suivant;
            c->suivant = NULL;
        }
        voisin *vcur = c->voisins;
        voisin *vsupp;
        while (vcur != NULL) {
            vsupp = vcur;
            vcur = vcur->suivant;
            free(vsupp);
        }
        free(c);
        for (sommet *s = g->s; s != NULL; s = s->suivant) {
            supprimerVoisin(s, id);
        }
    }
}


// Vérifier si le graphe contient au moins une boucle
int contientBoucle(graphe *g) {
    if (g->s == NULL) {
        return 0; // Aucune boucle possible dans un graphe vide
    }

    for (sommet *s = g->s; s != NULL; s = s->suivant) {
        if (rechercherVoisin(s, s->indice)) {
            return 1; // Boucle trouvée
        }
    }
    return 0; // Aucune boucle trouvée
}

//Modif la création de la liste des voisins fusionée

// Fusionner deux sommets du graphe en conservant le sommet avec le plus petit indice
void fusionnerSommet(graphe *g, int idSommet1, int idSommet2) {
    // Faire en sorte que idSommet1 est le plus petit pour simplifier la logique
    if (idSommet2 < idSommet1) {
        int temp = idSommet1;
        idSommet1 = idSommet2;
        idSommet2 = temp;
    }

    if (idSommet1 == idSommet2) {
        printf("Les indices de sommets sont identiques. Fusion inutile.\n");
        return;
    }

    sommet* s1 = rechercherSommet(g, idSommet1);
    sommet* s2 = rechercherSommet(g, idSommet2);
    if (!s1 || !s2) {
        printf("L'un des sommets n'existe pas.\n");
        return;
    }

    // Vérification de la présence d'une boucle sur l'ancien sommet
    bool boucleSurAncienSommet = rechercherVoisin(s2, idSommet2);

    // Transférer les voisins de s2 à s1, en évitant les duplications
    voisin *v = s2->voisins;
    while (v) {
        if (v->indice != idSommet1 && !rechercherVoisin(s1, v->indice)) {
            ajouterVoisin(s1, v->indice);
        }
        v = v->suivant;
    }

    // Si s2 avait une boucle, vérifier si s1 en a besoin
    if (boucleSurAncienSommet && !rechercherVoisin(s1, idSommet1)) {
        ajouterVoisin(s1, idSommet1);
    }

    // Parcours des sommets pour actualiser les références suite à la fusion.
    for (sommet *cur = g->s; cur; cur = cur->suivant) {
        // Exclusion du sommet conservé de la mise à jour.
        if (cur->indice != idSommet1) {
            voisin **vp = &(cur->voisins);
            // Exploration séquentielle des voisins du sommet courant.
            while (*vp) {
                // Suppression de la référence vers l'ancien sommet (idSommet2).
                if ((*vp)->indice == idSommet2) {
                    voisin *obsolete = *vp;
                    *vp = (*vp)->suivant; // Déréférencement de l'ancien voisin.
                    free(obsolete); // Libération de la mémoire associée.

                    // Ajout d'une référence vers le sommet fusionné (idSommet1) si nécessaire.
                    if (!rechercherVoisin(cur, idSommet1)) {
                        ajouterVoisin(cur, idSommet1);
                    }
                } else {
                    vp = &((*vp)->suivant); // Passage au voisin suivant si non concerné.
                }
            }
        }
    }

    // Supprimer le sommet s2 du graphe
    supprimerSommet(g, idSommet2);
}