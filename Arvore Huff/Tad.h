// nao gravar no arquivo antes de construir a arvore,
struct Arvore{
	struct Arvore *esq, *dir;
	int frequencia;
	int codigo;
};typedef struct Arvore Tree;


struct TpListHuff{
	struct TpListHuff *prox;
	Tree *no;
};

struct TpLista{
	char palavra[30];
	int frequencia;
	int simbolo;
	char huff[30];
	struct TpLista *prox;
		
};typedef struct TpLista Lista;

struct TpHuff{ // essa estrutura eu vou usar para buscar no arquivo binario
	char palavra[30];
	int simbolo;
	char huff[30];
};


struct Bits{	
	unsigned char b7:1;
	unsigned char b6:1;
	unsigned char b5:1;
	unsigned char b4:1;
	unsigned char b3:1;
	unsigned char b2:1;
	unsigned char b1:1;
	unsigned char b0:1;
};

union Byte{
	Bits bi;
	unsigned char num;
};

char Ehfolha(Tree *f){
	if(f->esq == NULL && f->dir== NULL)
		return 1;
	return 0;
}

