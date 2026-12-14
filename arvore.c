#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "ep.h"


arvoreB* createArvoreB(){
    arvoreB* arvore=calloc(1,sizeof(arvoreB));
    arvore->palavrasUnicas=0;
    return arvore;

}
int alturaAux(NodeB* raiz) {
    if (raiz == NULL)
        return 0;

    int alturaEsq = alturaAux(raiz->left);
    int alturaDir = alturaAux(raiz->right);

    return 1 + (alturaEsq > alturaDir ? alturaEsq : alturaDir);
}

int tamanhoArvore(arvoreB* arvore) {
    return alturaAux(arvore->raiz)-1;
}


int addWordB(arvoreB* arvore, char* temp, int linha, int* numComp){
    if(!temp) return -1;
    NodeB* p=arvore->raiz;
    char* palavra =malloc(sizeof(char)*(strlen(temp)+1));
    strcpy(palavra, temp);
    for(int i=0;palavra[i]!='\0';i++)palavra[i]=tolower(palavra[i]);
    if(arvore->raiz==NULL){
                NodeB* no=malloc(sizeof(NodeB));
                no->limiteDeLinhas=20;
                no->qtdVezesApareceu=1;
                no->linha=malloc(sizeof(int)*no->limiteDeLinhas);
                no->linha[0]=linha;
                no->linhasIndice=1;
                no->palavra=palavra;
                no->left=NULL;
                no->right=NULL;
                arvore->raiz=no;
                return 1;
    }
    while(p){
        (*numComp)++;
        int cmp=strcmp(palavra, p->palavra);
        if(!cmp){
            if (p->linha[p->linhasIndice-1] != linha){
                if (p->linhasIndice >= p->limiteDeLinhas){
                    p->limiteDeLinhas <<= 1;
                    p->linha = realloc(p->linha, sizeof(int)*p->limiteDeLinhas);
            }
        p->linha[p->linhasIndice++] = linha;
        }
        p->qtdVezesApareceu++;
        free(palavra);
        return 0;

        } else if(cmp>0){
            if(!p->right){
                NodeB* no=malloc(sizeof(NodeB));
                no->limiteDeLinhas=20;
                no->qtdVezesApareceu=1;
                no->linha=malloc(sizeof(int)*no->limiteDeLinhas);
                no->linha[0]=linha;
                no->linhasIndice=1;
                no->palavra=palavra;
                no->left=NULL;
                no->right=NULL;
                p->right=no;
                return 1;
            }
            p=p->right;
        }else{
            if(!p->left){
                NodeB* no=malloc(sizeof(NodeB));
                no->limiteDeLinhas=20;
                no->qtdVezesApareceu=1;
                no->linha=malloc(sizeof(int)*no->limiteDeLinhas);
                no->linha[0]=linha;
                no->linhasIndice=1;
                no->palavra=palavra;
                no->left=NULL;
                no->right=NULL;
                p->left=no;
                return 1;
            }
            p=p->left;
        }

    }
    return -1;

}
NodeB* getWordAuxB(arvoreB* arvore, char* temp, int* numComp){

        NodeB* p=arvore->raiz;
        char* palavra =malloc(sizeof(char)*(strlen(temp)+1));
        strcpy(palavra, temp);
        for(int i=0;palavra[i]!='\0';i++)palavra[i]=tolower(palavra[i]);
        while(p){

        int cmp=strcmp(palavra, p->palavra);
        (*numComp)++;
        if(!cmp){
            free(palavra);
            return p;
        } else if(cmp>0){
        p=p->right;
        } else{
        p=p->left;
        }

    }
    free(palavra);
    return NULL;

}
void getWordB(arvoreB* arvore, char* palavra,char** linhas){
    int numComp=0;
    NodeB* achou=getWordAuxB(arvore, palavra, &numComp);
    if(!achou){
        printf("Palavra '%s' nao encontrada.\n", palavra);
        printf("Numero de comparacoes: %d\n", numComp);
        return;
    }

    printf("Existem %zu ocorrencias da palavra '%s' na(s) seguinte(s) linha(s):\n", achou->qtdVezesApareceu, palavra);
    for(int i=0;i<achou->linhasIndice;i++)printf("%0*d: %s\n",5, achou->linha[i], linhas[achou->linha[i]-1]);
    printf("Numero de comparacoes: %d\n", numComp);



}

