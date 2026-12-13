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
	int fim; //indice do ultimo elemento da lista (-1 quando vazia)
} Lista;

Lista l;

void inserir(int pos, int p);
int remover(int pos);
void imprimir();
int verificarCheia();
int verificarVazia();
void inicializar();

int verificarCheia() {
	if(l.fim == tamanho - 1)
		return 1;
	else return 0;
}

int verificarVazia() {
	if(l.fim == -1)
		return 1;
	else return 0;
}

void inicializar() {
	l.fim = -1;
}

//insere o elemento p na posicao pos
void inserir(int pos, int p) {
	int i;
	//verificar se a lista nao estah cheia
	if(!verificarCheia()) {
		//verifica se a posicao eh maior que o fim
		if(pos > l.fim) {
			//atualiza fim
			l.fim++;
			//guarda elemento na posicao fim
			l.vetor[l.fim] = p;
		} else {
			//deixar a posicao livre transladando os elementos
			for(i = l.fim; i >= pos; i--) {
				l.vetor[i + 1] = l.vetor[i];
			}
			//guarda elemento na posicao desejada
			l.vetor[pos] = p;
			//atualiza fim
			l.fim++;
		}
	} else {
		//se ela estiver cheia, avisar usuario
		printf("Nao eh possivel inserir elemento na lista pois ela estah cheia");
	}
}

//remove e devolve o elemento da posicao pos
int remover(int pos) {
	int i, aux;
	//verifica se a lista nao estah vazia
	if(!verificarVazia()) {
		//verifica se existe elemento valido na posicao desejada
		if(pos >= 0 && pos <= l.fim) {
			//variavel auxiliar guarda o elemento da posicao
			aux = l.vetor[pos];
			//transladar os elementos da posicao + 1 ate fim
			for(i = pos + 1; i <= l.fim; i++) {
				l.vetor[i - 1] = l.vetor[i];
			}
			//atualiza o fim da lista
			l.fim--;
			//retorna o valor removido
			return aux;
		} else {
			//se nao existe elemento na posicao, informa usuario
			printf("Nao existe elemento na posicao %d.", pos);
			return 0;
		}
	} else {
		//se lista vazia, informa o usuario
		printf("A lista estah vazia.");
		return 0;
	}
}

void imprimir() {
	int i;
	//verificar se a lista nao esta vazia
	if(!verificarVazia()) {
		//percorre o vetor do inicio ate o fim
		for(i = 0; i <= l.fim; i++) {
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
					//posicao sorteada entre 0 e fim + 1 (fim + 1 = inserir no final)
					pos = posicaoAleatoria(l.fim + 1);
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
					inserir(l.fim + 1, p);
				}
				start = (double) clock();
				for(i = 0; i < quantidade; i++) {
					//posicao sorteada entre 0 e a ultima posicao ocupada
					pos = posicaoAleatoria(l.fim);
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
					inserir(l.fim + 1, p);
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
