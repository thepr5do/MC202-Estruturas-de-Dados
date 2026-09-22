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

void push(queue *pilha, int valor){
  node *novo = (node *) malloc(sizeof(node));
  novo->prox = NULL;
  novo->elemento = valor;

  if (pilha->last == NULL && pilha->first == NULL){
    pilha->last = novo;
    pilha->first = novo;
  }
  else {
    pilha->last = novo;
  }
}

int main(){
  queue pilha;
  pilha.last = NULL;
  pilha.first = NULL;

  return 0;
}
