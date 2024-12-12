#include "lexico_particulier.h"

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
    TrieNode* dictionary = createNode();
    char word[512];
    while (lecture(dict_file, word)) {
        insert(dictionary, word);
    }
    fclose(dict_file);

    FILE* texte_fp = fopen(argv[2], "r");
            if (!texte_fp) {
                perror("Erreur : échec d'ouverture du fichier texte");
                freeTrie(dictionary);
                exit(EXIT_FAILURE);
            }
    
    verifierTexte(dictionary, texte_fp);
    
    fclose(texte_fp);
    // Libération de la mémoire
    freeTrie(dictionary);

    return EXIT_SUCCESS;
}