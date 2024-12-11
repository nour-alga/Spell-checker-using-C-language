#include "lexico_prefixe.h"


// Programme principal
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *dict_file = fopen(argv[1], "r");
    if (!dict_file) {
        perror("Failed to open dictionary file");
        return EXIT_FAILURE;
    }

    // Construction de l'arbre de dictionnaire
    tree_t dictionary = NULL;
    char word[512];
    while (lecture(dict_file, word)) {
        add_word(&dictionary, word);
    }
    fclose(dict_file);

    verifTexte(dictionary, argv[2]);


    // Libération de la mémoire
    free_tree(dictionary);

    return EXIT_SUCCESS;
}

