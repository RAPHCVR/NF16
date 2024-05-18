#include <stdio.h>
#include <stdlib.h>
#include "tp4.h"
#include <windows.h>


int main() {
    SetConsoleOutputCP(CP_UTF8);
    T_Arbre abr = NULL;
    abr = insererElement(abr, 8);
    abr = insererElement(abr, 10);
    abr = insererElement(abr, 3);
    abr = insererElement(abr, 9);
    abr = insererElement(abr, 4);
    abr = insererElement(abr, 7);
    abr = insererElement(abr, 1);
    abr = insererElement(abr, 2);
    abr = insererElement(abr, 6);
    abr = insererElement(abr, 5);
    /*abr = insererElement(abr, 11);*/
    afficherSommets(abr); // (5, 5) (10, 12) (14, 14) (16,16) (18, 18) (20, 20)
    printf("\n");
    //générer des tests avec cas limites pour vérifier la fusion des intervalles
    T_Sommet *sommet = rechercherElement(abr, 10);
    afficherElements(abr);
    printf("\n");
    supprimerElement(abr, 10);
    afficherSommets(abr); // (5, 5) (11, 12) (14, 14) (16,16) (18, 18) (20, 20)
    printf("\n");
    tailleMemoire(abr);
    return 0;
}

/*
int main() {
    SetConsoleOutputCP(CP_UTF8);
    T_Arbre arbre = NULL;
    int choix;
    int n, element;

    do {
        printf("\nMenu ABR par intervalles\n");
        printf("1. Insérer N éléments\n");
        printf("2. Rechercher un élément\n");
        printf("3. Afficher tous les sommets\n");
        printf("4. Afficher tous les éléments\n");
        printf("5. Supprimer un élément\n");
        printf("6. Afficher la taille en mémoire\n");
        printf("7. Quitter\n");
        printf("Choisissez une option : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1:
                printf("Combien d'éléments à insérer ? ");
                scanf("%d", &n);
                for (int i = 0; i < n; i++) {
                    printf("Element %d : ", i + 1);
                    scanf("%d", &element);
                    arbre = insererElement(arbre, element);
                }
                break;
            case 2:
                printf("Élément à rechercher : ");
                scanf("%d", &element);
                if (rechercherElement(arbre, element)) {
                    printf("Élément %d trouvé.\n", element);
                } else {
                    printf("Élément %d non trouvé.\n", element);
                }
                break;
            case 3:
                printf("Affichage des sommets de l'ABR : \n");
                afficherSommets(arbre);
                break;
            case 4:
                printf("Affichage de tous les éléments de l'ABR : \n");
                afficherElements(arbre);
                break;
            case 5:
                printf("Élément à supprimer : ");
                scanf("%d", &element);
                arbre = supprimerElement(arbre, element);
                break;
            case 6:
                tailleMemoire(arbre);
                break;
            case 7:
                libererArbre(arbre);
                printf("Au revoir !\n");
                break;
            default:
                printf("Option non valide. Veuillez réessayer.\n");
                break;
        }
    } while (choix != 7);

    return 0;
}
 */