# Rapport de TP - NF16 TP4 - Arbres Binaires de Recherche

**Auteur** : Raphaël CHAUVIER, Yassine ZGHAL

**Date** : 18/05/2024

## Introduction

Le but de ce TP est de représenter un ensemble d’entiers distincts en utilisant une structure d'arbre binaire de recherche (ABR) optimisée pour économiser la mémoire. Plutôt que de stocker chaque entier individuellement, les arbres binaires de recherche utilisés dans ce TP stockent des intervalles d'entiers consécutifs dans chaque nœud.

## A. Structures de données

### Structures implémentées

- **T_Sommet** : Représente un nœud de l'ABR avec des bornes inférieure et supérieure ainsi que des pointeurs vers les fils gauche et droit.
- **T_Arbre** : Représente un arbre binaire de recherche, qui est simplement un pointeur vers un T_Sommet.

## B. Fonctions de base

### 1. Création d'un sommet
La fonction crée un nouveau sommet avec un élément donné.
- `T_Sommet *creerSommet(int element)`

### 2. Insertion d'un élément
La fonction insère un élément dans l'ABR en ajustant les intervalles ou en créant de nouveaux nœuds si nécessaire.
- `T_Arbre insererElement(T_Arbre abr, int element)`

### 3. Recherche d'un élément
La fonction recherche un élément dans l'ABR et renvoie un pointeur vers le sommet contenant l’intervalle correspondant.
- `T_Sommet *rechercherElement(T_Arbre abr, int element)`

### 4. Affichage des sommets
La fonction affiche tous les sommets de l'ABR triés par ordre croissant.
- `void afficherSommets(T_Arbre abr)`

### 5. Affichage des éléments
La fonction affiche tous les éléments de l'ABR triés par ordre croissant.
- `void afficherElements(T_Arbre abr)`

### 6. Suppression d'un élément
La fonction supprime un élément de l'ABR en prenant soin de gérer les intervalles correctement.
- `T_Arbre supprimerElement(T_Arbre abr, int element)`

### 7. Gestion de la mémoire
Affiche la taille de l'ABR ainsi que l'économie de mémoire comparée à une représentation classique.
- `void tailleMemoire(T_Arbre abr)`

### Fonctions utilitaires

- `int tailleArbreIntervalles(T_Arbre abr)` : Calcul de la taille de l'ABR en utilisant des intervalles.
- `int tailleArbreClassique(T_Arbre abr)` : Calcul de la taille qu'occuperait l'ABR s’il était représenté classiquement.
- `void libererArbre(T_Arbre abr)` : Libération de la mémoire allouée pour l'ABR.

## C. Programme Principal

Le programme principal propose un menu interactif pour manipuler l'ABR. Le menu offre les options suivantes :
1. Insérer N éléments
2. Rechercher un élément
3. Afficher tous les sommets
4. Afficher tous les éléments
5. Supprimer un élément
6. Afficher la taille mémoire
7. Quitter (avec libération de la mémoire)

## Conclusion

Ce TP a permis de représenter efficacement un ensemble d'entiers distincts en utilisant une structure d'arbre binaire de recherche avec des intervalles. Cette représentation optimise l'utilisation de la mémoire tout en conservant les propriétés des ABR.

**Complexités des fonctions :**
- `creerSommet` : O(1)
- `insererElement` : O(log N) pour un arbre équilibré, O(N) dans le pire des cas. 
- `rechercherElement` : O(log N) pour un arbre équilibré, O(N) dans le pire des cas.
- `afficherSommets` et `afficherElements` : O(N)
- `supprimerElement` : O(log N) pour un arbre équilibré, O(N) dans le pire des cas.
- `tailleMemoire` : O(N)

log N correspond ici à la hauteur d'un arbre équilibré.

**Structures et fonctions supplémentaires** : 
- `fusionAvecSousArbre` et `mergeChildren` pour gérer la fusion des intervalles, garantissant ainsi que les propriétés de l'ABR sont maintenues.

**Raisons des choix** : Ces fonctions assurent une insertion efficace et maintiennent une structure d'arbre correcte après chaque opération.
