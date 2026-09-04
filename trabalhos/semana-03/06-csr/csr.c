#include <stdio.h>
#include <stdlib.h>

/* 
  * TODO:
    [x] Pensar em como armazenar os dados de maneira eficiente
      * usar no MÁXIMO 4 vetores
      * utilizar alocação dinâmica de memória
        * liberar a memória alocada ao terminar o programa
    [] Revisar lógica da função criaArrayPonteiroLinha
    [] Implementar lógica para acessar um elemento do vetor
*/

int recuperaElemento(int *arrayValores, int tamanhoArrayValores, int *arrayIndices, int tamanhoArrayIndices, 
                     int *arrayPonteirosLinha, int tamanhoIndicePonteirosLinha, int i, int j){
    int resultado = -1;
    int colunaProcurada = -1;
    
    int numeroElementos = arrayPonteirosLinha[i+1] - arrayPonteirosLinha[i];

    if (numeroElementos == 0){
      resultado = 0;
    }
    else {
      for (int x = arrayPonteirosLinha[i]; x < arrayPonteirosLinha[i+1]; x++){
        if (arrayIndices[x] == j){
          colunaProcurada = x;
          break;
        }
      }
      resultado = arrayValores[colunaProcurada];
    }

    return resultado;
}

void imprimeVetorInteiro(int* vetor, int tamanho){
  for (int i = 0; i < tamanho; i++){
    printf("%d ", vetor[i]);
  }
  printf("\n");
}

void criaArrayPonteiroLinha(int *arrayPonteirosLinha, int tamanhoArrayPonteirosLinha, int *arrayIndices, int tamanhoArrayIndices){
  for (int x = 0; x < tamanhoArrayIndices; x++){
    int i = arrayIndices[x];

    if (i >= 0 && i < tamanhoArrayIndices){
      arrayPonteirosLinha[i+1]++;
    }
  }

  for (int x = 1; x <= tamanhoArrayPonteirosLinha; x++){
    arrayPonteirosLinha[x] += arrayPonteirosLinha[x - 1];
  }
}

int main(){
  int k;

  scanf("%d", &k);

  int *arrayValores;
  arrayValores = (int *) malloc(k*sizeof(int));
  
  int *arrayIndicesJ;
  arrayIndicesJ = (int *) malloc(k*sizeof(int));

  int *arrayIndicesI;
  arrayIndicesI = (int*) malloc(k*sizeof(int)); 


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

    arrayValores[a] = x;
    arrayIndicesJ[a] = j;
    arrayIndicesI[a] = i;
  }

  int m = maxI + 1;

  int *arrayPonteirosLinha;
  arrayPonteirosLinha = (int*) calloc(m + 1, sizeof(int));

  criaArrayPonteiroLinha(arrayPonteirosLinha, m + 1, arrayIndicesI, k);

  free(arrayIndicesI);

  int i, j;
  while (scanf(" %d %d", &i, &j) == 2 && (i != -1 && j != -1)){
    int resultado = recuperaElemento(arrayValores, k, arrayIndicesJ, k, arrayPonteirosLinha, m + 1, i, j);

    printf("(%d,%d) = %d\n", i, j, resultado);
  }

  free(arrayPonteirosLinha);
  free(arrayIndicesJ);
  free(arrayValores);

  return 0;
}
