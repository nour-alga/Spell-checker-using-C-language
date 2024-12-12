#ifndef LEXICO_PREFIXE_H
#define LEXICO_PREFIXE_H


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


typedef struct _node {
    char value;                 // Valeur du noeud (une lettre ou '\0' pour fin de mot)
    struct _node *sons;         // Pointeur vers le premier fils
    struct _node *brothers;     // Pointeur vers le frère
} *tree_t;


tree_t create_node(char value);
void add_word(tree_t *root, const char *word);
int search_word(tree_t root, const char *word);
void display_tree(tree_t root, char *buffer, int depth);
void free_tree(tree_t root);
int lecture(FILE* fp, char* mot);

int verifTexte(tree_t dictionary, FILE* text_file);

void nombre_noeud(tree_t root, int* compteur);

tree_t charger_arbrek(FILE* dict_fp, int k);

#endif