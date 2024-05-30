#include <stdio.h>
#include <stdlib.h>
#include "tp4.h"
#include <windows.h>
/*
int main() {
    SetConsoleOutputCP(CP_UTF8);
    T_Arbre abr = NULL;
    abr = insererElement(abr, 40);
    abr = insererElement(abr, 20);
    abr = insererElement(abr, 60);
    abr = insererElement(abr, 10);
    abr = insererElement(abr, 50);
    abr = insererElement(abr, 30);
    abr = insererElement(abr, 70);
    abr = insererElement(abr, 15);
    abr = insererElement(abr, 55);
    abr = insererElement(abr, 25);
    abr = insererElement(abr, 5);
    abr = insererElement(abr, 58);
    abr = insererElement(abr, 52);
    abr = insererElement(abr, 30);
    abr = insererElement(abr, 21);
    abr = insererElement(abr, 29);
    abr = insererElement(abr, 24);
    abr = insererElement(abr, 16);
    abr = insererElement(abr, 19);
    abr = insererElement(abr, 69);
    abr = insererElement(abr, 68);
    abr = insererElement(abr, 13);
    abr = insererElement(abr, 12);
    abr = insererElement(abr, 59);
    abr = insererElement(abr, 18);
    abr = insererElement(abr, 17);

    afficherSommets(abr);
    printf("\n");
    afficherElements(abr);
    printf("\n");
    T_Arbre noeud = rechercherElement(abr,70);
    supprimerElement(abr, 58);
    supprimerElement(abr, 60);
    supprimerElement(abr, 59);
    afficherSommets(abr);
    printf("\n");
    tailleMemoire(abr);
    return 0;
}
*/

int main() {
    SetConsoleOutputCP(CP_UTF8);
    T_Arbre arbre = NULL;

    arbre = insererElement(arbre, 40);
    arbre = insererElement(arbre, 20);
    arbre = insererElement(arbre, 60);
    arbre = insererElement(arbre, 10);
    arbre = insererElement(arbre, 50);
    arbre = insererElement(arbre, 30);
    arbre = insererElement(arbre, 70);
    arbre = insererElement(arbre, 15);
    arbre = insererElement(arbre, 55);
    arbre = insererElement(arbre, 25);
    arbre = insererElement(arbre, 5);
    arbre = insererElement(arbre, 58);
    arbre = insererElement(arbre, 52);
    arbre = insererElement(arbre, 30);
    arbre = insererElement(arbre, 21);
    arbre = insererElement(arbre, 29);
    arbre = insererElement(arbre, 24);
    arbre = insererElement(arbre, 16);
    arbre = insererElement(arbre, 19);
    arbre = insererElement(arbre, 69);
    arbre = insererElement(arbre, 68);
    arbre = insererElement(arbre, 13);
    arbre = insererElement(arbre, 12);
    arbre = insererElement(arbre, 59);
    arbre = insererElement(arbre, 18);
    arbre = insererElement(arbre, 17);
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
                bool *test = malloc(sizeof(bool));
                *test = false;
                arbre = supprimerElement(arbre, element, test);
                if (*test == false){
                    printf("Élément non supprimé\n");
                }
                else{
                    printf("Élément supprimé\n");
                }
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