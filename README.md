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

- **`ajouterVoisin`** : Implémentée pour maintenir l’intégrité et l’organisation des voisins lors de modifications graphiques.
    - **Complexité :** O(n), car elle nécessite potentiellement de parcourir toute la liste des voisins pour insertion ordonnée.
- Cette méthodes supplémentaire s'avérait nécessaire pour une gestion efficiente de la manipulation de graphe tout en conservant la cohérence et l'ordre des éléments.
