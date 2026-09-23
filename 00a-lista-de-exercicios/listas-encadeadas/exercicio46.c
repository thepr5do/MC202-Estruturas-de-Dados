#include <stdio.h>
#include <stdlib.h>

typedef struct node {
  // Dados do meu nó (node)
  int valor;

  // Ponteiro que indica o próximo elemento
  struct node *next;

} node;


int transformaListaZuada(node *head){
  node atual = head;
  while (atual->prox != NULL){
    atual = atual->next;
  }
}

int main(){
  node *head;
  head = NULL; // A cabeça (HEAD) com nenhum elemento. Assim, a lista encadeada começa como NULL

  return 0;
}
