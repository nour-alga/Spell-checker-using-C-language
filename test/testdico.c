#include "../include/dico.h"
int main() {
    clock_t start_time = clock();
    const char* fichier_dictionnaire = "../data/dict1.txt";
    const char* fichier_texte = "../data/text1.txt";
    Dictionnaire dict = createDictionnaire(1000, fprint_dict, delete_dict, equal_dict);

    Motsnonappartenant(fichier_texte, fichier_dictionnaire,dict , fprint_dict, delete_dict, equal_dict);
    clock_t end_time = clock();

    // Calcul de la durÃ©e en secondes
    double execution_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    // Afficher le temps d'exÃ©cution
    printf("Temps d'exÃ©cution : %.2f secondes\n", execution_time);
    return 0 ; 

    return 0;
}