
#include "../include/recherche.h"
#include <ctype.h> 
void remplirdictionnaire(Dictionnaire dict, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Erreur lors de l'ouverture du fichier");
        return;
    }
    //900 par defaut c'est just la longeur du mot 
    char buffer[900];
    while (fgets(buffer, 900, file)) {
        if (buffer != NULL && strcspn(buffer, "\n") < 900) {
            buffer[strcspn(buffer, "\n")] = '\0';
            //dans cette boucle on va essayer de convertire le mots en minuscule pour comparaison 
            for (int i = 0; buffer[i]; i++) {
                buffer[i] = tolower(buffer[i]);
            }

            // Copier le mot dans la mémoire
            char *word = strdup(buffer);
            if (!word) {
                perror("Problème de copie de mémoire");
                return;
            }

            // on ajoute le mot dans le dictionnaire 
            Dictionary_append(word, dict);
        } else {
            perror("Format de mot invalide");
            break;
        }
    }

    fclose(file);
}
//remplir les k première ligne du citionnaire pour le graph 
void kremplirdictionnaire(Dictionnaire dict, const char *filename, int k) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Erreur lors de l'ouverture du fichier");
        return;
    }

    char buffer[900];
    int count = 0; // Compteur pour suivre le nombre de mots ajoutés
    while (fgets(buffer, 900, file) && count < k) {
        if (buffer != NULL && strcspn(buffer, "\n") < 900) {
            buffer[strcspn(buffer, "\n")] = '\0';

            // Convertir le mot en minuscule
            for (int i = 0; buffer[i]; i++) {
                buffer[i] = tolower(buffer[i]);
            }

            // Copier le mot dans la mémoire
            char *word = strdup(buffer);
            if (!word) {
                perror("Problème de copie de mémoire");
                fclose(file); // Ne pas oublier de fermer le fichier
                return;
            }

            // Ajouter le mot dans le dictionnaire
            Dictionary_append(word, dict);
            count++; // Incrémenter le compteur
        } else {
            perror("Format de mot invalide");
            break;
        }
    }

    fclose(file);
}



void mots_non_appartenant(const char* textname, Dictionnaire dictionnaire, Dictionnaire mot_deja_affiche){  
    FILE *text = fopen(textname, "r");
     if (!text) {
        perror("Erreur lors de l'ouverture du fichier texte");
        return ; 
    }
    int compteur =0 ;
    char inter[512];
    while(lecture(text, inter)){
        if(strlen(inter)>0 && (is_in_dictionnaire(inter, dictionnaire) == -1) && (is_in_dictionnaire(inter, mot_deja_affiche)) == -1){
            char* word = strdup(inter);
            if (!word) {
                perror("Erreur d'allocation mémoire pour un mot");
                continue;
            }
             printf("Mot non appartenant  : %s\n", word); 
             compteur ++ ;
             Dictionary_append(word, mot_deja_affiche);
             //if(!Dictionary_append(word , mot_deja_affiche)){
               // free(word);
             
            //afin d'eviter les doublons 
            
        }
    }
    printf ("on a %d mots non appartanant " , compteur);
    fclose(text);
}




void print_word(void *word, FILE *fp) {
    fprintf(fp, "%s\n", (char *)word);
}

void delete_word(void *word) {
    free(word);  // Libère la mémoire allouée pour un mot
}

int equal_words(const void *word1, const void *word2) {
    return strcmp((const char *)word1, (const char *)word2) == 0;
}

