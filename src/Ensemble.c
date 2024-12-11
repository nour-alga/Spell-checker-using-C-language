#include "../include/Ensemble.h"

// Fonction de création de la table de hachage
hashset_t hashset_new(int n, unsigned int (*hash_fonction)(const void*) ,int (*key_comparaison)(const void*, const void*),void *(*key_suppresion)(void *),void (*key_print)(void *, FILE *) ) {
    hashset_t  tab =  (hashset_t )malloc(sizeof(*tab));
    if (!tab) {
        perror("Erreur d'allocation de mémoire pour la table de hachage.\n");
        exit(EXIT_FAILURE);
    }
   tab->cases = (hashset_node_t *)calloc(n, sizeof(hashset_node_t));

    if (!tab->cases) {
        perror("Erreur d'allocation de mémoire pour les cases.\n");
        free(tab);
        exit(EXIT_FAILURE);
       
    }
    //initialisation 
    tab->nombrecase = 0 ;
    tab->taille = n ; 
    tab->hash_fonction = hash_fonction;
    tab->key_comparaison = key_comparaison;
    tab->key_suppresion = key_suppresion ; 
    tab->key_print = key_print ;

    return tab;
}
// on definit une fonction pour redimentionner notre table de hashage 
void  redimentionnement(unsigned int factor, hashset_t tab) {
    unsigned int new_taille = tab->taille * factor;
    hashset_node_t *new_data = calloc(new_taille, sizeof(hashset_node_t));
    if (!new_data) {
        fprintf(stderr, "Erreur : Impossible de redimensionner la table de hachage\n");
        return; // Gestion d'erreur        
    }

    // Réinsérer les anciennes données dans la nouvelle table
    for (unsigned int i = 0; i < tab->taille; i++) {
        if (tab->cases[i].etat == OCCUPE) {
            //on definit l'indexe ou on va mettre la cle 
            unsigned int index = tab->cases[i].valeur % new_taille;
            //s'assurer qu'il nya pas d element sinon choisire un aure element 
            while (new_data[index].etat == OCCUPE) {
                index = (index + 1) % new_taille; 
            }
            new_data[index] = tab->cases[i];
        }
    }

    free(tab->cases); // Libérer l'ancien tableau
    tab->cases = new_data;
    tab->taille = new_taille;
    //printf("redimentionnement de la table de facteur %d avec succes\n" , factor );
}

// Fonction d'ajout d'un élément dans la table de hachage
void hashset_put(void *clee, hashset_t tab) {
    // Des que notre table de hashage est rempli de 60 prc on commence notre redimentionnement ok ! 
    if (tab->nombrecase >= tab->taille* 0.6) {
        redimentionnement(2, tab); // Double la taille si nécessaire
        if (!tab->cases) {
            fprintf(stderr, "Erreur critique : redimensionnement échoué\n");
            return; // Arrêt si la table est corrompue
        }
    }
    
    unsigned int valeur = tab->hash_fonction(clee);
    unsigned int index = valeur % tab->taille;
    unsigned int limite = index;

    while (tab->cases[index].etat == OCCUPE) {
        if (tab->key_comparaison(tab->cases[index].cle, clee) == 0) {
            return; // Clé déjà existante
        }
        index = (index + 1) % tab->taille;
        if (index == limite) {
            fprintf(stderr, "Erreur : table pleine\n");
            return;
        }
    } 
    tab->nombrecase++;
    tab->cases[index].etat = OCCUPE;
    tab->cases[index].cle = clee;
    tab->cases[index].valeur = valeur;      
}
//fonction de recherche de cle 
int cle_is_in_hashset(void *clee, hashset_t tab) {
    unsigned int valeur = tab->hash_fonction(clee);
    unsigned int index = valeur % tab->taille;
    unsigned int limite = index;

    while (tab->cases[index].etat != VIDE) {
        if (tab->cases[index].etat == OCCUPE &&
            tab->key_comparaison(tab->cases[index].cle, clee) == 0) {
           // printf("cle retrouver ");
            return 1; // Clé trouvée
            
        }
        index = (index + 1) % tab->taille;
        if (index == limite) {
            break;
        }
    }  
    //printf("cle n'appartient pas "); 
    return 0; // Clé introuvable
}
void hashset_free(hashset_t tab) {
    if (!tab) return;

    // Libérer chaque élément du tab
    for (unsigned int i = 0; i < tab->taille; i++) {
        if (tab->cases[i].etat == OCCUPE) {
            // Libérer la clé associée
            tab->key_suppresion(tab->cases[i].cle);
        }
    }

    // Libérer la table de hachage elle-même
    free(tab->cases);
    // Libérer la structure du tab
    free(tab);
}



void hashset_printf(hashset_t table) {
    for (unsigned int i = 0; i < table->taille; i++) {
        if (table->cases[i].etat == OCCUPE) {
            table->key_print(table->cases[i].cle, stdout);
            printf("\n");
        }
    }
}

