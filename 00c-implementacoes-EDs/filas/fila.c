#include <stdio.h>
#include <stdlib.h>

typedef struct node {
  int elemento;
  struct node * prox;
} node;

typedef struct queue {
  node *first; // Nó mais antigo
  node *last; // Nó mais novo

} queue;

void push(queue *fila, int valor){
  node *novo = (node *) malloc(sizeof(node));
  novo->prox = NULL;
  novo->elemento = valor;

  if (fila->last == NULL && fila->first == NULL){
    fila->last = novo;
    fila->first = novo;
  }
  else {
    fila->last = novo;
  }
}

int main(){
  queue fila;
  fila.last = NULL;
  fila.first = NULL;

  return 0;
}
