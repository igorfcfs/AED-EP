#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "ep.h"


HASHMAP* createHashmap(size_t size){
    HASHMAP* hashmap=malloc(sizeof(HASHMAP));
    hashmap->nodeArr=calloc(size, sizeof(Node*));
    hashmap->palavrasUnicas=0;
    return hashmap;

}



int addWord(HASHMAP* hashmap, char* palavra, int linha, int* numComp){
    if(!palavra) return -1;
    char* temp=malloc(sizeof(char)*(strlen(palavra)+1));
    strcpy(temp, palavra);
    for(int i=0;temp[i]!='\0';i++)temp[i]=tolower(palavra[i]);
    size_t hashKey=hash_djb2(temp)%TAMANHO_HASH;
    Node* p=hashmap->nodeArr[hashKey];
    while(p){
        (*numComp)++;
        if(!(strcmp(temp, p->palavra))){
        if (p->linha[p->linhasIndice-1] != linha){
            if (p->linhasIndice >= p->limiteDeLinhas){
                p->limiteDeLinhas <<= 1;
                p->linha = realloc(p->linha, sizeof(int)*p->limiteDeLinhas);
            }
        p->linha[p->linhasIndice++] = linha;
        }
        p->qtdVezesApareceu++;
        free(temp);
        return 0;
        }
        p=p->prox;
    }
    Node* no=malloc(sizeof(Node));
    no->limiteDeLinhas=20;
    no->qtdVezesApareceu=1;
    no->linha=malloc(sizeof(int)*no->limiteDeLinhas);
    no->linha[0]=linha;
    no->linhasIndice=1;
    no->palavra=temp;

    no->prox=hashmap->nodeArr[hashKey];
    hashmap->nodeArr[hashKey]=no;
    return 1;

}
Node* getWordAux(HASHMAP* hashmap, char* palavra, int* numComp){
        char* temp=malloc(sizeof(char)*(strlen(palavra)+1));
        strcpy(temp, palavra);
        for(int i=0;temp[i]!='\0';i++)temp[i]=tolower(palavra[i]);

        size_t hashKey=hash_djb2(temp)%TAMANHO_HASH;
        if(!hashmap->nodeArr[hashKey]){
            free(temp);
            return NULL;
        }
        Node* p=hashmap->nodeArr[hashKey];
        while(p){
        (*numComp)++;
        if(!(strcmp(temp, p->palavra))){
            free(temp);
            return p;
        }
        p=p->prox;
    }
    free(temp);
    return NULL;

}
void getWord(HASHMAP* hashmap, char* palavra, char** linhas){
    int numCompa=0;
    Node* achou=getWordAux(hashmap, palavra, &numCompa);
    if(!achou){
        printf("Palavra '%s' nao encontrada.\n", palavra);
        printf("Numero de comparacoes: %d\n", numCompa);
        return;
    }

    printf("Existem %zu ocorrencias da palavra '%s' na(s) seguinte(s) linha(s):\n", achou->qtdVezesApareceu, palavra);
    for(int i=0;i<achou->linhasIndice;i++)printf("%0*d: %s\n",5, achou->linha[i], linhas[achou->linha[i]-1]);
    printf("Numero de comparacoes: %d\n", numCompa);

}

