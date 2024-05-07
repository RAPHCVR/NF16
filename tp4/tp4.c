#include "tp4.h"
#include <stdio.h>
#include <stdlib.h>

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
    if (abr == NULL)
        return creerSommet(element);

    // Check if the element can be merged into this node
    if (element == abr->borninf - 1) {
        abr->borninf = element;
        checkfusiongauche(abr, abr->borninf, abr->filsGauche);
    } else if (element == abr->bornsup + 1) {
        abr->bornsup = element;
        checkfusiondroit(abr, abr->bornsup, abr->filsDroit);
    } else if (element < abr->borninf - 1) {
        abr->filsGauche = insererElement(abr->filsGauche, element);
    } else if (element > abr->bornsup + 1) {
        abr->filsDroit = insererElement(abr->filsDroit, element);
    }
    return abr;
}

void checkfusiongauche(T_Arbre abr, int bound, T_Arbre filsGauche) {
    if (!filsGauche) return;

    // Parcourir récursivement tout le sous-arbre gauche
    checkfusiongauche(abr, bound, filsGauche->filsGauche);
    checkfusiongauche(abr, bound, filsGauche->filsDroit);

    // Vérification pour la fusion
    if (filsGauche->bornsup + 1 == bound) {
        abr->borninf = filsGauche->borninf;

        // Gérer les liens de l'arbre
        if (abr->filsGauche == filsGauche) {
            abr->filsGauche = (filsGauche->filsGauche) ? filsGauche->filsGauche : filsGauche->filsDroit;
        } else {
            // Trouvez le parent du current et ajustez les liens
            reattachParents(abr->filsGauche, filsGauche);
        }

        free(filsGauche);
    }
}

void reattachParents(T_Arbre parent, T_Arbre toDetach) {
    if (parent->filsGauche == toDetach) {
        parent->filsGauche = toDetach->filsGauche ? toDetach->filsGauche : toDetach->filsDroit;
    } else if (parent->filsDroit == toDetach) {
        parent->filsDroit = toDetach->filsGauche ? toDetach->filsGauche : toDetach->filsDroit;
    } else {
        if (parent->filsGauche) reattachParents(parent->filsGauche, toDetach);
        if (parent->filsDroit) reattachParents(parent->filsDroit, toDetach);
    }
}

void checkfusiondroit(T_Arbre abr, int bound, T_Arbre filsDroit) {
    if (!filsDroit) return;

    // Parcourir récursivement tout le sous-arbre droit
    checkfusiondroit(abr, bound, filsDroit->filsGauche);
    checkfusiondroit(abr, bound, filsDroit->filsDroit);

    // Vérification pour la fusion
    if (filsDroit->borninf - 1 == bound) {
        abr->bornsup = filsDroit->bornsup;

        // Gérer les liens de l'arbre
        if (abr->filsDroit == filsDroit) {
            abr->filsDroit = (filsDroit->filsDroit) ? filsDroit->filsDroit : filsDroit->filsGauche;
        } else {
            // Trouvez le parent du current et ajustez les liens
            reattachParents(abr->filsDroit, filsDroit);
        }

        free(filsDroit);
    }
}