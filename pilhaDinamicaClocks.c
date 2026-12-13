/*
 * Pilha com memoria dinamica (lista encadeada)
 * Insercao (empilhar) e remocao (desempilhar) acontecem no topo.
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#define ESTRUTURA "pilha_dinamica"
#define tamanho 50001

typedef struct no {
	int num;
	struct no* proximo;
} No;

typedef struct pilha {
	No *topo;
} Pilha;

Pilha pi;

void inserir(int p);
int remover();
void imprimir();
int verificarVazia();
void inicializar();

int verificarVazia() {
	if(pi.topo == NULL)
		return 1;
	else return 0;
}

void inicializar() {
	No *aux;
	//libera os nos que ainda existirem antes de zerar a pilha
	while(pi.topo != NULL) {
		aux = pi.topo;
		pi.topo = pi.topo->proximo;
		free(aux);
	}
	pi.topo = NULL;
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
	//o novo no aponta para o antigo topo
	novoNo->proximo = pi.topo;
	//o novo no passa a ser o topo
	pi.topo = novoNo;
}

int remover() {
	if(!verificarVazia()) {
		int n;
		No *noAtual;
		noAtual = pi.topo;
		//guarda o numero do topo
		n = noAtual->num;
		//o topo passa a ser o no de baixo
		pi.topo = noAtual->proximo;
		//libera a memoria do antigo topo
		free(noAtual);
		return n;
	} else {
		printf("A pilha estah vazia.");
		return 0;
	}
}

void imprimir() {
	No *noAtual;
	if(!verificarVazia()) {
		//a partir do topo ate a base
		noAtual = pi.topo;
		while(noAtual != NULL) {
			printf("%d ", noAtual->num);
			noAtual = noAtual->proximo;
		}
	} else {
		printf("A pilha estah vazia.");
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
	pi.topo = NULL;
	printf("Digite a quantidade de elementos para testar: ");
	scanf("%d", &quantidade);
	inicializar();
	do {
		printf("\n     MENU");
		printf("\n1. Inserir %d elementos na pilha", quantidade);
		printf("\n2. Remover %d elementos da pilha", quantidade);
		printf("\n3. Imprimir a pilha");
		printf("\n4. Inicializar pilha");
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
