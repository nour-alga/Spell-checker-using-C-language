#ifndef LEXICO_PARTICULIER_H
#define LEXICO_PARTICULIER_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#define ALPHABET_SIZE 26

// Structure pour un nœud de l'arbre
typedef struct TrieNode {
    struct TrieNode *children[ALPHABET_SIZE];
    bool isEndOfWord; // Indique si ce nœud marque la fin d'un mot
} TrieNode;

TrieNode* createNode();
void insert(TrieNode *root, const char *word);
bool search(TrieNode *root, const char *word);
void freeTrie(TrieNode *root);
int lecture(FILE* fp, char* mot);

int verifierTexte(TrieNode *dictionary, FILE* text_file);

TrieNode* charger_arbre_particulier_k(FILE* dict_fp, int k);

void nombre_Node( TrieNode* root, int* compteur);

void displayTrie(TrieNode *root, char *prefix, int depth);
void printTrie(TrieNode *root);


#endif