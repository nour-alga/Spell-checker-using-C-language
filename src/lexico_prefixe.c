#include "lexico_prefixe.h"


tree_t create_node(char value) {
    tree_t new_node = (tree_t)malloc(sizeof(struct _node));
    if (!new_node) {
        printf("Erreur d'allocation mémoire\n");
        exit(EXIT_FAILURE);
    }
    new_node->value = value;
    new_node->sons = NULL;
    new_node->brothers = NULL;
    return new_node;
}


void add_word(tree_t *root, const char *word) {
    if (*root == NULL) {
        *root = create_node(tolower(*word)); // Crée le noeud racine s'il n'existe pas
    }

    tree_t current = *root;

    while (*word) {
        // Parcourir les frères pour trouver ou ajouter la lettre courante
        while (tolower(current->value) != tolower(*word) && current->brothers != NULL) {
            current = current->brothers;
        }

        if (tolower(current->value) != tolower(*word)) {
            // Ajouter un nouveau frère si la lettre n'existe pas
            current->brothers = create_node(tolower(*word));
            current = current->brothers;
        }

        // Ajouter un fils si nécessaire pour la lettre suivante
        if (*(word + 1)) {
            if (current->sons == NULL) {
                current->sons = create_node(tolower(*(word+1)));
            }
            current = current->sons;
        }

        // Avancer dans le mot
        word++;
    }
/*
    // Vérifier si le mot à déjà été ajouté et donc son noeud final '\0' existe
    tree_t sibling = current->sons;
    while (sibling != NULL) {
        if (sibling->value == '\0') {
            return; // Le mot est déjà terminé, rien à ajouter
        }
        sibling = sibling->brothers;
    }
*/
    // Ajouter un noeud final '\0'
    if (current->sons == NULL) {
        current->sons = create_node('\0');
    } else {
        tree_t sibling = current->sons;
        while (sibling->brothers != NULL) {
            if (sibling->value == '\0') {
                return; // Le mot est déjà terminé, rien à ajouter
            }
            sibling = sibling->brothers;
        }
        sibling->brothers = create_node('\0');
    }
}


int search_word(tree_t root, const char *word) {
    while (root != NULL) {
        // Parcourir les frères pour trouver la lettre
        char lettre= *word;
        while (root != NULL && tolower(root->value) != tolower(*word)) {
            root = root->brothers;
        }
        if (root == NULL) return 0; // Mot non trouvép
        if (*word == '\0') return 1; // Mot trouvé
        root = root->sons;
        word++;
    }
    return 0; // Mot non trouvé
}


void display_tree(tree_t root, char *buffer, int depth) {
    if (root == NULL) return;

    // Ajouter le caractère courant dans le buffer
    buffer[depth] = root->value;

    if (root->value == '\0') {
        // Fin d'un mot, ajouter le caractère de fin de chaîne et l'afficher
        buffer[depth] = '\0';
        printf("%s\n", buffer);
    } else {
        // Explorer les fils avec une profondeur augmentée
        display_tree(root->sons, buffer, depth + 1);
    }

    // Explorer les frères au même niveau de profondeur
    display_tree(root->brothers, buffer, depth);
}


void free_tree(tree_t root) {
    if (root == NULL) {
        return; // Rien à libérer si l'arbre est vide
    }

    // Libérer les fils récursivement
    free_tree(root->sons);

    // Libérer les frères récursivement
    free_tree(root->brothers);

    // Libérer le noeud courant
    free(root);
}


int lecture(FILE* fp, char* mot) {
    char inter[512];
    int j,c;
    j=0;
    do {
      c=fgetc(fp);
      if (c==EOF) return 0;
      if (c=='\n' || c=='\r') break;
      if (!ispunct(c) && !isspace(c)) inter[j++]=c;
      else if (c=='\'') j=0;
      else if (c=='-' && j) inter[j++]=c;
      else if (c==' ') {
        if (j && ispunct(inter[j-1])) j--;
        else break;
      }
      else  break;
    } while (1);
    if (j && inter[j-1]=='-') j--;
    inter[j]=0;
    strcpy(mot,inter);
    return 1;
}
























/*

void display_words_with_prefix(tree_t root, char *buffer, int depth) {
    if (root == NULL) {
        return;
    }

    // Ajouter le caractère courant au buffer
    buffer[depth] = root->value;

    if (root->value == '\0') {
        // Si le nœud est un marqueur de fin, afficher le mot
        buffer[depth] = '\0'; // Terminer la chaîne
        printf("%s\n", buffer);
    } else {
        // Parcourir les fils (lettres suivantes du mot)
        display_words_with_prefix(root->sons, buffer, depth + 1);
    }

    // Parcourir les frères (autres mots ou variantes à ce niveau)
    display_words_with_prefix(root->brothers, buffer, depth);
}

// Fonction pour trouver la partie de l'arbre qui commence par une lettre spécifique
void display_words_starting_with(tree_t root, char prefix) {
    // Chercher la branche correspondant au préfixe
    while (root != NULL && tolower(root->value) != tolower(prefix)) {
        root = root->brothers;
    }

    if (root == NULL) {
        printf("Aucun mot ne commence par '%c'\n", prefix);
        return;
    }

    // Buffer pour construire les mots
    char buffer[512] = {0};
    buffer[0] = prefix;

    // Parcourir les sous-arbres à partir de ce nœud
    display_words_with_prefix(root->sons, buffer, 1);
}

*/