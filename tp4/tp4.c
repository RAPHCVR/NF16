#include "tp4.h"
#include <stdio.h>
#include <stdlib.h>

// Crée un nouveau sommet avec l'élément donné.
T_Sommet *creerSommet(int element) {
    T_Sommet *nouveauSommet = (T_Sommet *)malloc(sizeof(T_Sommet));
    if (nouveauSommet != NULL) {
        nouveauSommet->borninf = nouveauSommet->bornsup = element;
        nouveauSommet->filsGauche = NULL;
        nouveauSommet->filsDroit = NULL;
    }
    else{
        printf("Erreur lors de la creation du sommet\n");
    }
    return nouveauSommet;
}

/*
Nous avons ici l'objectif de concevoir un arbre binaire de recherche qui représente de manière plus compacte un ensemble d'entiers distincts. Plutôt que d'attribuer à chaque nœud une valeur individuelle, nous utilisons des intervalles pour couvrir plusieurs valeurs entières consécutives. Chaque nœud de l'arbre représente un tel intervalle, défini par sa borne inférieure et sa borne supérieure.

Pour ce faire, lors de l'insertion d'un nouvel élément, nous devons prendre en compte deux possibilités :

    Si cet élément ne s'insère dans aucun intervalle existant et qu'il est supérieur à la borne supérieure du nœud actuel, nous l'ajoutons comme un enfant droit.
    Si cet élément est inférieur à la borne inférieure du nœud actuel, nous l'ajoutons comme un enfant gauche.
    Si l'élément s'insère dans un intervalle existant, nous ajustons les bornes inférieure ou supérieure en conséquence. Cela signifie que nous parcourons l'arbre jusqu'à trouver l'intervalle qui contient ou pourrait contenir l'élément à insérer.

Pour clarifier :

    Si un élément de l'ensemble n'est pas consécutif à un autre, il sera représenté par un nœud où la borne inférieure et la borne supérieure sont égales à cet élément.
    Si deux nœuds représentent des intervalles adjacents, alors soit la borne supérieure du premier nœud plus un est strictement inférieure à la borne inférieure du second nœud, soit la borne supérieure du second nœud plus un est strictement inférieure à la borne inférieure du premier nœud. Dans ce cas, les deux nœuds peuvent être fusionnés en un seul nœud, où la borne inférieure est le minimum des bornes inférieures des deux nœuds et la borne supérieure est le maximum des bornes supérieures des deux nœuds.
*/

T_Arbre insererElement(T_Arbre abr, int element) {
    // Cas de base: Si l'ABR est vide, créez un nouveau sommet avec l'élément.
    if (abr == NULL)
        return creerSommet(element);

    // Étend l'intervalle actuel si l'élément est adjacent à cet intervalle.
    if (element == abr->borninf - 1) {
        abr->borninf = element;  // Étendre l'intervalle vers la gauche.
        // Possiblement fusionne avec le sous-arbre gauche pour maintenir les propriétés de l'arbre.
        abr->filsGauche = fusionAvecSousArbre(abr->filsGauche, abr, 'L');
    } else if (element == abr->bornsup + 1) {
        abr->bornsup = element;  // Étend l'intervalle vers la droite.
        // Possiblement fusionne avec le sous-arbre droit pour maintenir les propriétés de l'arbre.
        abr->filsDroit = fusionAvecSousArbre(abr->filsDroit, abr, 'R');
    }
        // Si l'élément est en dehors de l'intervalle à gauche, récursivement insérer dans le sous-arbre gauche.
    else if (element < abr->borninf - 1) {
        abr->filsGauche = insererElement(abr->filsGauche, element);
    }
        // Si l'élément est en dehors de l'intervalle à droite, récursivement insérer dans le sous-arbre droit.
    else if (element > abr->bornsup + 1) {
        abr->filsDroit = insererElement(abr->filsDroit, element);
    }
    return abr;
}

T_Arbre fusionAvecSousArbre(T_Arbre fils, T_Arbre parent, char dir) {
    // Si le sous-arbre est nul, aucune fusion n'est nécessaire.
    if (!fils) return NULL;

    // Vérifie récursivement la possibilité de fusionner les sous-sous-arbres.
    fils->filsGauche = fusionAvecSousArbre(fils->filsGauche, parent, dir);
    fils->filsDroit = fusionAvecSousArbre(fils->filsDroit, parent, dir);

    // Vérifie si les conditions pour une fusion sont remplies, selon la direction spécifiée.
    if ((dir == 'L' && fils->bornsup + 1 == parent->borninf) ||
        (dir == 'R' && fils->borninf - 1 == parent->bornsup)) {
        // Ajuster l'intervalle du parent pour inclure celui du fils.
        if (dir == 'L') parent->borninf = fils->borninf;
        if (dir == 'R') parent->bornsup = fils->bornsup;

        // Fusionner les enfants du noeud 'fils' et libérer 'fils'.
        T_Arbre temp = mergeChildren(fils);
        free(fils);
        return temp;
    }
    return fils;
}

//refaire la logique ici
T_Arbre mergeChildren(T_Arbre node) {
    // Retourne le sous-arbre non nul, s'il existe. Retourne NULL si les deux enfants sont nuls.
    return node->filsGauche ? node->filsGauche : node->filsDroit;
}

// Recherche un élément dans l'ABR.
T_Sommet *rechercherElement(T_Arbre abr, int element) {
    // Vérifie si le sous-arbre courant est nul, ce qui signifie que l'élément n'a pas été trouvé.
    if (abr == NULL) return NULL;

    // Vérifie si l'élément se trouve entre les bornes de l'intervalle du sommet courant.
    // Si oui, retourne le sommet courant car l'élément est contenu dans cet intervalle.
    if (element >= abr->borninf && element <= abr->bornsup) return abr;

    // Si l'élément est inférieur à la borne inférieure de l'intervalle du sommet courant,
    // chercher récursivement dans le sous-arbre gauche.
    if (element < abr->borninf) return rechercherElement(abr->filsGauche, element);

    // Si l'élément est supérieur à la borne supérieure de l'intervalle du sommet courant,
    // chercher récursivement dans le sous-arbre droit.
    return rechercherElement(abr->filsDroit, element);
}

//Affiche tous les sommets de l'arbre triés par ordre croissant en faisant un parcours infixe de l'arbre
void afficherSommets(T_Arbre abr) {
    if (abr != NULL) {
        afficherSommets(abr->filsGauche);
        printf("[%d; %d] ", abr->borninf, abr->bornsup);
        afficherSommets(abr->filsDroit);
    }
}

//Affiche tous les éléments de l'arbre triés par ordre croissant
void afficherElements(T_Arbre abr) {
    if (abr != NULL) {
        afficherElements(abr->filsGauche);
        for (int i = abr->borninf; i <= abr->bornsup; i++) {
            printf("%d ", i);
        }
        afficherElements(abr->filsDroit);
    }
}

// Supprime un élément de l'ABR.
T_Arbre supprimerElement(T_Arbre abr, int element) {
    if (abr == NULL) return NULL;

    if (element < abr->borninf) {
        abr->filsGauche = supprimerElement(abr->filsGauche, element);
    } else if (element > abr->bornsup) {
        abr->filsDroit = supprimerElement(abr->filsDroit, element);
    } else {
        // L'élément est à l'intérieur de l'intervalle de ce nœud.
        if (element == abr->borninf && element == abr->bornsup) {
            // L'interval est exactement l'élément, on supprime ce nœud.
            T_Arbre temp = mergeChildren(abr);
            free(abr);
            return temp;
        } else if (element == abr->borninf) {
            // L'élément est à la borne inférieure de l'intervalle.
            abr->borninf++;
        } else if (element == abr->bornsup) {
            // L'élément est à la borne supérieure de l'intervalle.
            abr->bornsup--;
        } else {
            // L'élément est au milieu de l'intervalle, on doit diviser l'intervalle.
            T_Sommet *nouveauSommet = creerSommet(element + 1);
            nouveauSommet->bornsup = abr->bornsup;
            abr->bornsup = element - 1;

            // Insertion du nouveau sommet dans l'arbre.
            nouveauSommet->filsDroit = abr->filsDroit;
            abr->filsDroit = nouveauSommet;
        }
    }

    return abr;
}

// Affiche la taille de l'ABR par intervalles et la taille d'un ABR classique.
void tailleMemoire(T_Arbre abr) {
    int tailleABRIntervalles = tailleArbreIntervalles(abr);
    int tailleABRClassique = tailleArbreClassique(abr);
    int octetsGagnes = tailleABRClassique - tailleABRIntervalles;

    printf("Taille (octets) de l'ABR par intervalles: %d\n", tailleABRIntervalles);
    printf("Taille (octets) d'un ABR classique: %d\n", tailleABRClassique);
    printf("Nombre d'octets gagnés: %d\n", octetsGagnes);
}

// Calcul de la taille occupée par l'ABR avec intervalles.
int tailleArbreIntervalles(T_Arbre abr) {
    if (abr == NULL) {
        return 0;
    }
    return sizeof(*abr) + tailleArbreIntervalles(abr->filsGauche) + tailleArbreIntervalles(abr->filsDroit);
}

// Calcul de la taille qu'occuperait cet ABR s'il était représenté comme un ABR classique.
int tailleArbreClassique(T_Arbre abr) {
    if (abr == NULL) {
        return 0;
    }
    int tailleThisNode = (abr->bornsup - abr->borninf + 1) * sizeof(T_SommetArbreSimple);
    return tailleThisNode + tailleArbreClassique(abr->filsGauche) + tailleArbreClassique(abr->filsDroit);
}

// Libère la mémoire allouée pour l'ABR.
void libererArbre(T_Arbre abr) {
    if (abr != NULL) {
        libererArbre(abr->filsGauche);
        libererArbre(abr->filsDroit);
        free(abr);
    }
}