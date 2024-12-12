# Projet de Tests Lexicographiques

Ce projet implémente et teste différentes implémentations de structures qui permettent in fine de trouver quels mots n'existent pas dans un texte .txt ou utf8. Il permet d'exécuter plusieurs tests et de comparer les résultats avec différentes méthodologies.

---

## Structure du Projet

### Répertoires
- **src/** : Contient les fichiers source des différentes fonctionnalités implémentées.
- **test/** : Contient les tests pour les fonctionnalités.
- **bin/** : Contient les exécutables générés par le `Makefile`.
- **data/** : Contient les fichiers .txt et .utf8 que l'on entrera en paramètre des exécutables de nos tests dans le Makefile.

---

## Commandes du Makefile

### Variables
- `CC` : Compilateur utilisé (`gcc`).
- `BIN` : Répertoire des exécutables (`bin`).
- `CFLAGS` : Options de compilation (`-Wall -Wextra -Iinclude`).
- Les groupes de tests (ex. `TEST_PREFIXE`) listent les fichiers source associés à chaque test.

### Règles Principales
#### Génération des Exécutables
- **`all`** : Compile tous les tests et génère les exécutables dans `bin/`.
  - Exécutables produits :
    - `bin/test_lexico_prefixe`
    - `bin/test_lexico_particulier`
    - `bin/test_dico`
    - `bin/test_ensemble`
    - `bin/test_sequentielle`
    - `bin/graph_dico`
    - `bin/graph_ensemble`
    - `bin/graph_sequentielle`
    - `bin/graph_prefixe`
    - `bin/graph_prefixe_particulier`

#### Exécution des Tests (IMPORTANT !!!! Avant de lancer les différents tests, merci de générer les exécutables avec "make")
- **`run_prefixe`** : Teste la recherche lexicographique par préfixe avec un arbre classique (système fils-frères).
- **`run_particulier`** : Teste la recherche lexicographique par préfixe avec un arbre particulier (chaque nœud a 26 fils).
- **`run_dico`** : Teste la recherche par dichotomie dans un tableau redimensionnable.
- **`run_ensemble`** : Teste la recherche avec l'implémentation "Ensemble".
- **`run_sequentielle`** : Teste la recherche séquentielle simple (attention, programme interminable).

#### Variantes avec Fichiers Accentés
- **`run_dico_accent`** : Idem que son prédécesseur mais tenant compte des accents.
- **`run_ensemble_accent`** : Idem que son prédécesseur mais tenant compte des accents.
- **`run_sequentielle_accent`** : Idem que son prédécesseur mais tenant compte des accents.

#### Génération des Graphes
- **`run_graph_dico`** : Génère les graphes pour la recherche par dichotomie.
- **`run_graph_ensemble`** : Génère les graphes pour la recherche avec l'implémentation "Ensemble".
- **`run_graph_sequentielle`** : Génère les graphes pour la recherche séquentielle simple.
- **`run_graph_prefixe`** : Génère les graphes pour la recherche lexicographique par préfixe avec un arbre classique.
- **`run_graph_prefixe_particulier`** : Génère les graphes pour la recherche lexicographique par préfixe avec un arbre particulier.

#### Nettoyage
- **`clean`** : Supprime tous les fichiers exécutables dans le répertoire `bin/`.