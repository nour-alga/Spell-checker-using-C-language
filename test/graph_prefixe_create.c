#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include "lexico_prefixe.h"

int filelenght(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Erreur lors de l'ouverture du fichier");
        return -1;  // Retourne -1 en cas d'erreur
    }

    int word_count = 0;
    char buffer[900];

    // Lire le fichier ligne par ligne
    while (fgets(buffer, sizeof(buffer), file)) {
        char *word = buffer;
        int in_word = 0;  // Pour suivre si on est dans un mot ou non

        // Parcourir chaque caractère de la ligne
        for (int i = 0; word[i] != '\0'; i++) {
            if (isalpha(word[i])) {  // Si c'est une lettre, on est dans un mot
                if (!in_word) {
                    word_count++;  // Nouveau mot trouvé
                    in_word = 1;
                }
            } else {
                in_word = 0;  // Caractère non alphabétique, fin de mot
            }
        }
    }

    fclose(file);
    return word_count;
}



void measure_creation_time(const char* filename, int max_words) {

    FILE* times_fp = fopen("creation_times.dat", "w");
    if (!times_fp) {
        perror("Erreur : Échec d'ouverture de creation_times.dat");
        exit(EXIT_FAILURE);
    }

    char word[512];
    int word_count = 0;

    for (int k = max_words; k > 1; k -= max_words / 100) {
        
        FILE* dict_fp = fopen(filename, "r");
        if (!dict_fp) {
            perror("Erreur : Échec d'ouverture du fichier dictionnaire");
            exit(EXIT_FAILURE);
        }
        
        tree_t root = NULL; // Arbre vide initialisé
        word_count = 0;


        clock_t start = clock();

        // Ajouter les mots au dictionnaire jusqu'à la limite `k`
        while (word_count < k && lecture(dict_fp, word)) {
            add_word(&root, word);
            word_count++;
        }

        clock_t end = clock();
        double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

        // Enregistrer le nombre de mots et le temps dans le fichier
        fprintf(times_fp, "%d %lf\n", k, time_taken);

        // Libérer la mémoire utilisée par l'arbre
        free_tree(root);

        fclose(dict_fp);
    }

    
    fclose(times_fp);

    // Génération du graphique avec Gnuplot
    system("gnuplot -p -e \""
    "set title 'Temps de création de l''arbre lexicographique';"
    "set xlabel 'Nombre de mots dans le dictionnaire';"
    "set ylabel 'Temps (s)';"
    "set grid;"
    "set terminal png size 1280,960;"
    "set output 'creation_time_analysis.png';"
    "plot 'creation_times.dat' using 1:2 with lines title 'Temps de création';\"");
}




int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage : %s fichier_dico\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Remplacez `max_words` par le nombre total de mots de votre dictionnaire
    int max_words = filelenght(argv[1]);
    if (max_words < 0) {
        fprintf(stderr, "Erreur : impossible de lire le nombre de mots.\n");
        return EXIT_FAILURE;
    }

    measure_creation_time(argv[1], max_words);
    return EXIT_SUCCESS;
}
