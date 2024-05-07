# Raphaël CHAUVIER et Yassine ZGHAL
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

* **Complexité :** O(1)
* **Raison :** Initialisation basique d'un graphe vide.
* **Implémentation :** Allocation mémoire pour un graphe vide et initialisation de la liste de sommets à NULL.

#### `creerSommet`

* **Complexité :** O(mn + m²)
* **Raison :** Insertion ordonnée dans une liste potentiellement longue de sommets.
* **Implémentation :** Allocation mémoire pour un nouveau sommet, initialisation de ses attributs et insertion ordonnée dans la liste de sommets du graphe.

#### `rechercherSommet`

* **Complexité :** O(n)
* **Raison de choix :** Recherche linéaire nécessaire dans la liste de sommets.
* **Implémentation :** Recherche linéaire dans la liste de sommets pour trouver un sommet avec l'indice donné.

#### `ajouterArete`

* **Complexité :** O(n + m)
* **Raison :** Comprend la recherche des sommets et l'insertion ordonnée des voisins.
* **Implémentation :** Recherche des sommets donnés, vérification de leur existence et insertion ordonnée de l'arête dans la liste des voisins de chaque sommet.

#### `construireGraphe`

* **Complexité :** O(n²m \+ m²n)
* **Raison :** Inclut la création de N sommets avec insertion ordonnée.
* **Implémentation :** Création d'un graphe vide et insertion ordonnée de N sommets avec leurs arêtes respectives.

#### `afficherGraphe`

* **Complexité :** O(n \* m)
* **Raison :** Nécessite le parcours de chaque sommet et chaque arête.
* **Implémentation :** Parcours de chaque sommet et affichage de ses informations et de ses voisins.

#### `rechercherDegre`

* **Complexité :** O(n \* m)
* **Raison :** Evaluation du degré à travers les voisins de chaque sommet.
* **Implémentation :** Parcours de chaque sommet et évaluation de son degré en parcourant sa liste de voisins.

#### `supprimerSommet`

* **Complexité :** O(n \* m)
* **Raison :** Suppression complexe impliquant de nombreux ajustements de voisins.
* **Implémentation :** Suppression d'un sommet donné et mise à jour de la liste de voisins de tous les sommets adjacents.

#### `contientBoucle`

* **Complexité :** O(n \* m)
* **Raison :** Parcours systématique pour vérification d'auto-références.
* **Implémentation :** Parcours de chaque sommet et vérification s'il existe une arête vers lui-même.

#### `fusionnerSommet`

* **Complexité :** O(n \* m)
* **Raison :** Transfert et mise à jour exhaustive des voisins.
* **Implémentation :** Fusion de deux sommets donnés en transférant les voisins de l'un à l'autre et en mettant à jour la liste de voisins de tous les sommets adjacents. Si il y a une boucle sur un des sommets mise manuellement on la conserve, sinon on ne met pas de boucle (même si il y a une arête entre les deux sommets fusionnés). Il y a au plus une boucle par sommet quand on en fusionne plusieurs.

### Fonctions Supplémentaires et Raison

**`rechercherVoisin`**
Cette fonction intermédiaire permet de rechercher si un sommet est voisin d'un autre sommet en fonction de son indice. Elle parcourt la liste des voisins du sommet donné jusqu'à trouver le voisin avec l'indice donné. Elle a été pertinente pour la création de la fonction principale `ajouterArete`, car elle permet de vérifier si les deux sommets à connecter sont déjà voisins, afin d'éviter les doublons dans les liens.

- **Complexité :**  O(m), car elle nécessite potentiellement de parcourir toute la liste des voisins du sommet donné pour trouver le voisin avec l'indice donné.

**`ajouterVoisin`**
Cette fonction intermédiaire permet d'ajouter un voisin à un sommet tout en maintenant l'intégrité et l'organisation des voisins lors de modifications graphiques. Elle insère le nouveau voisin dans la liste des voisins du sommet donné en ordre croissant d'indice. Elle a été pertinente pour la création des fonctions principales `ajouterArete` et `creerSommet`, car elle permet d'ajouter des voisins aux sommets.

- **Complexité :**  O(m), car elle nécessite potentiellement de parcourir toute la liste des voisins pour insertion ordonnée.

**`nombresommets`**
Cette fonction intermédiaire permet de retourner le nombre de sommets dans un graphe. Elle parcourt la liste des sommets et compte le nombre de sommets. Elle a été pertinente pour la création des fonctions principales `creerSommet` et `construireGraphe`, car elle permet de vérifier que le nombre de sommets demandé ne dépasse pas le nombre d'arêtes possibles. Elle a aussi été utilisé pour faire des contrôles pour des fonctions nécessitant au moins un ou deux sommets.

- **Complexité :** O(n), Il faudra parcourir toute la liste des sommets pour compter le nombre de sommets.

**`supprimerVoisin`**
La fonction supprimerVoisin permet de supprimer un voisin d'un sommet. Les paramètres sont le pointeur de ce sommet ainsi que l'indice de l'élément que l'on veut supprimer dans la liste voisin. Elle parcourt la liste des voisins du sommet donné jusqu'à trouver le voisin à supprimer, puis met à jour les pointeurs pour maintenir la liste des voisins. Elle est utilisé comme fonction intermédiaire de la fonction principale `supprimerSommet`, car elle permet de supprimer les voisins des autres sommets ayant pour indice celui de l'élément que l'on veut supprimer.

- **Complexité :**  O(m), car elle nécessite potentiellement de parcourir toute la liste des voisins pour trouver le voisin à supprimer.

**`afficherSommet`**
La fonction void afficherSommet(sommet* s) prend en paramètre un pointeur vers un sommet et affiche les informations concernant ce sommet et ses voisins.

- **Complexité :** O(m), En effet, la fonction doit parcourir toute la liste des voisins pour afficher leurs indices.

### Modifications suite aux remarques

**`Quitter`**
On a modifié l'algorithme pour libérer la mémoire du graphe, des sommets et de leurs voisins respectifs.

**`rechercherVoisin`**
Pour limiter le nombre d'itérations dans le parcours de la liste chaînée de voisins, la boucle while s'arrête lorsqu'on atteint la fin de la liste ou que l'indice que l'on veut rechercher est supérieur à l'élément pointé.

**`rechercherSommet`**
Pour limiter le nombre d'itérations dans le parcours de la liste chaînée de sommets, la boucle while s'arrête lorsqu'on atteint la fin de la liste ou que l'indice que l'on veut rechercher est supérieur à l'élément pointé.

**`FusionnerSommet`**
- Pas de parcours inutile des listes chaînées voisins avec une vérification de rechercherVoisin pour voir si le voisin d'un sommet b est présent dans les voisins du sommet a avec a < b.
- Pas de nouvelle allocation mémoire de nouveaux éléments correspondant aux voisins qui sont présents dans un sommet d'indice b que l'on veut fusionner avec un sommet d'indice a avec a < b.
- A la place, on parcourt les deux listes simultanéement et on transfert les cellules de s2 à s1 si necessaire.
