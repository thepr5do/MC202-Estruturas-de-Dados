#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
  [] Fazer função que calcula a desordenação de uma cadeia individual
  [] Printar cada cadeia de acordo com a ordem de desordenação
    * Imprimir as cadeias de acordo com o menor número de inversões para o maior número de inversões
*/

int *valoresCriterio;

typedef struct  {
  int A;
  int C;
  int G;
  int T;

} DNA;

void imprimeVetor(char *vetor, int tamanho){
  for (int i = 0; i < tamanho; i++){
    printf("%c", vetor[i]);
  }
  printf("\n");
}

int comparar(const void *a, const void *b){
  int indiceA = *(const int *) a;
  int indiceB = *(const int *) b;

  return (valoresCriterio[indiceA] - valoresCriterio[indiceB]);
}

int calculaInversoes(char *cadeia, int tamanho){
  DNA dnaCadeia = {0};
  int inversoes = 0;
  for (int i = tamanho - 1; i >= 0; i--){
    if (cadeia[i] == 'C'){
      inversoes += dnaCadeia.A;
      dnaCadeia.C += 1;
    }
    else if (cadeia[i] == 'G'){
      inversoes += dnaCadeia.A + dnaCadeia.C;
      dnaCadeia.G += 1;
    }
    else if (cadeia[i] == 'T'){
      inversoes += dnaCadeia.A + dnaCadeia.C + dnaCadeia.G;
      dnaCadeia.T += 1;
    }
    else {
      dnaCadeia.A += 1;
    }
  }
  
  return inversoes;
}

int main(){
  int C; // número de conjuntos de entrada

  scanf(" %d", &C);

  int i = 0;
  while (i < C){
    int J; // tamanho da cadeia de caracteres
    int K; // número de cadeias (número de linhas)

    scanf("%d %d", &J, &K);

    char *cadeias[K];
    int numeroInversoesCadeias[K];
    int vetorIndices[K];

    for (int i = 0; i < K; i++){
      vetorIndices[i] = i;

      cadeias[i] = malloc((J+1)*sizeof(char));

      scanf(" %[^\n]", cadeias[i]);

      numeroInversoesCadeias[i] = calculaInversoes(cadeias[i], J);
    }

    valoresCriterio = numeroInversoesCadeias;

    qsort(vetorIndices, K, sizeof(int), comparar);
      
    char *cadeiasOrdenadas[K];

    for (int i = 0; i < K; i++){
      cadeiasOrdenadas[i] = cadeias[vetorIndices[i]];
    }

    for (int i = 0; i < K; i++){
      printf("%s\n", cadeiasOrdenadas[i]);
    }
    printf("\n");


    for (int i = 0; i < K; i++){
      free(cadeias[i]);
    }

    i++;
  }

  return 0;
}

