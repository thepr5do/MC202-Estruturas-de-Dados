#include <stdio.h>
#include <stdlib.h>

typedef struct node {
  int x;
  struct node * proximo;
} node;

int encontraMinimo(node **head){
  if (head == NULL) return 0;

  node *atual = *head;
  int minimo = atual->x;

  while (atual != NULL){
    if (atual->x < minimo){
      minimo = atual -> x;
    }
    atual = atual->proximo;
  }

  return minimo;

}

void removeMinimo(node **head){
  if (*head == NULL) return;

  int minimo = encontraMinimo(*head);

  node *atual = *head;
  node *anterior = NULL;

  while (atual != NULL){
    if (atual->x == minimo){
      node *remover = atual; // Cria-se uma variável auxiliar para remover

      if (anterior == NULL){ // CASO 1: o elemento encontrado (atual) é o primeiro elemento da lista
        *head = atual-> proximo;
        atual = atual->proximo;
      }
      else { // CASO 2: o elemento encontrado (atual) está no meio ou no fim da lista
        anterior->proximo = atual->proximo;
        atual = atual->proximo;
      }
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
