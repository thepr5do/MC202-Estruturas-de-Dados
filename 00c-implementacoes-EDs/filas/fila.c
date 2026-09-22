#include <stdio.h>
#include <stdlib.h>

typedef struct node {
  int elemento;
  struct node *prox;

} node;

typedef struct stack {
  node *last;

} stack;

void push(stack *pilha, int valor){
  node *novo = (node *) malloc(sizeof(node));
  novo->prox = NULL;
  novo->elemento = valor;

  if (pilha->last == NULL){
    pilha.last = novo;
  }
  else {
    pilha->last->prox = novo;
    pilha->last = novo;
  }
}


int pop(*stack pilha);

int main(){
  stack pilha;
  pilha.last = NULL;

  return 0;
}
