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

void enqueue(queue *fila, int valor){
  node *novo = (node *) malloc(sizeof(node));
  novo->prox = NULL;
  novo->elemento = valor;

  if (fila->last == NULL && fila->first == NULL){
    fila->last = novo;
    fila->first = novo;
  }
  else {
    fila->last->prox = novo;
    fila->last = novo;
  }
}

int dequeue(queue *fila){
  // Retorna 0 caso fila->last e fila->first forem iguais NULL
  // Caso contrário, retorna o elemento mais antigo da fila

  if(fila->last == fila->first){
    if (fila->last == NULL){
      return 0;
    }

    int valorRetornado = fila->first->elemento;
    node *aux = fila->first;

    fila->last = NULL;
    fila->first = NULL;
    free(aux);

    return valorRetornado;
  }
  else {
    int valorRetornado = fila->first->elemento;
    node *aux = fila->first;

    fila->first = fila->first->prox;
    free(aux);

    return valorRetornado;
  }

}

int main(){
  queue fila;
  fila.last = NULL;
  fila.first = NULL;

  return 0;
}
