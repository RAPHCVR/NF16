# Rapport de Gestion de Graphe

## Structures de Données et Fonctions Implémentées

### Structures de Données

#### `sommet`
- **Champs :**
    - `indice` : Identifiant unique (type `int`).
    - `suivant` : Pointeur vers le sommet suivant (type `struct sommet*`).
    - `voisins` : Pointeur vers la liste des voisins (type `struct voisin*`).
- **Raison :** Permet de représenter chaque sommet et sa connexion aux voisins.

#### `voisin`
- **Champs :**
    - `indice` : Identifiant du sommet voisin (type `int`).
    - `suivant` : Pointeur vers le voisin suivant (type `struct voisin*`).
- **Raison :** Facilite la représentation des relations entre sommets.

#### `graphe`
- **Champs :**
    - `s` :  Pointeur vers le premier sommet (type `struct sommet*`).
- **Raison :** Sert de structure principale pour organiser l'ensemble des sommets.

### Fonctions Implémentées

On note n le nombre de sommets et m le nombre d'arêtes dans le graphe.
#### `creerGraphe`
- **Complexité :** O(1)
- **Raison :** Initialisation basique d'un graphe vide.

#### `creerSommet`
- **Complexité :** O(n)
- **Raison :** Insertion ordonnée dans une liste potentiellement longue de sommets.

#### `rechercherSommet`
- **Complexité :** O(n)
- **Raison de choix :** Recherche linéaire nécessaire dans la liste de sommets.

#### `ajouterArete`
- **Complexité :** O(n)
- **Raison :** Comprend la recherche des sommets et l'insertion ordonnée des voisins.

#### `construireGraphe`
- **Complexité :** O(N^2)
- **Raison :** Inclut la création de N sommets avec insertion ordonnée.

#### `afficherGraphe`
- **Complexité :** O(n + m)
- **Raison :** Nécessite le parcours de chaque sommet et chaque arête.

#### `rechercherDegre`
- **Complexité :** O(n * m)
- **Raison :** Evaluation du degré à travers les voisins de chaque sommet.

#### `supprimerSommet`
- **Complexité :** O(n * m)
- **Raison :** Suppression complexe impliquant de nombreux ajustements de voisins.

#### `contientBoucle`
- **Complexité :** O(n)
- **Justification :** Parcours systématique pour vérification d'auto-références.

#### `fusionnerSommet`
- **Complexité :** O(n * m)
- **Raison :** Transfert et mise à jour exhaustive des voisins.

### Fonctions Supplémentaires et Raison

**`rechercherSommet`**
Cette fonction intermédiaire permet de rechercher un sommet dans le graphe en fonction de son indice. Elle parcourt la liste des sommets du graphe jusqu'à trouver le sommet avec l'indice donné. Elle a été pertinente pour la création des fonctions principales `ajouterArete` et `supprimerSommet`, car elle permet de rechercher les sommets à manipuler en fonction de leur indice.

- **Complexité :**  O(n), car elle nécessite potentiellement de parcourir toute la liste des sommets pour trouver le sommet avec l'indice donné.

**`rechercherVoisin`**
Cette fonction intermédiaire permet de rechercher si un sommet est voisin d'un autre sommet en fonction de son indice. Elle parcourt la liste des voisins du sommet donné jusqu'à trouver le voisin avec l'indice donné. Elle a été pertinente pour la création de la fonction principale `ajouterArete`, car elle permet de vérifier si les deux sommets à connecter sont déjà voisins, afin d'éviter les doublons dans les liens.

- **Complexité :**  O(n), car elle nécessite potentiellement de parcourir toute la liste des voisins du sommet donné pour trouver le voisin avec l'indice donné.

**`ajouterVoisin`**
Cette fonction intermédiaire permet d'ajouter un voisin à un sommet tout en maintenant l'intégrité et l'organisation des voisins lors de modifications graphiques. Elle insère le nouveau voisin dans la liste des voisins du sommet donné en ordre croissant d'indice. Elle a été pertinente pour la création des fonctions principales `ajouterArete` et `creerSommet`, car elle permet d'ajouter des voisins aux sommets.

- **Complexité :**  O(n), car elle nécessite potentiellement de parcourir toute la liste des voisins pour insertion ordonnée.

**`nombresommets`**
Cette fonction intermédiaire permet de retourner le nombre de sommets dans un graphe. Elle parcourt la liste des sommets et compte le nombre de sommets. Elle a été pertinente pour la création des fonctions principales `creerSommet` et `construireGraphe`, car elle permet de vérifier que le nombre de sommets demandé ne dépasse pas le nombre d'arêtes possibles.

- **Complexité :** O(n), car elle nécessite potentiellement de parcourir toute la liste des sommets pour compter le nombre de sommets.

**`supprimerVoisin`**
Cette fonction intermédiaire permet de supprimer un voisin d'un sommet. Elle parcourt la liste des voisins du sommet donné jusqu'à trouver le voisin à supprimer, puis met à jour les pointeurs pour maintenir la liste des voisins. Elle a été pertinente pour la création de la fonction principale `supprimerSommet`, car elle permet de supprimer tous les voisins d'un sommet donné.

- **Complexité :**  O(n), car elle nécessite potentiellement de parcourir toute la liste des voisins pour trouver le voisin à supprimer.