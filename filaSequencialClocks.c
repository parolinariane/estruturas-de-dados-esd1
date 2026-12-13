/*
 * Fila com memoria sequencial (vetor) - Parte 1, executada de novo na
 * mesma maquina da Parte 2 para que os tempos possam ser comparados.
 * Insercao no fim; remocao no inicio (posicao 0), deslocando os demais
 * elementos uma posicao para a esquerda.
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#define ESTRUTURA "fila_sequencial"
#define tamanho 50001

typedef struct fila {
	int vetor[tamanho];
	int fim; //quantidade de elementos / proxima posicao livre
} Fila;

Fila f;

void inserir(int p);
int remover();
void imprimir();
int verificarCheia();
int verificarVazia();
void inicializar();

int verificarCheia() {
	if(f.fim == tamanho)
		return 1;
	else return 0;
}

int verificarVazia() {
	if(f.fim == 0)
		return 1;
	else return 0;
}

void inicializar() {
	f.fim = 0;
}

void inserir(int p) {
	//verificar se a fila nao esta cheia
	if(!verificarCheia()) {
		//insere no final da fila
		f.vetor[f.fim] = p;
		f.fim++;
	} else {
		printf("Nao eh possivel inserir elemento na fila pois ela estah cheia");
	}
}

int remover() {
	int i, aux;
	//verificar se a fila nao esta vazia
	if(!verificarVazia()) {
		//o primeiro elemento esta sempre na posicao 0
		aux = f.vetor[0];
		//desloca os demais elementos uma posicao para a esquerda
		for(i = 0; i < f.fim - 1; i++) {
			f.vetor[i] = f.vetor[i + 1];
		}
		f.fim--;
		return aux;
	} else {
		printf("A fila estah vazia.");
		return 0;
	}
}

void imprimir() {
	int i;
	if(!verificarVazia()) {
		//do inicio ao fim da fila
		for(i = 0; i < f.fim; i++) {
			printf("%d ", f.vetor[i]);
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
	return 0;
}
