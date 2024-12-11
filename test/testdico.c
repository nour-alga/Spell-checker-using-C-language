#include "dico.h"

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return EXIT_FAILURE;
    }
    clock_t start_time = clock();
    const char* fichier_dictionnaire = argv[1];
    const char* fichier_texte = argv[2];
    Dictionnaire dict = createDictionnaire(1000, fprint_dict, delete_dict, equal_dict);

    Motsnonappartenant(fichier_texte, fichier_dictionnaire,dict , fprint_dict, delete_dict, equal_dict);
    clock_t end_time = clock();

    // Calcul de la durÃ©e en secondes
    double execution_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    // Afficher le temps d'exÃ©cution
    printf("Temps d'exÃ©cution : %.2f secondes\n", execution_time);
    return 0 ; 
}