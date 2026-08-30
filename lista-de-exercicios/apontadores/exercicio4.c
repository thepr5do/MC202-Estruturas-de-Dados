#include <stdio.h>

void operacao(int *v, int n, int *min, int *max){
  *max = v[0];
  for (int i = 1; i < n; i++){
    if (v[i] > *max){
      *max = v[i];
    }
  }

  *min = v[0];
  for (int i = 1; i < n; i++){
    if (v[i] < *min){
      *min = v[i];
    }
  }
}

int main(){
  int n = 5;
  int vetor[] = {12, 5, 23, 8, 1};

  int min;
  int max;

  operacao(vetor, n, &min, &max);


  printf("Mínimo: %d\n", min);
  printf("Máximo: %d\n", max);
  
  return 0;
}

