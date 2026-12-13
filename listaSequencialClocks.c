/*
 * Lista com memoria sequencial (vetor) - versao REFEITA da Parte 1
 *
 * Correcao do feedback: a insercao e a remocao agora acontecem em
 * uma POSICAO ALEATORIA da lista (e nao so no fim/inicio, como numa fila).
 * Para isso:
 *   - inserir(pos, valor) desloca os elementos a partir de pos uma casa
 *     para a direita e grava o valor na posicao aberta;
 *   - remover(pos) retira o elemento de pos e desloca os seguintes uma
 *     casa para a esquerda, fechando o "buraco".
 * A posicao e sorteada pela funcao posicaoAleatoria().
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#define ESTRUTURA "lista_sequencial"
#define tamanho 50001

typedef struct lista {
	int vetor[tamanho];
	int quantidade; //numero de elementos guardados na lista
} Lista;

Lista l;

void inserir(int pos, int p);
int remover(int pos);
void imprimir();
int verificarCheia();
int verificarVazia();
void inicializar();

int verificarCheia() {
	if(l.quantidade == tamanho)
		return 1;
	else return 0;
}

int verificarVazia() {
	if(l.quantidade == 0)
		return 1;
	else return 0;
}

void inicializar() {
	l.quantidade = 0;
}

//insere o valor p na posicao pos (0 <= pos <= quantidade)
void inserir(int pos, int p) {
	int i;
	//verificar se a lista nao esta cheia
	if(verificarCheia()) {
		printf("Nao eh possivel inserir elemento na lista pois ela estah cheia");
		return;
	}
	//verificar se a posicao eh valida
	if(pos < 0 || pos > l.quantidade) {
		printf("Posicao invalida.");
		return;
	}
	//desloca uma casa para a direita os elementos a partir de pos
	for(i = l.quantidade; i > pos; i--) {
		l.vetor[i] = l.vetor[i - 1];
	}
	//grava o novo elemento na posicao aberta
	l.vetor[pos] = p;
	//atualiza a quantidade de elementos
	l.quantidade++;
}

//remove e devolve o elemento da posicao pos (0 <= pos < quantidade)
int remover(int pos) {
	int i, aux;
	//verificar se a lista nao esta vazia
	if(verificarVazia()) {
		printf("A lista estah vazia.");
		return 0;
	}
	//verificar se a posicao eh valida
	if(pos < 0 || pos >= l.quantidade) {
		printf("Posicao invalida.");
		return 0;
	}
	//guarda o valor que sera removido
	aux = l.vetor[pos];
	//desloca uma casa para a esquerda os elementos depois de pos
	for(i = pos; i < l.quantidade - 1; i++) {
		l.vetor[i] = l.vetor[i + 1];
	}
	//atualiza a quantidade de elementos
	l.quantidade--;
	return aux;
}

void imprimir() {
	int i;
	//verificar se a lista nao esta vazia
	if(!verificarVazia()) {
		//percorre o vetor da primeira ate a ultima posicao ocupada
		for(i = 0; i < l.quantidade; i++) {
			printf("%d ", l.vetor[i]);
		}
	}
	else {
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

//sorteia uma posicao entre 0 e maximo (inclusive).
//Usa dois rand() combinados porque em alguns compiladores (ex.: Windows)
//RAND_MAX vale so 32767, menos que as 50.000 posicoes testadas.
int posicaoAleatoria(int maximo) {
	unsigned long long r;
	r = (unsigned long long) rand() * ((unsigned long long) RAND_MAX + 1) + (unsigned long long) rand();
	return (int) (r % (unsigned long long) (maximo + 1));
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
	int opcao, p, i, pos, quantidade;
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
					//posicao sorteada entre 0 e a quantidade atual (inclui o fim)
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
					inserir(l.quantidade, p);
				}
				start = (double) clock();
				for(i = 0; i < quantidade; i++) {
					//posicao sorteada entre 0 e a ultima posicao ocupada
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
					inserir(l.quantidade, p);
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
