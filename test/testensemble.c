#include "dict_ensemble.h"
#include <time.h> 
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return EXIT_FAILURE;
    }
    hashset_t dictionnaire = hashset_new(10, hash_function, key_comparaison, key_suppresion, key_print);

    // Charger le dictuionnaire à partir d'un fichier
    remplissage(argv[1], dictionnaire);
    //hashset_printf (dictionnaire);

    // Exemple de texte à analyser
    char *texte = lire_fichier(argv[2]);
    // Extraire et afficher les mots qui ne sont pas dans le dictionnaire
    extraire_mots_non_dictionnaire(texte, dictionnaire);
   //int x = cle_is_in_hashset ("abaissainour", dictionnaire);
   //printf("%d", x);

    return 0;
 
    }
