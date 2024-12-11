#ifndef DICO_H
#define DICO_H
#include "tableau.h"
#include <ctype.h>
#include <time.h>
int newlecture(FILE* fp, char* mot);
Dictionnaire charger_dictionnaire(FILE* fp, 
                                  void (*fprint_dict)(void *, FILE *), 
                                  void (*delete_dict)(void *), 
                                  int (*equal_dict)(const void *, const void *)) ;
void merge(void** data, int left, int mid, int right, int (*equal_dict)(const void*, const void*));
void merge_sort(void** data, int left, int right, int (*equal_dict)(const void *, const void *));    
void Dictionnairetrier(Dictionnaire dict, int (*equal_dict)(const void *, const void *));
void Motsnonappartenant(const char* fichier_texte, const char* fichier_dictionnaire, Dictionnaire mots_deja_affiches, 
                        void (*fprint_dict)(void *, FILE *), 
                        void (*delete_dict)(void *), 
                        int (*equal_dict)(const void *, const void *));
                        int recherche_dichotomique(Dictionnaire dict, const void* elem, int (*equal_dict)(const void *, const void *));
void fprint_dict(void* elem, FILE* fp);
void delete_dict(void* elem);
int equal_dict(const void* a, const void* b) ;
Dictionnaire charger_dictionnairek(FILE* fp, 
                                  void (*fprint_dict)(void *, FILE *), 
                                  void (*delete_dict)(void *), 
                                  int (*equal_dict)(const void *, const void *),
                                  int k);
                      
#endif 
