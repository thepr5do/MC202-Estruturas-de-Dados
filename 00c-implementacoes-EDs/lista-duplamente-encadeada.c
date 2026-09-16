#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
  char nome[50];
  int idade;

  struct node *next; // Aponta para o PRÓXIMO
  struct node *prev; // Aponta para o ANTERIOR
} node;

typedef struct list {
  struct node * head; // Início da lista
  struct node * tail; // Final da lista

  int tamanho;
} list;

void inserirInicio(list **lista, char *nomeInserido, int idadeInserida){
  printf("----Inserindo %s no início----\n", nomeInserido);
  printf("\n");

  node *novo = (node *) malloc(sizeof(node));

  strcpy(novo->nome, nomeInserido);
  novo->idade = idadeInserida;

  novo->next = (*lista)->head; // O novo elemento irá apontar para o HEAD (nó que apenas aponta para o primeiro elemento)
  novo->prev = NULL;

  if ((*lista)->head != NULL){
    (*lista)->head->prev = novo;
  }
  else { 
    (*lista)->tail = novo;
  }


  (*lista)->head = novo;

  ((*lista)->tamanho)++;
  
}

void imprimir(list **lista){
  if ((*lista)->head == NULL){
    printf("Não há nós dentro da lista encadeada!\n");
  }
  else {
    node *atual = (*lista)->head;

    int i = 0;
    while (atual != NULL){
      printf("%d\tNome: %s\tIdade: %d\n", i ,atual->nome, atual->idade);

      atual = atual->next;
      i++;
    }
  }

  printf("\n");
}

int main(){
  list *lista = malloc(sizeof(list));
  lista->head = NULL;

  inserirInicio(&lista, "Gustavo Prado", 20);

  imprimir(&lista);

  return 0;
}
