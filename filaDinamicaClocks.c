/*
 * Fila com memoria dinamica (lista encadeada)
 * Insercao no fim e remocao no inicio (FIFO).
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#define ESTRUTURA "fila_dinamica"
#define tamanho 50001

typedef struct no {
	int num;
	struct no* proximo;
} No;

typedef struct fila {
	No *inicio;
	No *fim;
} Fila;

Fila f;

void inserir(int p);
int remover();
void imprimir();
int verificarVazia();
void inicializar();

int verificarVazia() {
	if(f.inicio == NULL)
		return 1;
	else return 0;
}

void inicializar() {
	No *aux;
	//libera os nos que ainda existirem antes de zerar a fila
	while(f.inicio != NULL) {
		aux = f.inicio;
		f.inicio = f.inicio->proximo;
		free(aux);
	}
	f.inicio = NULL;
	f.fim = NULL;
}

void inserir(int p) {
	//alocar espaco para um novo no
	No *novoNo;
	novoNo = (No*) malloc(sizeof(No));
	if(novoNo == NULL) {
		printf("Nao foi possivel alocar memoria.");
		return;
	}
	//guardar o valor passado por parametro
	novoNo->num = p;
	novoNo->proximo = NULL;
	if(verificarVazia()) {
		//fila vazia: o novo no eh o inicio e o fim
		f.inicio = novoNo;
	} else {
		//o ultimo no passa a apontar para o novo no
		f.fim->proximo = novoNo;
	}
	//atualizar o fim da fila
	f.fim = novoNo;
}

int remover() {
	if(!verificarVazia()) {
		int n;
		No *noAtual;
		noAtual = f.inicio;
		//guarda o numero do primeiro no
		n = noAtual->num;
		//o inicio passa a ser o segundo no
		f.inicio = noAtual->proximo;
		//se a fila ficou vazia, o fim tambem deve ser NULL
		if(f.inicio == NULL) {
			f.fim = NULL;
		}
		//libera a memoria do no removido
		free(noAtual);
		return n;
	} else {
		printf("A fila estah vazia.");
		return 0;
	}
}

void imprimir() {
	No *noAtual;
	if(!verificarVazia()) {
		//a partir do inicio ate o fim da fila
		noAtual = f.inicio;
		while(noAtual != NULL) {
			printf("%d ", noAtual->num);
			noAtual = noAtual->proximo;
		}
	} else {
		printf("A fila estah vazia.");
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

void exibirDado(int p) {
	printf("\nElemento: %i", p);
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
	int opcao, p, i, quantidade;
	f.inicio = NULL;
	f.fim = NULL;
	printf("Digite a quantidade de elementos para testar: ");
	scanf("%d", &quantidade);
	inicializar();
	do {
		printf("\n     MENU");
		printf("\n1. Inserir %d elementos na fila", quantidade);
		printf("\n2. Remover %d elementos da fila", quantidade);
		printf("\n3. Imprimir a fila");
		printf("\n4. Inicializar fila");
		printf("\n5. Sair");
		printf("\nDigite a opcao: ");
		scanf("%d", &opcao);

		switch(opcao) {
			case 1:
				inicializar();
				start = (double) clock();
				for(i = 0; i < quantidade; i++) {
					p = obterDado();
					inserir(p);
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
					inserir(p);
				}
				start = (double) clock();
				for(i = 0; i < quantidade; i++) {
					p = remover();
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
					inserir(p);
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
