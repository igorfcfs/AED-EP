#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "ep.h"

int main(int argc, char ** argv){

	FILE * in;
	char * linha;
	int contador_linha;

	if(argc == 3) {

		in = fopen(argv[1], "r");

        if(!in) return 1;
		contador_linha = 0;
 		linha = (char *) malloc((TAMANHO + 1) * sizeof(char));
        char** linhas=malloc(sizeof(char*)*TAMANHO);
        if(!strcmp("lista",argv[2])){
        int numComp=0;
        HASHMAP* hashmap=createHashmap(TAMANHO_HASH);
		while(in && fgets(linha, TAMANHO, in)){
                linha[strcspn(linha,"\n")]='\0';
                linhas[contador_linha]=malloc(sizeof(char)*(strlen(linha)+1));
                strcpy(linhas[contador_linha], linha);
                contador_linha++;
                char* token=strtok(linha,DELIM);
                while(token){
                    hashmap->palavrasUnicas+=addWord(hashmap,token, contador_linha, &numComp);
                    token=strtok(NULL,DELIM);
                }

		}
        fclose(in);
        printf("Arquivo: '%s'\n", argv[1]);
        printf("Tipo de indice: 'lista'\n");
        printf("Numero de linhas no arquivo: %d\n", contador_linha);
        printf("Total de palavras unicas indexadas: %zu\n", hashmap->palavrasUnicas);
        printf("Numero de comparacoes realizadas para a construcao do indice: %d\n", numComp);
		while(1){
            printf("> ");
            if(!fgets(linha, TAMANHO, stdin)) break;
            linha[strcspn(linha,"\n")]='\0';
            char temp[7]="busca ";
            int isValid=1;
            if(!strcmp(linha, "fim"))break;
            int i;
            for(i=0;i<6;i++){

                if(linha[i]!=temp[i]){
                    isValid=0;
                    break;
                }
            }
            if(!isValid){
                 printf("Opcao invalida!\n");
                 continue;
            }
            getWord(hashmap,(linha+i), linhas);
		}


		return 0;
	} else if(!strcmp("arvore",argv[2])){
        arvoreB* arvore=createArvoreB();
        int numComp=0;
		while(in && fgets(linha, TAMANHO, in)){
                linha[strcspn(linha,"\n")]='\0';
                linhas[contador_linha]=malloc(sizeof(char)*(strlen(linha)+1));
                strcpy(linhas[contador_linha], linha);
                contador_linha++;
                char* token=strtok(linha,DELIM);
                while(token){
                    arvore->palavrasUnicas+=addWordB(arvore,token, contador_linha, &numComp);
                    token=strtok(NULL,DELIM);
                }

		}

        printf("Arquivo: '%s'\n", argv[1]);
        printf("Tipo de indice: 'arvore'\n");
        printf("Numero de linhas no arquivo: %d\n", contador_linha);
        printf("Total de palavras unicas indexadas: %zu\n", arvore->palavrasUnicas);
        printf("Altura da arvore: %d\n", tamanhoArvore(arvore));
        printf("Numero de comparacoes realizadas para a construcao do indice: %d\n", numComp);
		while(1){
            printf("> ");
            if(!fgets(linha, TAMANHO, stdin)) break;
            linha[strcspn(linha,"\n")]='\0';
            char temp[7]="busca ";
            int isValid=1;
            if(!strcmp(linha, "fim"))break;
            int i;
            for(i=0;i<6;i++){

                if(linha[i]!=temp[i]){
                    isValid=0;
                    break;
                }
            }
            if(!isValid){
                 printf("Opcao invalida!\n");
                 continue;
            }
            getWordB(arvore,(linha+i), linhas);
		}

	}
	}

	return 0;
}
