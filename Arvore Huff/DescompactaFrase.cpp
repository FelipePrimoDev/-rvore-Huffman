#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <conio2.h>
#include <string.h>
#include "Tad.h"
#include <locale.h>


void exibeHuff(Tree *raiz, int n) {
    if(raiz != NULL)    {
        exibeHuff(raiz->dir, n + 1);
        for(int i = 0; i < 5*n; i++)
            printf(" ");
        printf("(%d)\n", raiz->codigo);
        exibeHuff(raiz->esq, n + 1);
    }
}

Tree *Criano(int codigo){
	Tree *t;
	t = (Tree*)malloc(sizeof(Tree));
	t->codigo=codigo;
	t->esq= NULL;
	t->dir = NULL;
	
	return t;
}

void CreateNo(Tree **raiz, char huff[], int simbolo){
	int i=0;
	if(*raiz==NULL){
		*raiz = (Tree*)malloc(sizeof(Tree));
		(*raiz)->esq = NULL;
		(*raiz)->dir = NULL;
		(*raiz)->codigo = -1;
	}
	Tree *aux = *raiz;
	
	while(i<strlen(huff)-1){
		if(huff[i]=='0'){
			if(aux->esq == NULL){
				aux->esq = Criano(-1);
			}
			aux = aux->esq;
			
		}else{
			if(aux->dir == NULL){
				aux->dir = Criano(-1);
			}
			aux = aux->dir;
		}
		i++;
	}

	
	if(huff[i]=='0'){
		aux->esq = Criano(simbolo);	
		
	}else{
		aux->dir = Criano(simbolo);
				
	}
	
}

void ExibeFrase(int simbolo){
	FILE *ptr = fopen("Huffman.dat","rb+");
	TpHuff aux;
	rewind(ptr);
	fread(&aux,sizeof(TpHuff),1, ptr);
	
	while(!feof(ptr) && aux.simbolo!=simbolo)
		fread(&aux,sizeof(TpHuff),1, ptr);
	
	if(!feof(ptr))
		printf("%s", aux.palavra);
		
	fclose(ptr);
}



void BuscaTree(Tree *raiz, int cod[], int tam){
	int i=0;
	Tree *aux = raiz;
	while(i<tam){
		if(!Ehfolha(aux)){
			if(cod[i]==1)
				aux=aux->dir;
			else
				aux=aux->esq;
			i++;
		}	
		else{
			ExibeFrase(aux->codigo);
			aux = raiz;
		}	
		
	}
	
}



void DescompactaFrase(Tree *raiz){
	Byte ub;
	int codigo[10000];
	FILE *ptr = fopen("Frase.dat","rb+");
	fread(&ub.num,sizeof(unsigned char),1,ptr);
	int i=0;
	while(!feof(ptr)){
		codigo[i++]=ub.bi.b7;
		codigo[i++]=ub.bi.b6;
	 	codigo[i++]=ub.bi.b5;
	 	codigo[i++]=ub.bi.b4;
	 	codigo[i++]=ub.bi.b3;
	 	codigo[i++]=ub.bi.b2;
	 	codigo[i++]=ub.bi.b1;
	 	codigo[i++]=ub.bi.b0;
		fread(&ub.num,sizeof(unsigned char),1,ptr);	
	}
	
	for(int j=0;j<i;j++)
		printf("%d", codigo[j]);
		
 	printf("\n\n");
	
	fclose(ptr);
	printf("\n\n");
	BuscaTree(raiz, codigo, i);
}

	
Tree *CreateTree(){
	Tree *raiz = NULL;
	FILE *ptr = fopen("Frase.dat","rb+");
	FILE *ptrH = fopen("Huffman.dat","rb+");
	TpHuff aux;
	fread(&aux,sizeof(TpHuff),1,ptrH);
	while(!feof(ptrH)){
		CreateNo(&raiz, aux.huff, aux.simbolo);
		fread(&aux,sizeof(TpHuff),1,ptrH);
	}
	fclose(ptr);
	//exibeHuff(raiz, 0);
	DescompactaFrase(raiz);
}



int main(){
	CreateTree();
}
