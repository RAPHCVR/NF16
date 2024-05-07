#include "tp3.h" // Assurez-vous que ce fichier contient toutes les définitions et prototypes de fonctions mentionnés précédemment.
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

/*
int main() {
    printf("Debut des tests du systeme de gestion de graphes.\n");

    // Test 1: Création du graphe
    printf("\nTest 1: Creation du graphe\n");
    graphe *g = creerGraphe();
    if (g != NULL) {
        printf("Graphe cree avec succes.\n");
    } else {
        printf("Échec de la creation du graphe.\n");
        return -1;
    }

    // Test 2: Ajout de sommets
    printf("\nTest 2: Ajout de sommets\n");
    creerSommet(g, 1);
    creerSommet(g, 2);
    creerSommet(g, 4);
    creerSommet(g, 3);
    afficherGraphe(g);

    // Test 3: Ajout d'arêtes (incluant des cas limites comme ajouter des arêtes à des sommets qui n'existent pas)
    printf("\nTest 3: Ajout d'aretes\n");
    ajouterArete(g, 1, 2);
    ajouterArete(g, 2, 3);
    ajouterArete(g, 3, 4);
    ajouterArete(g, 4, 1); // Crée une boucle externe

    ajouterArete(g, 1, 5); // Cas limite: Le sommet 5 n'existe pas
    afficherGraphe(g);

    // Test 4: Création d'une boucle sur un sommet
    printf("\nTest 4: Creation d'une boucle sur le sommet 2\n");
    ajouterArete(g, 2, 2);
    afficherGraphe(g);

    // Test 5: Vérification de la présence de boucles
    printf("\nTest 5: Verification de la presence de boucles\n");
    printf(contientBoucle(g) ? "Le graphe contient au moins une boucle.\n" : "Le graphe ne contient pas de boucle.\n");

    // Test 6: Fusion de sommets (y compris des cas limites comme fusionner des sommets qui n'existent pas)
    printf("\nTest 6: Fusion des sommets 2 et 4\n");
    fusionnerSommet(g, 2, 4);
    afficherGraphe(g);
    printf("\nTest 6.1: Tenter de fusionner des sommets qui n'existent pas\n");
    fusionnerSommet(g, 99, 100); // Cas limite: Les sommets 99 et 100 n'existent pas
    afficherGraphe(g);

    // Test 7: Suppression de sommets
    printf("\nTest 7: Suppression du sommet 1\n");
    supprimerSommet(g, 1);
    afficherGraphe(g);

    printf("\nFin des tests du systeme de gestion de graphes.\n");
    return 0;
}

*/
//Libérer la mémoire en fin de programme
int main() {
    SetConsoleOutputCP(CP_UTF8);
    graphe *g = NULL;
    sommet *cur = NULL;
    voisin *vcur = NULL;
    voisin *vsupp = NULL;
    int choix, id, id1, id2, N;
    do {
        printf("\n--- Menu de gestion de graphe ---\n");
        printf("1. Creer un graphe vide\n");
        printf("2. Construire un graphe de N sommets\n");
        printf("3. Ajouter un sommet\n");
        printf("4. Ajouter une arete\n");
        printf("5. Afficher un graphe\n");
        printf("6. Donner le degre maximal du graphe\n");
        printf("7. Supprimer un sommet\n");
        printf("8. Verifier si le graphe contient une boucle\n");
        printf("9. Fusionner deux sommets\n");
        printf("10. Quitter\n");
        printf("Choisissez une option: ");
        scanf("%d", &choix);

        switch (choix) {
            case 1:
                g = creerGraphe();
                if (g != NULL) printf("Graphe vide cree avec succes.\n");
                else printf("Erreur lors de la creation du graphe.\n");
                break;
            case 2:
                printf("Entrez le nombre de sommets N: ");
                scanf("%d", &N);
                g = construireGraphe(N);
                break;
            case 3:
                if (g != NULL){
                do {
                    printf("Entrez l'identifiant du sommet a ajouter: ");
                    scanf("%d", &id);
                    if (rechercherSommet(g, id) != NULL) {
                        printf("le sommet [%d] est déjà présent ! veuillez choisir un autre indice \n ", id);
                    }
                }while(rechercherSommet(g, id) != NULL);
                creerSommet(g, id);
                }

                else {
                    printf("il faudra créer un graphe \n");
                }
                break;
            case 4:
                if (g != NULL && nombresommets(g)>=1) {
                    printf("Entrez l'identifiant du premier sommet: ");
                    scanf("%d", &id1);
                    printf("Entrez l'identifiant du deuxieme sommet: ");
                    scanf("%d", &id2);
                    ajouterArete(g, id1, id2);
                }
                else {
                    printf("il faudra créer un graphe ayant au moins un sommet \n");
                }
                break;

            case 5:
                afficherGraphe(g);
                break;
            case 6:
                if (rechercherDegre(g) == -1){
                    printf("il faudra créer un graphe \n");
                }
                else {
                    printf("Le degre maximal du graphe est: %d\n", rechercherDegre(g));
                }
                break;
            case 7:
                if (g != NULL) {
                    printf("Entrez l'identifiant du sommet a supprimer: ");
                    scanf("%d", &id);
                    supprimerSommet(g, id);
                }
                else{
                    printf("il faudra créer un graphe \n");
                }
                break;
            case 8:
                if (g != NULL) {
                    if (contientBoucle(g)) printf("Le graphe contient au moins une boucle.\n");
                    else printf("Le graphe ne contient pas de boucle.\n");
                }
                else{
                    printf("il faudra créer un graphe \n");
                }
                break;
            case 9:
                if (g != NULL && nombresommets(g)>=2) {
                    printf("Entrez l'identifiant du premier sommet a fusionner: ");
                    scanf("%d", &id1);
                    printf("Entrez l'identifiant du deuxième sommet a fusionner: ");
                    scanf("%d", &id2);
                    fusionnerSommet(g, id1, id2);
                }
                else{
                    printf("il faudra créer un graphe ayant au moins deux sommets \n");
                }
                break;
            case 10:
                if (g == NULL) break;
                cur = g->s;
                while (g != NULL && cur != NULL) {
                    g->s = g->s->suivant; // Déplacer le pointeur de sommet vers le prochain sommet
                    vcur = cur->voisins; // Initialiser le pointeur de voisin pour le sommet actuel
                    while (vcur != NULL) {
                        voisin *vsupp = vcur; // Sauvegarder le pointeur actuel
                        vcur = vcur->suivant; // Avancer vers le prochain voisin
                        printf("libération du voisin %d du sommet %d \n", vsupp->indice , cur->indice);
                        free(vsupp); // Libérer la mémoire du voisin actuel
                    }
                    printf("libération du sommet %d \n", cur->indice);
                    free(cur); // Libérer la mémoire du sommet actuel
                    cur = g->s; // Avancer vers le prochain sommet
                }
                printf("Libération du graphe \n");
                free(g);
                printf("Quitter.\n");
                break;
            default:
                printf("Option invalide. Veuillez choisir une option entre 1 et 10.\n");
        }
    } while (choix != 10);

    return 0;
}