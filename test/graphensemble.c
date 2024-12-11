#include "../include/dict_ensemble.h"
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
    int nb_mots = filelenght(av[1]);

    FILE *ftemps = fopen("temps.dat", "w");
    if (!ftemps) {
        perror("Erreur lors de l'ouverture de temps.dat");
        exit(EXIT_FAILURE);
    }

    for (int k = nb_mots; k > 1; k -= nb_mots /100) {
        // Créer et initialiser la table de hachage
        hashset_t dictionnaire = hashset_new(1000, hash_function, key_comparaison, key_suppresion, key_print);
        if (!dictionnaire) {
            fprintf(stderr, "Erreur : impossible d'allouer la table de hachage.\n");
            fclose(ftemps);
            exit(EXIT_FAILURE);
        }

        // Chargement des k premiers mots dans le dictionnaire
        debut = clock();
        load_dictionnaire(av[1], dictionnaire, k);
        fin = clock();

        // Taille estimée en mémoire (approximative)
        double taille = (double)(dictionnaire->taille * sizeof(void *)) / (1024 * 1024);

        if (ac == 3) {
            hashset_t mots_inconnus = hashset_new(100, hash_function, key_comparaison, key_suppresion, key_print);
            if (!mots_inconnus) {
                fprintf(stderr, "Erreur : impossible d'allouer la table pour les mots inconnus.\n");
                hashset_free(dictionnaire);
                fclose(ftemps);
                exit(EXIT_FAILURE);
            }

            char *contenu = lire_fichier(av[2]);
            debut1 = clock();
            extraire_mots_non_dictionnaire(contenu, dictionnaire);
            fin1 = clock();

            hashset_free(mots_inconnus);
            free(contenu);
        } else {
            debut1 = fin1 = 0;
        }

        // Écrire les données dans le fichier temps.dat
        fprintf(ftemps, "%d %lf %lf\n", k, taille, (double)(fin1 - debut1) / CLOCKS_PER_SEC);

        hashset_free(dictionnaire);
    }

    fclose(ftemps);

    // Génération du graphique avec Gnuplot
    system("gnuplot -p -e \""
           "f(x) = a * x + b; fit f(x) 'temps.dat' u 1:2 via a,b;"
           "set y2range [0:100];"
           "plot 'temps.dat' u 1:2 with lines title 'Taille', f(x) with lines title 'Fit Taille';"
           "g(x) = c * x + d; fit g(x) 'temps.dat' u 1:3 via c,d;"
           "replot 'temps.dat' u 1:3 with lines title 'Recherche', g(x) with lines title 'Fit Recherche';\"");

    return 0;
}
