#ifndef DICT_H
#define DICT_H


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Ensemble.h"
#include <ctype.h>
#include <stdbool.h> // Pour utiliser bool


unsigned int hash_function(const void *key);
int key_comparaison(const void *a, const void *b); 
void key_print(void *key, FILE *out) ; 
void load_dictionnaire (const char *filename, hashset_t tab); 
void *key_suppresion(void *key); 
char *to_lower_case(char *str);
bool mot_deja_affiche(const char *mot, hashset_t mots_affiches); 
#endif