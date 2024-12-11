#include "lexico_particulier.h"

/*
int main() {
    TrieNode *root = createNode();

    // Exemple de mots à insérer
    insert(root, "arbre");
    insert(root, "arbuste");
    insert(root, "art");
    insert(root, "arme");

    // Recherche de mots
    printf("Recherche 'arbre': %s\n", search(root, "arbre") ? "Trouvé" : "Non trouvé");
    printf("Recherche 'arme': %s\n", search(root, "arme") ? "Trouvé" : "Non trouvé");
    printf("Recherche 'arc': %s\n", search(root, "arc") ? "Trouvé" : "Non trouvé");

    // Libération de la mémoire
    freeTrie(root);

    return 0;
}
*/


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

    FILE *text_file = fopen(argv[2], "r");
    if (!text_file) {
        perror("Failed to open text file");
        fclose(dict_file);
        return EXIT_FAILURE;
    }

    // Construction de l'arbre de dictionnaire
    TrieNode* dictionary = createNode();
    char word[512];
    while (lecture(dict_file, word)) {
        insert(dictionary, word);
    }
    fclose(dict_file);

    

    // Vérification du texte
    printf("Mots absents du dictionnaire :\n");
    while (lecture(text_file, word)) {
        if (!search(dictionary, word)) {
            printf("%s\n", word);
        }
    }
    
    fclose(text_file);

    // Libération de la mémoire
    freeTrie(dictionary);

    return EXIT_SUCCESS;
}