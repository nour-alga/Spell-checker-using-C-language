
#include "recherche.h"
void remplirdictionnaire(Dictionnaire dict, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Erreur lors de l'ouverture du fichier");
        return;
    }

    char buffer[900];
    while (fgets(buffer, 900, file)) {
        if (buffer != NULL && strcspn(buffer, "\n") < 900) {
            buffer[strcspn(buffer, "\n")] = '\0';

            // Copier le mot dans la mémoire
            char *word = strdup(buffer);
            if (!word) {
                perror("Problème de copie de mémoire");
                return;
            }

            // Ajouter le mot au dictionnaire
            Dictionary_append(word, dict);
        } else {
            perror("Format de mot invalide");
            break;
        }
    }

    fclose(file);
}
//fonction du prof avec modification minime utiliser pour lire le texte 
int lecture(FILE* fp, char* mot) {
    char inter[512];
    int j,c;
    j=0;
    do {
        c=fgetc(fp);
        if (c==EOF) return 0;
        if (c=='\n' || c=='\r') break;
        if (!ispunct(c) && !isspace(c)) inter[j++]=c;
        else if (c=='\'') j=0;
        else if (c=='-' && j) inter[j++]=c;
        else if (c==' ') {
        if (j && ispunct(inter[j-1])) j--;
        else break;
        }
        else  break;
    } while (1);
    if (j && inter[j-1]=='-') j--;
    inter[j]=0;
    // Supprimer les espaces en dÃ©but et fin de la chaÃ®ne (trim)
    char* start = inter;
    while (isspace(*start)) start++;
    char* end = start + strlen(start) - 1;
    while (end > start && isspace(*end)) *end-- = '\0';
    strcpy(mot,inter);
    // return strlen(mot) > 0 ? 1 : 0; // Retourne 1 si mot n'est pas vide
    return 1;
}

void mots_non_appartenant(const char* textname, Dictionnaire dictionnaire, Dictionnaire mot_deja_affiche){
    FILE *text = fopen(textname, "r");
     if (!text) {
        perror("Erreur lors de l'ouverture du fichier texte");
        return ; 
    }
    
    char inter[512];
    while(lecture(text, inter)){
        if(strlen(inter)>0 && (is_in_dictionnaire(inter, dictionnaire) == -1) && (is_in_dictionnaire(inter, mot_deja_affiche)) == -1){
            char* word = strdup(inter);
            if (!word) {
                perror("Erreur d'allocation mémoire pour un mot");
                continue;
            }
             printf("Mot non appartenant  : %s\n", word); 
            //afin d'eviter les doublons 
            Dictionary_append(word, mot_deja_affiche);
        }
    }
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
