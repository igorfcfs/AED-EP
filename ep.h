#include <stdlib.h>
#include <stdio.h>
#define TAMANHO 10000
#define DELIM " \t\r\n!\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~"
#define TAMANHO_HASH 10000
//Hashmap
typedef struct Node{
    char* palavra;
    int* linha;
    size_t qtdVezesApareceu;
    size_t limiteDeLinhas;
    size_t linhasIndice;
    struct Node* prox;

}Node;
typedef struct HASHMAP{
    Node** nodeArr;
    size_t palavrasUnicas;
}HASHMAP;
HASHMAP* createHashmap(size_t size);
static inline size_t hash_djb2(const char *str) {
    size_t hash = 5381;
    int c;

    while ((c = (unsigned char)*str++)) {
        hash = ((hash << 5) + hash) + c;
    }

    return hash;
}
int addWord(HASHMAP* hashmap, char* palavra, int linha,int* numComp);
Node* getWordAux(HASHMAP* hashmap, char* palavra, int* numComp);
void getWord(HASHMAP* hashmap, char* palavra,char** linhas);

//Arvore binaria
typedef struct NodeB{
    char* palavra;
    int* linha;
    size_t qtdVezesApareceu;
    size_t limiteDeLinhas;
    size_t linhasIndice;
    struct NodeB* left;
    struct NodeB* right;

}NodeB;
typedef struct arvoreB{
    NodeB* raiz;
    size_t palavrasUnicas;
}arvoreB;
arvoreB* createArvoreB();

int alturaAux(NodeB* raiz);
int tamanhoArvore(arvoreB* arvore);

int addWordB(arvoreB* arvore, char* palavra, int linha,int* numComp);
NodeB* getWordAuxB(arvoreB* arvore, char* , int* numComp);
void getWordB(arvoreB* arvore, char* palavra,char** linhas);
