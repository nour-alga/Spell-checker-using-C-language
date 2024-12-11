#include "../include/dico.h"
//  on a effectuer des modification et on aimerais pas affecter les autres methode 
int newlecture(FILE* fp, char* mot) {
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
    strcpy(mot,inter);
    return 1;
}

//meme principe que précedent 
Dictionnaire charger_dictionnaire(FILE* fp, 
                                  void (*fprint_dict)(void *, FILE *), 
                                  void (*delete_dict)(void *), 
                                  int (*equal_dict)(const void *, const void *)) {
    if (!fp) {
        perror("Erreur : fichier non valide");
        exit(EXIT_FAILURE);
    }

    Dictionnaire dict = createDictionnaire(1000, fprint_dict, delete_dict, equal_dict);
    char mot[512];
    while (newlecture(fp, mot)) {
        char* mot_copy = strdup(mot);
        if (!mot_copy) {
            perror("Erreur : Ã‰chec de l'allocation de mÃ©moire pour le mot");
            Dictionary_free(dict);
            exit(EXIT_FAILURE);
        }
        Dictionary_append(mot_copy, dict);
    }
    fclose(fp);
    return dict;
}
//fonction pour le graph 
Dictionnaire charger_dictionnairek(FILE* fp, 
                                  void (*fprint_dict)(void *, FILE *), 
                                  void (*delete_dict)(void *), 
                                  int (*equal_dict)(const void *, const void *),
                                  int k) {
    if (!fp) {
        perror("Erreur : fichier non valide");
        exit(EXIT_FAILURE);
    }

    if (k <= 0) {
        fprintf(stderr, "Erreur : nombre d'éléments à charger doit être supérieur à 0\n");
        exit(EXIT_FAILURE);
    }

    Dictionnaire dict = createDictionnaire(1000, fprint_dict, delete_dict, equal_dict);
    char mot[512];
    int compteur = 0;

    while (compteur < k && newlecture(fp, mot)) {
        char* mot_copy = strdup(mot);
        if (!mot_copy) {
            perror("Erreur : Échec de l'allocation de mémoire pour le mot");
            Dictionary_free(dict);
            exit(EXIT_FAILURE);
        }
        Dictionary_append(mot_copy, dict);
        compteur++;
    }

    //fclose(fp);
    return dict;
}

//choix de tri justifier dans le rapport 
//Tri par fusion 
/*void merge(void** data, int left, int mid, int right, int (*equal_dict)(const void *, const void *)) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    void* L[n1], * R[n2];
    for (int i = 0; i < n1; i++) L[i] = data[left + i];
    for (int j = 0; j < n2; j++) R[j] = data[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (equal_dict(L[i], R[j]) <= 0) data[k++] = L[i++];
        else data[k++] = R[j++];
    }

    while (i < n1) data[k++] = L[i++];
    while (j < n2) data[k++] = R[j++];
}*/
//choix de tri justifier dans le rapport 
//Tri par fusion 
void merge(void** data, int left, int mid, int right, int (*equal_dict)(const void*,const  void*)) {
 int p1 = mid - left + 1;
 int p2 = right - mid;

 // Allocation dynamique pour regler le probleme de memoir 
 void** m1= malloc(p1 * sizeof(void*));
 void** m2 = malloc(p2 * sizeof(void*)); //R

 if (!m1 || !m2) {
 perror("Erreur d'allocation de mÃ©moire");
 exit(EXIT_FAILURE);
 }

 // Copie des Ã©lÃ©ments dans m1 et m2
 for (int i = 0; i < p1; i++) m1[i] = data[left + i];
 for (int j = 0; j < p2; j++) m2[j] = data[mid + 1 + j];

 int i = 0, j = 0, k = left;
 while (i < p1 && j < p2) {
 if (equal_dict(m1[i], m2[j]) <= 0) {
 data[k++] = m1[i++];
 } else {
 data[k++] = m2[j++];
 }
 }

 // Copie des Ã©lÃ©ments restants
 while (i < p1) data[k++] = m1[i++];
 while (j < p2) data[k++] = m2[j++];

 // LibÃ©ration de la mÃ©moire allouÃ©e
 free(m1);
 free(m2);
}

void merge_sort(void** data, int left, int right, int (*equal_dict)(const void *, const void *)) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        merge_sort(data, left, mid, equal_dict);
        merge_sort(data, mid + 1, right, equal_dict);
        merge(data, left, mid, right, equal_dict);
    }
}
void Dictionnairetrier(Dictionnaire dict, int (*equal_dict)(const void *, const void *)) {
    if (dict->actual_size > 1) {
        merge_sort(dict->data, 0, dict->actual_size - 1, equal_dict);
    }
}
//recherche dicotomique 
int recherche_dichotomique(Dictionnaire dict, const void* elem, int (*equal_dict)(const void *, const void *)) {
    int left = 0, right = dict->actual_size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        int cmp = equal_dict(elem, dict->data[mid]);
        if (cmp == 0) return mid;
        else if (cmp < 0) right = mid - 1;
        else left = mid + 1;
    }
    return -1;
}
 //notre verificateur orthographique 
void Motsnonappartenant(const char* fichier_texte, const char* fichier_dictionnaire, Dictionnaire mots_deja_affiches, 
                        void (*fprint_dict)(void *, FILE *), 
                        void (*delete_dict)(void *), 
                        int (*equal_dict)(const void *, const void *)) {
    // Charger le dictionnaire principal
    FILE* dict_fp = fopen(fichier_dictionnaire, "r");
    if (!dict_fp) {
        perror("Erreur : Échec d'ouverture du fichier dictionnaire");
        exit(EXIT_FAILURE);
    }

    Dictionnaire dict = charger_dictionnaire(dict_fp, fprint_dict, delete_dict, equal_dict);
    Dictionnairetrier(dict, equal_dict);

    // Charger le fichier texte
    FILE* texte_fp = fopen(fichier_texte, "r");
    if (!texte_fp) {
        perror("Erreur : Échec d'ouverture du fichier texte");
        Dictionary_free(dict);
        exit(EXIT_FAILURE);
    }

    char mot[512];
    while (newlecture(texte_fp, mot)) {
        if (strlen(mot) == 0 || mot[0] == '\0' || strspn(mot, " \t\n") == strlen(mot)) {
            continue;
        }

        // Vérifie si le mot n'est pas dans le dictionnaire principal
        if (recherche_dichotomique(dict, mot, equal_dict) == -1) {
            // Vérifie si le mot n'a pas déjà été affiché
            if (recherche_dichotomique(mots_deja_affiches, mot, equal_dict) == -1) {
                printf("Mots non appartenant : %s\n", mot);

                // Ajoute le mot dans `mots_deja_affiches`
                char* mot_copy = strdup(mot);
                if (!mot_copy) {
                    perror("Erreur : Échec de l'allocation de mémoire pour le mot");
                    fclose(texte_fp);
                    Dictionary_free(dict);
                    exit(EXIT_FAILURE);
                }
                Dictionary_append(mot_copy, mots_deja_affiches);
                Dictionnairetrier(mots_deja_affiches, equal_dict); // Trie pour maintenir l'ordre
            }
        }
    }

    fclose(texte_fp);
    Dictionary_free(dict);
}


void fprint_dict(void* elem, FILE* fp) {
    fprintf(fp, "%s\n", (char*)elem);
}

void delete_dict(void* mot) {
    free(mot);
}
//meme fonction que equalwords mais on la redefini pour ne pas avoir d'autre fichier 
int equal_dict(const void* a, const void* b) {
    return strcmp((const char*)a, (const char*)b);
}

/*int main() {
    clock_t start_time = clock();
    const char* fichier_dictionnaire = "../data/dict1.txt";
    const char* fichier_texte = "../data/text1.txt";
    Dictionnaire dict = createDictionnaire(1000, fprint_dict, delete_dict, equal_dict);

    Motsnonappartenant(fichier_texte, fichier_dictionnaire,dict , fprint_dict, delete_dict, equal_dict);
    clock_t end_time = clock();

    // Calcul de la durÃ©e en secondes
    double execution_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    // Afficher le temps d'exÃ©cution
    printf("Temps d'exÃ©cution : %.2f secondes\n", execution_time);
    return 0 ; 

    return 0;
}*/