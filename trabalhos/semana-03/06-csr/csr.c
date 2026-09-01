#include <stdio.h>
#include <stdlib.h>

/* 
  * TODO:
    []  Pensar em como armazenar os dados de maneira eficiente
      * usar no MÁXIMO 4 vetores
      * utilizar alocação dinâmica de memória
*/

int main(){
  int k;

  scanf("%d", &k);

  int *arrayValores;
  arrayValores = (int *) malloc(k*sizeof(int));
  
  int *arrayIndices;
  arrayIndices = (int *) malloc(k*sizeof(int));

  for (int a = 0; a < k; a++){
    int i, j, x;
    scanf("%d %d %d", &i, &j, &x);
    arrayValores[a] = x;
    arrayIndices[a] = j;
  }

  int i, j;
  while (scanf(" %d %d", &i, &j) == 2 && (i != -1 && j != -1)){

  }


  return 0;
}
