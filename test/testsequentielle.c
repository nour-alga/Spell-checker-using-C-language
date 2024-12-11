#include "../include/recherche.h"
#include <time.h> 

int main (){
        // Début de la mesure du temps
    clock_t start_time = clock();
    Dictionnaire dict = createDictionnaire(10, print_word, delete_word, equal_words);
    Dictionnaire mot_deja_affiche = createDictionnaire(10, print_word, delete_word, equal_words);
    remplirdictionnaire( dict, "../data/dict1.txt");
    mots_non_appartenant("../data/text1.txt", dict, mot_deja_affiche);
   
        // Fin de la mesure du temps
    clock_t end_time = clock();

    // Calcul de la durée en secondes
    double execution_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    // Afficher le temps d'exécution
    printf("Temps d'exécution : %.2f secondes\n", execution_time);

    return 0 ; 

}