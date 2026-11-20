#include <stdio.h>
#include <stdlib.h>

typedef struct node{
  int x;

  struct node *next;
} node;




int main(){
  // N: número de vértices
  // E: número de arestas
  // primeira linha: "N E"

  int N, E;

  double *estado = malloc(N*sizeof(double));

  scanf("%d %d", &N, &E);

  for (int i = 0; i < N, i++){
    int id;
    double s;
    scanf("%d %lf", &id, &s);
  }


  return 0;
}
