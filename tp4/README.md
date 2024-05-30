# Rapport de TP - NF16 TP4 - Arbres Binaires de Recherche

**Auteur** : Raphaël CHAUVIER, Yassine ZGHAL

**Date** : 18/05/2024

## Introduction

Le but de ce TP est de représenter un ensemble d’entiers distincts en utilisant une structure d'arbre binaire de recherche (ABR) optimisée pour économiser la mémoire. Plutôt que de stocker chaque entier individuellement, les arbres binaires de recherche utilisés dans ce TP stockent des intervalles d'entiers consécutifs dans chaque nœud.

## A. Structures de données

### Structures implémentées

#### `T_Sommet`
- **Champs :**
  - `borninf` : Borne inférieure (type `int`).
  - `bornsup` : Borne supérieure (type `int`).
  - `filsGauche` : Pointeur vers le fils gauche (type `struct Sommet*`).
  - `filsDroit` : Pointeur vers le fils droit (type `struct Sommet*`).
- **Raison :** Permet de représenter un nœud dans une structure d'arbre, avec des bornes pour des intervalles et des pointeurs vers ses enfants.

#### `T_Arbre`
- **Alias de :** `T_Sommet*`
- **Raison :** Facilite la manipulation d'un arbre en pointant directement vers son nœud racine.

#### `T_SommetArbreSimple`
- **Champs :**
  - `valeur` : Valeur du nœud (type `int`).
  - `filsGauche` : Pointeur vers le fils gauche (type `struct SommetArbreSimple*`).
  - `filsDroit` : Pointeur vers le fils droit (type `struct SommetArbreSimple*`).
- **Raison :** Utilisé pour représenter un arbre simple où chaque nœud contient une valeur et des pointeurs vers ses enfants gauche et droit.

## B. Fonctions de base

### 1. Création d'un sommet
La fonction crée un nouveau sommet avec un élément donné et affecte la même valeur aux bornes inf et sup du sommet.
- `T_Sommet *creerSommet(int element)`

### 2. Insertion d'un élément
La fonction insère un élément dans l'ABR en ajustant les intervalles ou en créant de nouveaux nœuds si nécessaire.
- `T_Arbre insererElement(T_Arbre abr, int element)`

### 3. Recherche d'un élément
La fonction recherche un élément dans l'ABR et renvoie un pointeur vers le sommet contenant l’intervalle correspondant ou NULL si l'élément n'est pas présent dans l'arbre.
- `T_Sommet *rechercherElement(T_Arbre abr, int element)`

### 4. Affichage des sommets
La fonction affiche tous les sommets de l'ABR triés par ordre croissant en faisant un parcours infixe.
- `void afficherSommets(T_Arbre abr)`

### 5. Affichage des éléments
La fonction affiche tous les éléments de l'ABR triés par ordre croissant en faisant un parcours infixe.
- `void afficherElements(T_Arbre abr)`

### 6. Suppression d'un élément
La fonction supprime un élément de l'ABR en prenant soin de gérer les intervalles correctement.
- `T_Arbre supprimerElement(T_Arbre abr, int element, bool *supprime)`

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

**Complexités des fonctions :**
- `creerSommet` : O(1)
- `insererElement` : O(log N) pour un arbre équilibré, O(N) dans le pire des cas.
- `rechercherElement` : O(log N) pour un arbre équilibré, O(N) dans le pire des cas.
- `afficherSommets` et `afficherElements` : O(N)
- `supprimerElement` : O(log N) pour un arbre équilibré, O(N) dans le pire des cas.
- `tailleMemoire` : O(N)

log N correspond ici à la hauteur d'un arbre équilibré.

### Structures et Fonctions Supplémentaires

- **`fusionAvecSousArbre` :**
  - **Objectif :** Gérer la fusion des intervalles lorsque les bornes des sous-arbres sont contiguës, garantissant ainsi que les propriétés de l'ABR sont maintenues.
  - **Fonctionnement :** Cette fonction vérifie récursivement si un sous-arbre peut être fusionné avec son parent. Si les conditions de fusion sont remplies (les bornes sont adjacentes), l'intervalle du parent est étendu pour inclure celui du sous-arbre. Ensuite, les enfants du sous-arbre sont réassignés avant de libérer le nœud fusionné.

- **`mergeChildren` :**
  - **Objectif :** Réassigner les enfants d'un nœud fusionné.
  - **Fonctionnement :** Retourne le sous-arbre non nul d'un nœud, s'il existe, ou `NULL` si les deux enfants sont nuls. Cela permet de maintenir la continuité de l'arbre après la fusion.

- **`tailleArbreIntervalles` :**
  - **Objectif :** Calculer la taille en mémoire occupée par l'ABR où chaque nœud représente un intervalle.
  - **Fonctionnement :** Calcule récursivement la taille totale de l'arbre en ajoutant la taille de chaque nœud et celle de ses sous-arbres.

- **`tailleArbreClassique` :**
  - **Objectif :** Calculer la taille qu'occuperait l'ABR s'il était représenté comme un arbre classique sans intervalles.
  - **Fonctionnement :** Calcule récursivement la taille totale de l'arbre en considérant chaque unité d'intervalle comme un nœud distinct.

- **`remplacerNoeud` :**
  - **Objectif :** Remplacer un nœud supprimé par un nœud approprié tout en maintenant la structure de l'ABR.
  - **Fonctionnement :** Si le nœud n'a pas de fils gauche, retourne le fils droit ; si le nœud n'a pas de fils droit, retourne le fils gauche. Si le nœud a deux fils, trouve le minimum du sous-arbre droit et ajuste les pointeurs pour maintenir la structure de l'arbre.
  - **Complexité :** O(log N) dans un arbre équilibré, O(N) dans le pire des cas.

## Conclusion

Ce TP a permis de représenter efficacement un ensemble d'entiers distincts en utilisant une structure d'arbre binaire de recherche avec des intervalles. Cette représentation optimise l'utilisation de la mémoire tout en conservant les propriétés des ABR.
