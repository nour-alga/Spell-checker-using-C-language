#include "../include/recherche.h"
#include <time.h>
#include <stdio.h>
#include <stdlib.h>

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

        // Parcourir chaque caractÃƒÂ¨re de la ligne
        for (int i = 0; word[i] != '\0'; i++) {
            if (isalpha(word[i])) {  // Si c'est une lettre, on est dans un mot
                if (!in_word) {
                    word_count++;  // Nouveau mot trouvÃƒÂ©
                    in_word = 1;
                }
            } else {
                in_word = 0;  // CaractÃƒÂ¨re non alphabÃƒÂ©tique, fin de mot
            }
        }
    }

    fclose(file);
    return word_count;
}
int main(int ac, char **av) {
    clock_t debut, fin, debut1, fin1;

    if (ac != 2 && ac != 3) {
        printf("Usage : %s fichier_dico [fichier_a_verifier]\n", av[0]);
        exit(EXIT_FAILURE);
    }

    // Nombre de mots dans le dictionnaire
    int nbwords = filelenght(av[1]);

    FILE *ftemps = fopen("temps.dat", "w");
    if (!ftemps) {
        perror("Erreur lors de l'ouverture de temps.dat");
        exit(EXIT_FAILURE);
    }

    for (int k = nbwords; k > 1; k -= nbwords / 100) {
        // Initialisation du dictionnaire
        Dictionnaire dictionary = createDictionnaire(1000, print_word, delete_word, equal_words);
        if (!dictionary) {
            fprintf(stderr, "Erreur : impossible d'allouer la structure du dictionnaire.\n");
            fclose(ftemps);
            exit(EXIT_FAILURE);
        }

        // Chargement des k premiers mots du dictionnaire
        debut = clock();
        kremplirdictionnaire(dictionary, av[1], k);
        fin = clock();

        // Taille mÃ©moire en Mo (approximative)
        double taille = (double)(dictionary->max_size * sizeof(void *)) / (1024 * 1024);

        // VÃ©rification des mots dans le fichier texte
        if (ac == 3) {
            Dictionnaire unknown_words = createDictionnaire(100, print_word, delete_word, equal_words);
            if (!unknown_words) {
                fprintf(stderr, "Erreur : impossible d'allouer la structure pour les mots inconnus.\n");
                Dictionary_free(dictionary);
                fclose(ftemps);
                exit(EXIT_FAILURE);
            }

            debut1 = clock();
            mots_non_appartenant(av[2], dictionary, unknown_words);
            fin1 = clock();

            Dictionary_free(unknown_words);
        } else {
            debut1 = fin1 = 0; // Pas de vÃ©rification si pas de fichier texte
        }

        // Enregistrement des donnÃ©es dans le fichier
        fprintf(ftemps, "%d %lf %lf\n", k, taille, (double)(fin1 - debut1) / CLOCKS_PER_SEC);

        // LibÃ©ration du dictionnaire
        Dictionary_free(dictionary);
    }

    fclose(ftemps);

    // GÃ©nÃ©ration du graphique avec Gnuplot
    system("gnuplot -p -e \""
           "f(x) = a * x + b; fit f(x) 'temps.dat' u 1:2 via a,b;"
           "set y2range [0:100];"
           "plot 'temps.dat' u 1:2 with lines title 'Taille', f(x) with lines title 'Fit Taille';"
           "g(x) = c * x + d; fit g(x) 'temps.dat' u 1:3 via c,d;"
           "replot 'temps.dat' u 1:3 with lines title 'Recherche', g(x) with lines title 'Fit Recherche';\"");

    return 0;
}
