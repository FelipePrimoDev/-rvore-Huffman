#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <conio2.h>
#include <string.h>
#include "Tad.h"
#include <locale.h>


 

void Exibe(TpLista *list){
	
	while(list!=NULL){
		printf("Palavra:%-10s\t|freq:%d  |\tcodigo: %-4d ||\t HUFF: %s\n", list->palavra, list->frequencia, list->simbolo, list->huff);
		list= list->prox;
	}	
}


char SearchContent(char subs[], TpLista **list){ // aqui eu procuro na lista se ja existe a palavra que eu to buscando //funfuf
	TpLista *aux;
	
	if(*list==NULL){
		(*list) = (TpLista*)malloc(sizeof(TpLista));
		(*list)->prox = NULL;
		strcpy((*list)->palavra, subs);
		(*list)->frequencia = 1;
		
	}else
		if(stricmp((*list)->palavra,subs)==0){
			(*list)->frequencia++;
		}
		else{
			aux = (*list);
			while(aux->prox!=NULL && stricmp(aux->palavra,subs)!=0)
				aux= aux->prox;
			
			if(stricmp(aux->palavra,subs)!=0){
				aux->prox = (TpLista*)malloc(sizeof(TpLista));
				strcpy(aux->prox->palavra, subs);
				aux->prox->frequencia = 1;
				aux->prox->prox = NULL;
			}else{
				aux->frequencia++;
			}
		}	
}

void SortList(TpLista **list){ // funf
	TpLista *prox;
	TpLista *atual;
	char aux[30];
	int freq;
	int sim;
	
	atual = *list;
	while(atual!=NULL){
		prox = atual->prox;
		while(prox!=NULL){
			if(atual->frequencia > prox->frequencia){
				strcpy(aux, atual->palavra);
				freq = atual->frequencia;
				sim = atual->simbolo;
				
				strcpy(atual->palavra, prox->palavra);
				atual->frequencia = prox->frequencia;
				atual->simbolo = prox->simbolo;
	
				strcpy(prox->palavra, aux);
				prox->frequencia = freq;
				prox->simbolo = sim;
			}
			prox = prox->prox;
		}
		atual = atual->prox;
	}
}

void SortListDesc(TpLista **list){// funf
	TpLista *prox;
	TpLista *atual;
	char aux[30];
	int freq;
	
	atual = *list;
	while(atual!=NULL){
		prox = atual->prox;
		while(prox!=NULL){
			if(atual->frequencia<prox->frequencia){
				strcpy(aux, atual->palavra);
				freq = atual->frequencia;
				
				strcpy(atual->palavra, prox->palavra);
				atual->frequencia = prox->frequencia;
	
				strcpy(prox->palavra, aux);
				prox->frequencia = freq;
				
			}
			prox = prox->prox;
		}
		atual = atual->prox;
	}
}


void BuildList(TpLista **list, char text[]){ // aqui eu construo a lista da arvore de Huffman // funfando com nova estrutura
	char substring[20];
	int i=0;
	int j=0;

	while(i<strlen(text)+1){
		
		j=0;
		while(text[i]!='\0' && text[i]!= ' ' && text[i]!= '.' && text[i]!= ',' && text[i]!= '!' && text[i]!= ';' && text[i]!= '?')
			substring[j++] = text[i++];
		
		
		substring[j] = '\0';
		if(strcmp(substring, "\0") !=0)
			SearchContent(substring, &(*list));
		
		if(text[i] == ' ')
			SearchContent(" ", &(*list));
		i++;
	}
}

void setNo(TpLista *list, TpListHuff **raiz){
	
	
	while(list != NULL){
		if(*raiz == NULL){
			(*raiz) = (TpListHuff*)malloc(sizeof(TpListHuff));
			(*raiz)->no = (Tree*)malloc(sizeof(Tree));
			(*raiz)->no->esq = NULL;
			(*raiz)->no->dir = NULL;
			(*raiz)->prox = NULL; 
			(*raiz)->no->codigo = list->simbolo;
			(*raiz)->no->frequencia = list->frequencia;
		}
		else{
			TpListHuff *aux = *raiz;
			
			while(aux->prox!=NULL)
				aux = aux->prox;
				
			aux->prox = (TpListHuff*)malloc(sizeof(TpListHuff));
			aux->prox->no = (Tree*)malloc(sizeof(Tree));
			aux->prox->no->esq = NULL;
			aux->prox->no->dir = NULL;
			aux->prox->prox = NULL;
			aux->prox->no->codigo = list->simbolo;
			aux->prox->no->frequencia = list->frequencia;
		}
		
		list = list->prox;
	}
}


TpListHuff *CriaNovaLista(int frequencia, Tree *esquerda, Tree *direita){
	
	TpListHuff *lista = (TpListHuff*)malloc(sizeof(TpListHuff));
	
	lista->no = (Tree*)malloc(sizeof(Tree));
	lista->no->frequencia = frequencia;
	lista->no->esq = esquerda;
	lista->no->codigo = -1;
	lista->no->dir = direita;
	lista->prox = NULL;
	
	return lista;
}

void SortTree(TpListHuff **list){
	
	TpListHuff *prox;
	TpListHuff *atual;
	Tree *aux;
	
	atual = *list;
	while(atual!=NULL){
		prox = atual->prox;
		while(prox!=NULL){
			if(atual->no->frequencia > prox->no->frequencia){
				aux = atual->no;
				atual->no = prox->no;
				prox->no = aux;
			}
			prox = prox->prox;
		}
		atual = atual->prox;
	}
}



void Inserir(TpListHuff **list, TpListHuff *aux){
	TpListHuff *pos = *list;
	if(*list == NULL)
		*list = aux;
	else{
		while(pos->prox!=NULL)
			pos = pos->prox;
		pos->prox = aux;
		
	}
	SortTree(&(*list));
}



void criaArvoreHuffman(TpListHuff **list){
	TpListHuff *aux, *excluir;
	int soma =0;
	while((*list)->prox!=NULL){
		soma=0;
		soma = (*list)->no->frequencia+(*list)->prox->no->frequencia;
		aux = CriaNovaLista(soma,(*list)->no,(*list)->prox->no);
		excluir = *list;
		*list=(*list)->prox;
		free(excluir);
		excluir = *list;
		*list=(*list)->prox;
		free(excluir);
		Inserir(&(*list), aux);	
	}	
}


void exibeHuff(Tree *raiz, int n) {
    if(raiz != NULL)    {
        exibeHuff(raiz->dir, n + 1);
        for(int i = 0; i < 5*n; i++)
            printf(" ");
        printf("(%d)\n", raiz->codigo);
        exibeHuff(raiz->esq, n + 1);
    }
}



void SetHuff(char bin[], int codigo, TpLista *list, int i){
	while(list!=NULL && list->simbolo!=codigo)
		list=list->prox;
	
	bin[i] = '\0';
	if(list!=NULL)
		strcpy(list->huff, bin);
}

void SetBin(Tree *raiz, char binary[], int i, TpLista *list)
{
	
	if(!Ehfolha(raiz)){
		binary[i] = '0';
		SetBin(raiz->esq, binary, i+1, list);
		binary[i] = '1';
		SetBin(raiz->dir, binary,i+1, list);
	}
	else{
		SetHuff(binary, raiz->codigo, list, i);	
	}
}


void criarArqBin(TpLista *list){
	
	FILE *ptr = fopen("Huffman.dat", "wb");
	TpHuff huff;
	
	while(list != NULL){
		
		huff.simbolo = list->simbolo;
		strcpy(huff.palavra, list->palavra);
		strcpy(huff.huff,list->huff);
		
		fwrite(&huff, sizeof(TpHuff), 1, ptr);
		list = list -> prox;
	}
	
	fclose(ptr);
}

void SaveSenteceHuff(FILE *ptr, char cod[]) 
{
	union Byte ub;
    int i, k;
    int tam = strlen(cod);
    int resto = tam % 8;

    if(resto != 0)
    {
        for(k = 0; k < 8 - resto; k++)
            cod[tam + k] = '0';
        
        cod[tam + k] = '\0';
    }

    for(i = 0; i<strlen(cod);)
    {
        ub.bi.b7 = cod[i++] - '0';
        ub.bi.b6 = cod[i++] - '0';
        ub.bi.b5 = cod[i++] - '0';
        ub.bi.b4 = cod[i++] - '0';
        ub.bi.b3 = cod[i++] - '0';
        ub.bi.b2 = cod[i++] - '0';
        ub.bi.b1 = cod[i++] - '0';
        ub.bi.b0 = cod[i++] - '0';
        fwrite(&ub.num, sizeof(unsigned char), 1, ptr);
    }
	fclose(ptr);
}


void EncodeSentence(char sentence[]){
	FILE *ptr = fopen("Frase.dat","wb");
	FILE *ptrhuff = fopen("Huffman.dat","rb+");
	int i,j;
	char sentenceCod[500];
	strcpy(sentenceCod,"");
	TpHuff aux;
	i=0;
	char subs[30];
	
	while(i<strlen(sentence)+1){
		j=0;
		while(sentence[i]!=' ' && sentence[i]!='\0' && sentence[i]!='.' && sentence[i]!=',' && sentence[i]!=';' && sentence[i]!=':')
			subs[j++] = sentence[i++];
		subs[j] = '\0';
		
		rewind(ptrhuff);
		fread(&aux,sizeof(TpHuff),1,ptrhuff);
		while(!feof(ptrhuff) && stricmp(aux.palavra,subs)!=0)
			fread(&aux,sizeof(TpHuff),1,ptrhuff);
		
		if(!feof(ptrhuff)){
			strcat(sentenceCod,aux.huff);
			if(sentence[i]==' '){
				rewind(ptrhuff);
				fread(&aux,sizeof(TpHuff),1,ptrhuff);
				while(!feof(ptrhuff) && stricmp(aux.palavra," ")!=0)
					fread(&aux,sizeof(TpHuff),1,ptrhuff);
					
				if(!feof(ptrhuff))
					strcat(sentenceCod,aux.huff);
			}
		}
		i++;

	}
	
	SaveSenteceHuff(ptr,sentenceCod);
	fclose(ptr);
}

void ExibeArq(){
	FILE *ptr = fopen("Frase.dat","rb+");	
	//TpHuff aux;]
	Byte ub;
	fread(&ub.num,sizeof(unsigned char),1,ptr);
	while(!feof(ptr)){
		printf("%d", ub.bi.b7);
		printf("%d", ub.bi.b6);
		printf("%d", ub.bi.b5);
		printf("%d", ub.bi.b4);
		printf("%d", ub.bi.b3);
		printf("%d", ub.bi.b2);
		printf("%d", ub.bi.b1);
		printf("%d", ub.bi.b0);
		fread(&ub.num,sizeof(unsigned char),1,ptr);	
	}
	fclose(ptr);
}

void SetSimbolo(TpLista *list){
	int cont =0;
	while(list!=NULL){
		list->simbolo = cont++;
		list= list->prox;
	}
}




int main(){
	
	TpLista *list= NULL;
	char text[10000];
	strcpy(text,"Na clareira da manha a floresta despertava em silencio A floresta vivia e a floresta respirava e a floresta sussurrava O vento soprava o vento soprava o vento soprava e o vento soprava sem cessar As arvores erguiamse altas as arvores erguiamse fortes as arvores erguiamse altivas as arvores erguiamse altivas A luz rompendo as folhas a luz rompendo as sombras a luz rompendo os galhos a luz rompendo os galhos O caminho se estendia o caminho se estendia o caminho se estendia ao longe No caminho passos ecoavam passos ecoavam passos ecoavam no tapete de folhas Folhas caiam folhas caiam folhas caiam folhas caiam dancando no vento dancando no vento dancando no vento O tronco macico guardava historias o tronco macico guardava segredos o tronco macico guardava segredos antigos O eco retornava o eco retornava o eco retornava ate perderse no silencio O passaro cantava o passaro cantava o passaro cantava sua cancao Seu canto vibrava leve seu canto vibrava suave seu canto vibrava suave e puro No alto o ceu brilhava no alto o ceu brilhava no alto o ceu brilhava azul O ceu abrigava nuvens o ceu abrigava nuvens o ceu abrigava nuvens esparsas As nuvens flutuavam as nuvens flutuavam as nuvens flutuavam as nuvens flutuavam lentamente A agua murmurava a agua murmurava a agua murmurava em pequenas corredeiras O riacho refletia a luz o riacho refletia as folhas o riacho refletia as folhas caidas As pedras submersas as pedras submersas as pedras submersas brilhavam sob a agua O som da agua acalmava o som da agua acalmava o som da agua acalmava o coracao O coracao se acalmava o coracao se acalmava o coracao se acalmava em paz O musgo se estendia o musgo se estendia o musgo se estendia verde O musgo cobria troncos o musgo cobria pedras o musgo cobria raizes As raizes entrelacadas as raizes entrelacadas as raizes entrelacadas formavam redes de vida A vida pulsava a vida pulsava a vida pulsava em cada galho O verde dominava o verde dominava o verde dominava todo o cenario E assim a floresta continuava a floresta continuava a floresta continuava sem parar O vento seguia o vento seguia o vento seguia soprando sem fim O canto seguia o canto seguia o canto seguia ecoando A agua seguia a agua seguia a agua seguia serpenteando A vida seguia a vida seguia a vida seguia se repetindo na floresta Na clareira ao entardecer o crepusculo coloria o ceu o crepusculo coloria as copas o crepusculo coloria o chao O crepusculo chegava o crepusculo chegava o crepusculo chegava devagar O crepusculo acalentava o crepusculo acalentava o crepusculo acalentava a noite que viria A noite chegava a noite chegava a noite chegava calma A noite dormia a noite dormia a noite dormia sobre a floresta E no silencio da noite a floresta respirava a floresta respirava a floresta respirava profunda O eco sumia o eco sumia o eco sumia no escuro O vento diminuia o vento diminuia o vento diminuia ate quase calar A vida pulsava a vida pulsava a vida pulsava sob a lua A lua brilhava a lua brilhava a lua brilhava alta E assim segue o ciclo e assim segue o ciclo e assim segue o ciclo sem fim A floresta repete a floresta repete a floresta repete seus sons O vento repete o vento repete o vento repete seu sopro A agua repete a agua repete a agua repete seu murmurio A vida repete a vida repete a vida repete sua existencia");
	BuildList(&list,text);
	TpListHuff *raiz= NULL;
	SortListDesc(&list);
	
	SetSimbolo(list);

	SortList(&list);
	
	
	setNo(list, &raiz);
	
	
	criaArvoreHuffman(&raiz);
	char bin[50];
	SetBin(raiz->no,bin,0,list);
	Exibe(list);
	criarArqBin(list);
	printf("\n\n");
	exibeHuff(raiz->no, 0);


	EncodeSentence("a floresta vivia em silencio o vento sussurrava a clareira da manha diminuia e sumia submersas em pedras erguiamse raizes verde");
	printf("\n\n");
	getch();
}
