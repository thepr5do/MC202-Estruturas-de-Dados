#include <stdio.h>
#include <stdlib.h>

typedef struct node {
  int x;
  struct node * proximo;
} node;

void removeX(node **head, int x){
  node *atual = *head;
  node *anterior = NULL;

  while (atual != NULL){
    if (atual->x == x){
      node *remover = atual; // Cria-se uma variável auxiliar para remover

      if (anterior == NULL){ // CASO 1: o elemento encontrado (atual) é o primeiro elemento da lista
        *head = atual-> proximo;
      }
      else { // CASO 2: o elemento encontrado (atual) está no meio ou no fim da lista
        anterior->proximo = atual->proximo;
      }
      atual = atual->proximo;
      free(remover);
    }
    else {
      anterior = atual;
      atual = atual->proximo;
    }
  }

int main(){

  return 0;
}
