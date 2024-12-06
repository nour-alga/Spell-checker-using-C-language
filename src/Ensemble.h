#ifndef ENSEMBLE_H
#define ENSEMBLE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum { VIDE, OCCUPE } hash_etat_t; 
// Définition du noeud de la table de hachage
typedef struct hashset_node {
    void* cle;
    unsigned int valeur ; //dans notre cas valeur associé a la clé 
    hash_etat_t etat ; //etat de notre case 
} hashset_node_t;

// on prend on considération les collisions 


// Définition de la table de hachage
typedef struct {
    hashset_node_t *cases; //tableau dynamique contenant des cellules 
    int nombrecase;
    unsigned int (*hash_fonction)(const void*); //fonction de hashage qui sera adapté à notre cas de dictionnaire 
    int (*key_comparaison)(const void*, const void*);
    //void(*free_data)(void *); 
    void *(*key_suppresion)(void *);       
    void (*key_print)(void *, FILE *);     
    unsigned int taille ; //taille du tableau 
} * hashset_t;

// Déclaration des fonctions
hashset_t hashset_new(int n, unsigned int (*hash_fonction)(const void*) ,int (*key_comparaison)(const void*, const void*),void *(*key_suppresion)(void *),void (*key_print)(void *, FILE *) ); 
void redimentionnement(unsigned int factor, hashset_t tab);
void hashset_put(void *clee, hashset_t tab);
int cle_is_in_hashset(void *clee, hashset_t tab); 
void hashset_printf(hashset_t table); 
void hashset_free(hashset_t set) ;
#endif