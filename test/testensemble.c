#include "../include/dict_ensemble.h"
#include <time.h> 
int main() {
    hashset_t dictionnaire = hashset_new(10, hash_function, key_comparaison, key_suppresion, key_print);

    // Charger le dictuionnaire à partir d'un fichier
    remplissage("../data/dict1.txt", dictionnaire);
    //hashset_printf (dictionnaire);

    // Exemple de texte à analyser
    char *texte = lire_fichier("../data/text1.txt");
    // Extraire et afficher les mots qui ne sont pas dans le dictionnaire
    extraire_mots_non_dictionnaire(texte, dictionnaire);
   //int x = cle_is_in_hashset ("abaissainour", dictionnaire);
   //printf("%d", x);

    return 0;
 
    }
