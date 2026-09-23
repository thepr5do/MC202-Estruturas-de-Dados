#include <stdio.h>
#include <stdlib.h>

typedef struct node {
  // Dados do meu nó (node)
  int valor;

  // Ponteiro que indica o próximo elemento
  struct node *next;

} node;


int transformaListaZuada(node *head){
  node ponteiroLento = head;
  node ponteiroRapido = head;
  while(ponteiroLento != NULL){

    ponteiroLento = ponteiroLento->next;
    ponteiroRapido = ponteiroRapido->next;
    ponteiroRapido = ponteiroRapido->next;
  }
}

int main(){
  node *head;
  head = NULL; // A cabeça (HEAD) com nenhum elemento. Assim, a lista encadeada começa como NULL

  return 0;
}
