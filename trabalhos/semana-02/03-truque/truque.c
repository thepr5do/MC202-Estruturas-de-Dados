#include <math.h>
#include <stdio.h>

int somar(int vetorV[], int tamanhoN, int vetorR[], int tamanhoR, int i, int j){
  (void) tamanhoN;
  int soma = 0;

  while (i <= j){
    if (i % tamanhoR == 0 && i + tamanhoR - 1 <= j){
      int indiceR = i / tamanhoR;
      soma += vetorR[indiceR];

      i += tamanhoR;
    }
    else {
      soma += vetorV[i];
      i++;
    }
  }

  return soma;

}

void atualizar(int vetorV[], int tamanhoN, int vetorR[], int tamanhoR, int i, int x){
  (void) tamanhoN;

  int indiceR = i / tamanhoR;

  int atualizacao = x - vetorV[i];

  vetorR[indiceR] += atualizacao;

  vetorV[i] = x;

}

void calculaVetorR(int vetorR[], int tamanhoR, int vetorV[], int tamanhoN){
  int indiceResultado = 0;

  for (int i = 0; i < tamanhoN; i += tamanhoR){
    int soma = 0;

    for (int j = i; j < i + tamanhoR && j < tamanhoN; j++){
      soma += vetorV[j];
    }

    vetorR[indiceResultado] = soma;
    indiceResultado++;

  }

}


int main(){
  int n;

  scanf("%d", &n);

  int vetor[n];

  for (int i = 0; i < n; i++){
    scanf("%d", &vetor[i]);
  }

  int r = ceil(sqrt(n));
  int vetorR[r];
  calculaVetorR(vetorR, r, vetor, n);

  char estado;
  int inteiro1, inteiro2;

  while (scanf(" %c %d %d", &estado, &inteiro1, &inteiro2) == 3){

    if (estado == 's'){
      int i;
      int j;
      int soma;

      i = inteiro1;
      j = inteiro2;

      soma = somar(vetor, n, vetorR, r, i, j);
      printf("%d\n", soma);

    }

    else if (estado == 'a'){
      int i;
      int x;

      i = inteiro1;
      x = inteiro2;

      atualizar(vetor, n, vetorR, r, i, x);
    }

  }

  return 0;
}
