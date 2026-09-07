#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAMANHO_MAXIMO_J 50
#define TAMANHO_MAXIMO_K 100

/*
  [] Fazer função que calcula a desordenação de uma cadeia individual
  [] Printar cada cadeia de acordo com a ordem de desordenação
*/

void imprimeVetor(char *vetor, int tamanho){
  for (int i = 0; i < tamanho; i++){
    printf("%c", vetor[i]);
  }
  printf("\n");
}

int calculaDesordenacao(char *cadeia, int tamanho);

int main(){
  int C; // número de conjuntos de entrada

  scanf(" %d", &C);
  
  int i = 0;
  while (i < C){
    int J; // tamanho da cadeia de caracteres
    int K; // número de cadeias (número de linhas)

    scanf("%d %d", &J, &K);

    char *cadeias[K];
    for (int i = 0; i < K; i++){
      cadeias[i] = malloc(J*sizeof(char));
      scanf(" %[^\n]", cadeias[i]);
    }

    i++;
  }

  return 0;
}

