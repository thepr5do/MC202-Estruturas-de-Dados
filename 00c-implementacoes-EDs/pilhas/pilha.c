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
  novo->prox = pilha->last;
  novo->elemento = valor;

  pilha->last = novo;
}

int pop(stack *pilha){ 
  // Retorna 0 caso a pilha esteja vazia. 
  // Caso contrário, retorna o valor do último elemento da pilha

  if (pilha->last == NULL){
    return 0;
  }
  else {
    int valorRetornado = pilha->last->elemento;
    node *aux = pilha->last;

    pilha->last = pilha->last->prox;
    free(aux);

    return valorRetornado;
  }
}

int estaVazia(stack *pilha){
  // Retorna 1 caso a pilha esteja vazia
  // Retorna 0 caso a pilha não esteja vazia
  if (pilha->last == NULL){
    return 1;  
  }
  return 0;
}

int peek(stack *pilha){
  if (!estaVazia(pilha)){
    int valor = pilha->last->elemento;
    return valor;
  }
  return 0;
}


int main(){
  stack pilha;
  pilha.last = NULL;

  return 0;
}
