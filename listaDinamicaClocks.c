/*
 * Lista com memoria dinamica (lista simplesmente encadeada)
 *
 * Mesmo teste da lista sequencial: insercao e remocao em POSICAO
 * ALEATORIA. Na lista encadeada nao ha deslocamento de elementos,
 * mas eh preciso percorrer os nos ate chegar a posicao desejada.
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#define ESTRUTURA "lista_dinamica"
#define tamanho 50001

typedef struct no {
	int num;
	struct no* proximo;
} No;

typedef struct lista {
	No *inicio;
	int quantidade;
} Lista;

Lista l;

void inserir(int pos, int p);
int remover(int pos);
void imprimir();
int verificarVazia();
void inicializar();

int verificarVazia() {
	if(l.inicio == NULL)
		return 1;
	else return 0;
}

void inicializar() {
	No *aux;
	//libera os nos que ainda existirem antes de zerar a lista
	while(l.inicio != NULL) {
		aux = l.inicio;
		l.inicio = l.inicio->proximo;
		free(aux);
	}
	l.inicio = NULL;
	l.quantidade = 0;
}

//insere o valor p na posicao pos (0 <= pos <= quantidade)
void inserir(int pos, int p) {
	int i;
	No *novoNo, *anterior;
	//verificar se a posicao eh valida
	if(pos < 0 || pos > l.quantidade) {
		printf("Posicao invalida.");
		return;
	}
	//alocar espaco para um novo no
	novoNo = (No*) malloc(sizeof(No));
	if(novoNo == NULL) {
		printf("Nao foi possivel alocar memoria.");
		return;
	}
	novoNo->num = p;
	if(pos == 0) {
		//insercao no inicio: o novo no aponta para o antigo primeiro
		novoNo->proximo = l.inicio;
		l.inicio = novoNo;
	} else {
		//percorre a lista ate o no anterior a posicao desejada
		anterior = l.inicio;
		for(i = 0; i < pos - 1; i++) {
			anterior = anterior->proximo;
		}
		//encaixa o novo no entre o anterior e o seguinte
		novoNo->proximo = anterior->proximo;
		anterior->proximo = novoNo;
	}
	l.quantidade++;
}

//remove e devolve o elemento da posicao pos (0 <= pos < quantidade)
int remover(int pos) {
	int i, n;
	No *anterior, *noAtual;
	if(verificarVazia()) {
		printf("A lista estah vazia.");
		return 0;
	}
	if(pos < 0 || pos >= l.quantidade) {
		printf("Posicao invalida.");
		return 0;
	}
	if(pos == 0) {
		//remocao do primeiro no
		noAtual = l.inicio;
		l.inicio = noAtual->proximo;
	} else {
		//percorre a lista ate o no anterior ao que sera removido
		anterior = l.inicio;
		for(i = 0; i < pos - 1; i++) {
			anterior = anterior->proximo;
		}
		noAtual = anterior->proximo;
		//o anterior passa a apontar para o no seguinte ao removido
		anterior->proximo = noAtual->proximo;
	}
	n = noAtual->num;
	//libera a memoria do no removido
	free(noAtual);
	l.quantidade--;
	return n;
}

void imprimir() {
	No *noAtual;
	if(!verificarVazia()) {
		noAtual = l.inicio;
		//percorre do primeiro ao ultimo no
		while(noAtual != NULL) {
			printf("%d ", noAtual->num);
			noAtual = noAtual->proximo;
		}
	} else {
		printf("A lista estah vazia.");
	}
}

int numeroAleatorio(int low, int high) {
    int k;
    double d;
    d = (double) rand () / ((double) tamanho + 1);
    k = d * (high - low + 1);
    return low + k;
}

int obterDado() {
	return numeroAleatorio(0, tamanho);
}

//sorteia uma posicao entre 0 e maximo (inclusive) - mesma funcao da versao sequencial
int posicaoAleatoria(int maximo) {
	unsigned long long r;
	r = (unsigned long long) rand() * ((unsigned long long) RAND_MAX + 1) + (unsigned long long) rand();
	return (int) (r % (unsigned long long) (maximo + 1));
}

void exibirDado(int p) {
	printf("\nElemento: %i", p);
}

//insere no fim sem medir tempo (usado para preparar os testes de remocao e listagem)
void inserirNoFim(int p) {
	static No *ultimo = NULL;
	No *novoNo = (No*) malloc(sizeof(No));
	novoNo->num = p;
	novoNo->proximo = NULL;
	if(l.inicio == NULL) {
		l.inicio = novoNo;
	} else {
		ultimo->proximo = novoNo;
	}
	ultimo = novoNo;
	l.quantidade++;
}

//grava o tempo medido no arquivo resultados.csv (chamada DEPOIS da medicao,
//por isso nao interfere no numero de clocks)
void registrar(const char *operacao, int quantidade, double clocks) {
	FILE *arq = fopen("resultados.csv", "a");
	if(arq != NULL) {
		fprintf(arq, "%s;%s;%d;%.0f\n", ESTRUTURA, operacao, quantidade, clocks);
		fclose(arq);
	}
}

double start, finish, elapsed;

int main(int argc, char *argv[]) {
	int opcao, p, i, pos, quantidade;
	l.inicio = NULL;
	printf("Digite a quantidade de elementos para testar: ");
	scanf("%d", &quantidade);
	inicializar();
	do {
		printf("\n     MENU");
		printf("\n1. Inserir %d elementos em posicoes aleatorias da lista", quantidade);
		printf("\n2. Remover %d elementos de posicoes aleatorias da lista", quantidade);
		printf("\n3. Imprimir a lista");
		printf("\n4. Inicializar lista");
		printf("\n5. Sair");
		printf("\nDigite a opcao: ");
		scanf("%d", &opcao);

		switch(opcao) {
			case 1:
				inicializar();
				start = (double) clock();
				for(i = 0; i < quantidade; i++) {
					p = obterDado();
					pos = posicaoAleatoria(l.quantidade);
					inserir(pos, p);
					exibirDado(p);
				}
				finish = (double) clock();
				elapsed = finish - start;
				printf("\nForam utilizados %.2f clocks", elapsed);
				registrar("insercao", quantidade, elapsed);
				break;
			case 2:
				inicializar();
				for(i = 0; i < quantidade; i++) {
					p = obterDado();
					inserirNoFim(p);
				}
				start = (double) clock();
				for(i = 0; i < quantidade; i++) {
					pos = posicaoAleatoria(l.quantidade - 1);
					p = remover(pos);
					exibirDado(p);
				}
				finish = (double) clock();
				elapsed = finish - start;
				printf("\nForam utilizados %.2f clocks", elapsed);
				registrar("remocao", quantidade, elapsed);
				break;
			case 3:
				inicializar();
				for(i = 0; i < quantidade; i++) {
					p = obterDado();
					inserirNoFim(p);
				}
				start = (double) clock();
				imprimir();
				finish = (double) clock();
				elapsed = finish - start;
				printf("\nForam utilizados %.2f clocks", elapsed);
				registrar("listagem", quantidade, elapsed);
				break;
			case 4:
				inicializar();
				break;
			case 5:
				printf("\nEncerrando o programa...");
				break;
			default:
				printf("\nOpcao invalida. Escolha um numero de 1 a 5.");
		}

	} while(opcao != 5);
	inicializar();
	return 0;
}
