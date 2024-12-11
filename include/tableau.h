#ifndef TABLEAU_H          
#define TABLEAU_H      

#include <stdio.h> 
#include <stdlib.h>
#include <strings.h>
#include <string.h>
#include "lecture.h"

// Définition d'une structure générique pour représenter un dictionnaire
typedef struct {
    void **data;           // Tableau générique pour stocker les éléments
    size_t max_size;       // Taille maximale du tableau
    size_t actual_size;    // Nombre d'éléments actuels dans le tableau

    // Pointeurs de fonction pour gérer les données
    void (*fprint_dict)(void *, FILE *);            // Fonction pour imprimer un élément
    void (*delete_dict)(void *);                    // Fonction pour libérer un élément
    int (*equal_dict)(const void *, const void *);  // Fonction pour comparer deux éléments
} *Dictionnaire; 
Dictionnaire Dictionary_append(void *e, Dictionnaire dict); 
Dictionnaire createDictionnaire(size_t initial_size, 
                                void (*fprint_dict)(void *, FILE *), 
                                void (*delete_dict)(void *), 
                                int (*equal_dict)(const void *, const void *));

void print_dictionnary(Dictionnaire t );
int is_in_dictionnaire( const void *e, Dictionnaire dict);
void Dictionary_free(Dictionnaire dict);  
int partition(void **data, int low, int high, int (*equal_dict)(const void *, const void *));
#endif   
