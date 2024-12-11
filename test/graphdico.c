#include "../include/dico.h"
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

        // Parcourir chaque caractÃ¨re de la ligne
        for (int i = 0; word[i] != '\0'; i++) {
            if (isalpha(word[i])) {  // Si c'est une lettre, on est dans un mot
                if (!in_word) {
                    word_count++;  // Nouveau mot trouvÃ©
                    in_word = 1;
                }
            } else {
                in_word = 0;  // CaractÃ¨re non alphabÃ©tique, fin de mot
            }
        }
    }

    fclose(file);
    return word_count;
}

int main(int argc, char **argv) {
    clock_t debut, fin, debut1, fin1;

    if (argc != 2 && argc != 3) {
        printf("Usage : %s fichier_dico [fichier_a_verifier]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Nombre de mots dans le dictionnaire
    int nbwords = filelenght(argv[1]); // Vous devez implÃ©menter `filelenght`

    FILE *ftemps = fopen("temps.dat", "w");
    if (!ftemps) {
        perror("Erreur lors de l'ouverture de temps.dat");
        exit(EXIT_FAILURE);
    }

    for (int k = nbwords; k > 1; k -= nbwords / 100) {
        // Charger le dictionnaire
        FILE* dict_fp = fopen(argv[1], "r");
        if (!dict_fp) {
            perror("Erreur : Ã‰chec d'ouverture du fichier dictionnaire");
            fclose(ftemps);
            exit(EXIT_FAILURE);
        }

        Dictionnaire dict = charger_dictionnairek(dict_fp, fprint_dict, delete_dict, equal_dict , k);
        Dictionnairetrier(dict, equal_dict);
        fclose(dict_fp);

        debut = clock();
        
        // Taille mÃ©moire rÃ©elle en Mo
        double taille = (double)(dict->actual_size * sizeof(void *)) / (1024 * 1024);

        // VÃ©rification des mots dans le fichier texte
        if (argc == 3) {
            FILE* texte_fp = fopen(argv[2], "r");
            if (!texte_fp) {
                perror("Erreur : Ã‰chec d'ouverture du fichier texte");
                Dictionary_free(dict);
                fclose(ftemps);
                exit(EXIT_FAILURE);
            }

            Dictionnaire mots_deja_affiches = createDictionnaire(1000, fprint_dict, delete_dict, equal_dict);

            debut1 = clock();
            Motsnonappartenant(argv[2], argv[1], mots_deja_affiches, fprint_dict, delete_dict, equal_dict);
            fin1 = clock();

            fclose(texte_fp);
            Dictionary_free(mots_deja_affiches);
        } else {
            debut1 = fin1 = 0; // Pas de vÃ©rification si pas de fichier texte
        }

        fin = clock();

        // Enregistrement des donnÃ©es dans le fichier
        fprintf(ftemps, "%d %lf %lf\n", k, taille, (double)(fin1 - debut1) / CLOCKS_PER_SEC);

        // LibÃ©ration du dictionnaire
        Dictionary_free(dict);
    }

    fclose(ftemps);

    // GÃ©nÃ©ration du graphique avec Gnuplot
    system("gnuplot -p -e \""
    "set title 'Analyse de l''arbre lexicographique avec partage de suffix';"
    "set xlabel 'Nombre de mots dans le dictionnaire';"
    "set ylabel 'Taille (Mo)';"
    "set y2label 'Temps (s)';"
    "set ytics nomirror;"
    "set y2tics;"
    "set key outside;"
    "set grid;"
    "set terminal png size 1280,960;"
    "set output 'partage_suffixes_analysis.png';"
    "f(x) = a * x + b; fit f(x) 'temps.dat' u 1:2 via a,b;"
    "g(x) = c * x + d; fit g(x) 'temps.dat' u 1:3 via c,d;"
    "plot 'temps.dat' u 1:2 with lines title 'Taille (Mo)', f(x) with lines title 'Fit Taille' axis x1y1, "
    "'temps.dat' u 1:3 with lines title 'Temps (s)', g(x) with lines title 'Fit Temps' axis x1y2;\"");

    return 0;
}
