/*
 * Pilha com memoria sequencial (vetor) - Parte 1, executada de novo na
 * mesma maquina da Parte 2 para que os tempos possam ser comparados.
 * Insercao (empilhar) e remocao (desempilhar) acontecem no topo.
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#define ESTRUTURA "pilha_sequencial"
#define tamanho 50001

typedef struct pilha {
	int vetor[tamanho];
	int topo; //posicao livre logo acima do ultimo elemento
} Pilha;

Pilha pi;

void inserir(int p);
int remover();
void imprimir();
int verificarCheia();
int verificarVazia();
void inicializar();

int verificarCheia() {
	if(pi.topo == tamanho)
		return 1;
	else return 0;
}

int verificarVazia() {
	if(pi.topo == 0)
		return 1;
	else return 0;
}

void inicializar() {
	pi.topo = 0;
}

void inserir(int p) {
	//verificar se a pilha nao esta cheia
	if(!verificarCheia()) {
		//grava o elemento no topo e atualiza o topo
		pi.vetor[pi.topo] = p;
		pi.topo++;
	} else {
		printf("Nao eh possivel inserir elemento na pilha pois ela estah cheia");
	}
}

int remover() {
	//verificar se a pilha nao esta vazia
	if(!verificarVazia()) {
		//desce o topo e devolve o elemento que estava nele
		pi.topo--;
		return pi.vetor[pi.topo];
	} else {
		printf("A pilha estah vazia.");
		return 0;
	}
}

void imprimir() {
	int i;
	if(!verificarVazia()) {
		//do topo ate a base
		for(i = pi.topo - 1; i >= 0; i--) {
			printf("%d ", pi.vetor[i]);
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
	return 0;
}
