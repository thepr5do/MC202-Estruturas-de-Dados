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
  struct node *head; // Início da lista

  int tamanho;
} list;

void limpa(list **lista, char *nomeRemovido){

  printf("----Removendo %s----\n", nomeRemovido);
  printf("\n");

  node *atual = (*lista)->head;
  atual->prev = NULL;

  while (strcmp(atual->nome, nomeRemovido) != 0 && atual != NULL){
    atual->prev = atual;
    atual = atual->next;
  }
  if (atual->prev == NULL){
    (*lista)->head = atual-> next;
    free(atual);
  }
  else {
    atual->prev->next = atual->next;
    free(atual);
  }

  (*lista)->tamanho--;
}

void inserirFinal(list **lista, char *nomeInserido, int idadeInserida){

  printf("----Inserindo %s no final----\n", nomeInserido);
  printf("\n");

  node* novo = (node *) malloc(sizeof(node));

  strcpy(novo->nome, nomeInserido);
  novo->idade = idadeInserida;

  novo->next = NULL; // O novo elemento irá apontar para o HEAD (nó que apenas aponta para o primeiro elemento)

  // CASO 1: A lista encadeada está vazia
  if ((*lista)->head == NULL){
    (*lista)->head = novo;
    novo->prev = NULL;

  }
  // CASO 2: A lista encadeada não está vazia
  else {
    node *atual = (*lista)->head;

    while (atual->next != NULL){
      atual = atual->next;
    }

    atual->next = novo;
    novo->prev = atual;
  }

  (*lista)->tamanho++;
}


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

  (*lista)->head = novo;

  (*lista)->tamanho++;
  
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
  lista->tamanho = 0;

  inserirInicio(&lista, "A", 20);

  imprimir(&lista);

  inserirInicio(&lista, "B", 20);

  imprimir(&lista);

  inserirFinal(&lista, "C", 20);

  imprimir(&lista);

  limpa(&lista, "A");

  imprimir(&lista);


  return 0;
}
