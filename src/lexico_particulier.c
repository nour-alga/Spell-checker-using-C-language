#include "lexico_particulier.h"




// Fonction pour créer un nouveau nœud
TrieNode* createNode() {
    TrieNode *node = (TrieNode *)malloc(sizeof(TrieNode));
    if (!node) {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }
    node->isEndOfWord = false;

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        node->children[i] = NULL; // Initialisation explicite à NULL
    }

    return node;
}


void insert(TrieNode *root, const char *word) {
    TrieNode *current = root;

    while (*word) {
        if (isalpha(*word)) { // Vérifie si le caractère est une lettre
            int index = tolower(*word) - 'a'; // Calcul de l'index
            if (index < 0 || index >= ALPHABET_SIZE) {
                fprintf(stderr, "Caractère invalide détecté : %c\n", *word);
                return;
            }
            if (!current->children[index]) {
                current->children[index] = createNode();
            }
            current = current->children[index];
        }
        word++;
    }
    current->isEndOfWord = true;
}


// Fonction pour rechercher un mot dans le trie
bool search(TrieNode *root, const char *word) {
    TrieNode *current = root;

    while (*word) {
        int index = tolower(*word) - 'a';
        if (index < 0 || index >= ALPHABET_SIZE) {
            return false;
        }
        if (!current->children[index]) {
            return false; // Lettre absente, mot non trouvé
        }
        current = current->children[index];
        word++;
    }
    return current->isEndOfWord;
}

// Fonction pour libérer la mémoire du trie
void freeTrie(TrieNode *root) {
    if (!root) return;

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (root->children[i]) {
            freeTrie(root->children[i]); // Libération récursive des enfants
        }
    }

    free(root); // Libération du nœud courant
}




int lecture(FILE* fp, char* mot) {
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


int verifierTexte(TrieNode *dictionary, FILE* text_file) {
    char word[512];

    // Vérification du texte
    printf("Mots absents du dictionnaire :\n");
    while (lecture(text_file, word)) {
        if (!search(dictionary, word)) {
            printf("%s\n", word);
        }
    }
    return EXIT_SUCCESS;
}

TrieNode* charger_arbre_particulier_k(FILE* dict_fp, int k) {
    TrieNode* dictionary = createNode();
    char word[512];
    int count = 0;
    while (lecture(dict_fp, word) && count < k) {
        insert(dictionary, word);
        count++;
    }
    return dictionary;
}



void nombre_Node( TrieNode* root, int* compteur) {
    if (root == NULL) {
        return;
    }

    // Incrémenter le compteur pour le nœud courant
    (*compteur)++;

    // Compter les nœuds des fils récursivement
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        nombre_Node(root->children[i], compteur);
    }
}


// Fonction récursive pour afficher les mots stockés dans le Trie
void displayTrie(TrieNode *root, char *prefix, int depth) {
    if (root->isEndOfWord) {
        prefix[depth] = '\0'; // Terminer le mot
        printf("%s\n", prefix); // Afficher le mot
    }

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (root->children[i]) {
            prefix[depth] = 'a' + i; // Ajouter la lettre courante au mot
            displayTrie(root->children[i], prefix, depth + 1); // Appel récursif pour les enfants
        }
    }
}

// Fonction pour appeler `displayTrie` avec un point de départ propre
void printTrie(TrieNode *root) {
    char prefix[512]; // Buffer pour stocker les mots
    displayTrie(root, prefix, 0);
}