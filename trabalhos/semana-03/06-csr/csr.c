#include <stdio.h>
#include <stdlib.h>

/* 
  * TODO:
    [x] Pensar em como armazenar os dados de maneira eficiente
      * usar no MÁXIMO 4 vetores
      * utilizar alocação dinâmica de memória
        * liberar a memória alocada ao terminar o programa
    [] Implementar lógica para acessar um elemento do vetor
*/

typedef struct {
  int i;
  int j;
  int x;
} Elemento;

int recuperaElemento(Elemento *elemento, int tamanhoElementos, int *arrayPonteirosLinha, int tamanhoArrayPonteirosLinha, 
                     int i, int j){

    (void) tamanhoElementos;

    if (i < 0 || i + 1>= tamanhoArrayPonteirosLinha){
      return 0;
    }

    int numeroElementos = arrayPonteirosLinha[i+1] - arrayPonteirosLinha[i];

    if (numeroElementos == 0){
      return 0;
    }

    else {
      for (int x = arrayPonteirosLinha[i]; x < arrayPonteirosLinha[i+1]; x++){
        if (elemento[x].j == j){
          return elemento[x].x;
        }
      }
    }

    return 0;
}

int compararElementos(const void *a, const void *b){
  const Elemento *ea = (const Elemento *) a;
  const Elemento *eb = (const Elemento *) b;
  return ea -> i - eb -> i;
}

void imprimeVetorInteiro(int* vetor, int tamanho){
  for (int i = 0; i < tamanho; i++){
    printf("%d ", vetor[i]);
  }
  printf("\n");
}

void criaArrayPonteiroLinha(int *arrayPonteirosLinha, int tamanhoArrayPonteirosLinha, 
                            Elemento *elemento, int tamanhoElementos){

  for (int x = 0; x < tamanhoElementos; x++){
    int i = elemento[x].i;

    if (i >= 0 && i < tamanhoArrayPonteirosLinha - 1){
      arrayPonteirosLinha[i+1]++;
    }
  }

  for (int x = 1; x < tamanhoArrayPonteirosLinha; x++){
    arrayPonteirosLinha[x] += arrayPonteirosLinha[x - 1];
  }
}

int main(){
  int k;

  scanf("%d", &k);

  Elemento *elemento = (Elemento *) malloc(k*sizeof(Elemento));

  int maxI = -1;

  for (int a = 0; a < k; a++){
    int i, j, x;
    scanf("%d %d %d", &i, &j, &x);

    if (maxI == -1){
      maxI = i;
    }
    else if (i > maxI){
      maxI = i;
    }

    elemento[a].i = i;
    elemento[a].j = j;
    elemento[a].x = x;
  }

  qsort(elemento, k, sizeof(Elemento), compararElementos);

  int m = maxI + 1;

  int *arrayPonteirosLinha;
  arrayPonteirosLinha = (int*) calloc(m + 1, sizeof(int));

  criaArrayPonteiroLinha(arrayPonteirosLinha, m + 1, elemento, k);

  int i, j;
  while (scanf(" %d %d", &i, &j) == 2 && (i != -1 && j != -1)){
    int resultado = recuperaElemento(elemento, k, arrayPonteirosLinha, m + 1, i, j);

    printf("(%d,%d) = %d\n", i, j, resultado);
  }

  free(arrayPonteirosLinha);
  free(elemento);

  return 0;
}
