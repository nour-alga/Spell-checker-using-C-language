#include "../include/dict_ensemble.h"

// Fonction de hachage pour les chaînes de caractères
unsigned int hash_function(const void *key) {
    const char *str = (const char *)key;
    unsigned int hash = 0;
    while (*str) {
        hash = (hash * 31) + tolower((unsigned char )*str) ;
        str++;
    }
    return hash;
}

// Fonction de comparaison de clés
int key_comparaison(const void *a, const void *b) { // on ne prend pas en compt la casse 
    char *str1 = strdup((const char *)a);
    char *str2 = strdup((const char *)b);

    // Convertir en minuscules
    for (int i = 0; str1[i]; i++) str1[i] = tolower(str1[i]);
    for (int i = 0; str2[i]; i++) str2[i] = tolower(str2[i]);

    int result = strcmp(str1, str2);
    free(str1);
    free(str2);
    return result;
}

// Fonction d'impression des clés
void key_print(void *key, FILE *out) {
    fprintf(out, "%s", (char *)key);
}

void *key_suppresion(void *key) {
    free(key);
    return NULL;
}
// Fonction pour lire le fichier et ajouter chaque ligne dans la table de hachage
void remplissage(const char *filename, hashset_t tab) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Erreur d'ouverture du fichier");
        exit(EXIT_FAILURE);
    }

    char line[256];  // Buffer pour lire chaque ligne
    while (fgets(line, sizeof(line), file)) {
        // Retirer le caractère de nouvelle ligne s'il est présent
        line[strcspn(line, "\n")] = '\0'; 

        // Créer une copie de la chaîne et l'ajouter à la table de hachage
        char *word = strdup(line);
        if (word) {
            hashset_put(word, tab);
        }
    }

    fclose(file);
}
// Fonction pour convertir une chaîne en minuscule
char *to_lower_case(char *str) {
    char *original = str;
    while (*str) {
        *str = tolower((unsigned char)*str); // Convertir chaque caractère en minuscule
        str++;
    }
    return original;
}

// Fonction pour vérifier si un mot a déjà été affiché
bool mot_deja_affiche(const char *mot, hashset_t mots_affiches) {
    return cle_is_in_hashset((void *)mot, mots_affiches);
}

void extraire_mots_non_dictionnaire(const char *texte, hashset_t dictionnaire) {
    char *copie = strdup(texte); // Faire une copie modifiable du texte
    if (!copie) {
        perror("Erreur d'allocation mémoire");
        exit(EXIT_FAILURE);
    }

    // Délimiteurs pour extraire les mots (ponctuations et espaces)
    const char *delimiteurs = " ,.:;!-?\"'()\n\t";

    // Créer un ensemble pour garder trace des mots déjà affichés et eviter double affichacge ok 
    hashset_t mots_affiches = hashset_new(10, hash_function, key_comparaison, key_suppresion, key_print);

    char *mot = strtok(copie, delimiteurs);
    while (mot != NULL) {
        // Convertir le mot en minuscule pour ignorer la casse
        char *mot_lower = strdup(mot);  // Créer une copie du mot
        to_lower_case(mot_lower);  // Convertir en minuscule

        // Vérifier si le mot est dans le dictionnaire et s'il n'a pas déjà été affiché
        if (!cle_is_in_hashset(mot_lower, dictionnaire) && !mot_deja_affiche(mot_lower, mots_affiches)) {
            printf("Mot non dans le dictionnaire : %s \n", mot);

            // Ajouter le mot aux mots déjà affichés pour éviter les doublons
            hashset_put(mot_lower, mots_affiches);
        } else {
            free(mot_lower); // Libérer la mémoire allouée pour mot_lower car il a été traité
        }

        mot = strtok(NULL, delimiteurs);  // Passer au mot suivant
    }

    hashset_free(mots_affiches); // Libérer la mémoire du set des mots affichés
    free(copie); // Libérer la mémoire allouée pour la copie du texte
}
//pour le dessin des graphes 
void load_dictionnaire(const char *filename, hashset_t tab, int k) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Erreur d'ouverture du fichier");
        exit(EXIT_FAILURE);
    }

    char line[256];  // Buffer pour lire chaque ligne
    int count = 0;   // Compteur pour suivre le nombre de lignes lues
    while (fgets(line, sizeof(line), file) && count < k) {
        // Retirer le caractère de nouvelle ligne s'il est présent
        line[strcspn(line, "\n")] = '\0'; 

        // Créer une copie de la chaîne et l'ajouter à la table de hachage
        char *word = strdup(line);
        if (word) {
            hashset_put(word, tab);
        }

        count++;  // Incrémenter le compteur de lignes lues
    }

    fclose(file);
}

char *lire_fichier(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Erreur d'ouverture du fichier");
        exit(EXIT_FAILURE);
    }

    // Aller à la fin pour déterminer la taille du fichier
    fseek(file, 0, SEEK_END);
    long taille = ftell(file);
    rewind(file);

    // Allouer de la mémoire pour le contenu
    char *contenu = (char *)malloc((taille + 1) * sizeof(char));
    if (!contenu) {
        perror("Erreur d'allocation mémoire pour le fichier");
        fclose(file);
        exit(EXIT_FAILURE);
    }

    // Lire le contenu et fermer le fichier
    fread(contenu, 1, taille, file);
    contenu[taille] = '\0';  // Ajouter un caractère de fin
    fclose(file);

    return contenu;
}
