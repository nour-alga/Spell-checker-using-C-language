#include "../include/tableau.h"
//creation de dictionnaire en utilisant la générecité 
Dictionnaire createDictionnaire(size_t initial_size, 
                                void (*fprint_dict)(void *, FILE *), 
                                void (*delete_dict)(void *), 
                                int (*equal_dict)(const void *, const void *)) {
    Dictionnaire dict = malloc(sizeof(*dict));
    if (!dict) {
        fprintf(stderr, "Erreur : Allocation de mémoire échouée pour le dictionnaire.\n");
        exit(EXIT_FAILURE);
    }
    dict->data = malloc(initial_size * sizeof(void *));
    if (!dict->data) {
        fprintf(stderr, "Erreur : Allocation de mémoire échouée pour les données.\n");
        free(dict);
        exit(EXIT_FAILURE);
    }
    dict->max_size = initial_size;
    dict->actual_size = 0;
    dict->fprint_dict = fprint_dict;
    dict->delete_dict = delete_dict;
    dict->equal_dict = equal_dict;
    return dict;
}
//ajout d'element dans le Dictionnaire 

Dictionnaire Dictionary_append(void *e, Dictionnaire dict) {
    if (dict->actual_size == dict->max_size) {
        dict->max_size *= 2;
        void **temp = realloc(dict->data, dict->max_size * sizeof(void *));
        if (!temp) {
            fprintf(stderr, "Erreur : Réallocation échouée\n");
            return NULL;
        }
        dict->data = temp;
    }
    dict->data[dict->actual_size++] = e;
    return dict;
}
//afficher le dictionnaire 
void print_dictionnary(Dictionnaire t){
  for(int i=0; i<t->actual_size; i++){
    t->fprint_dict(t->data[i],stdout);
    
  }
  printf("\n");
}
// s'assurer ou pas si un element appart au dict 
int is_in_dictionnaire( const void *e, Dictionnaire dict) {
    if (!dict) return -1;
    for (size_t i = 0; i < dict->actual_size; i++) {
        if (dict->equal_dict(e, dict->data[i])) {
            return (int)i; // Retourne l'index si trouvé
        }
    }
    return -1; // Non trouvé
}
void Dictionary_free(Dictionnaire dict) {
    if (!dict) return;
    for (size_t i = 0; i < dict->actual_size; i++) {
        dict->delete_dict(dict->data[i]);
    }
    free(dict->data);
    free(dict);
}



