#include <stdio.h>
#include <stdlib.h>

typedef struct node {
  double valor;
  struct node *prox;
} node;

void insereFinal(node **head, double valor){
  node * novo = malloc(sizeof(node));

  novo->valor = valor;
  novo->prox = NULL;

  if (*head == NULL){
    *head = novo;
  }
  else {
    node * p = *head;
    while (p->prox != NULL){
      p = p->prox;
    }
    p->prox = novo;
  }
}

node* copia(node *headCopiado){
  node *headCopia;
  headCopia = NULL;

  node *p = headCopiado;
  while (p != NULL){
    insereFinal(&headCopia, p->valor);
    p = p->prox;
  }

  return headCopia;
}


int main(){
  node *head;
  head = NULL;

  return 0;
}
