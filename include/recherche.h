
#ifndef RECH_H          
#define RECH_H   
#include "tableau.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "lecture.h"
void remplirdictionnaire(Dictionnaire dict, const char *filename);
int lecture(FILE* fp, char* mot);
void mots_non_appartenant(const char* textname, Dictionnaire dictionnaire, Dictionnaire mot_deja_affiche);
void print_word(void *word, FILE *fp);
void delete_word(void *word); 
int equal_words(const void *word1, const void *word2);
void kremplirdictionnaire(Dictionnaire dict, const char *filename, int k);

// char *to_lower_case(char *str);
// bool mot_deja_affiche(const char *mot, Dictionnaire mots_affiches); 
#endif