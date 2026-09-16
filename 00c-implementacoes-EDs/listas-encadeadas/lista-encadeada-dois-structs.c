#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
  // Dados do meu nó (node)
  char nome[50];
  int idade;

  // Ponteiro que indica o próximo elemento
  struct node *next;

} node;

typedef struct list {
  struct node *head; // ponteiro que indica o início da lista encadeada
  int tamanho; // número de elementos dentro da lista encadeada

} list;

void inserirFinal(list **lista, char *nomeInserido, int idadeInserida){

  printf("----Inserindo %s no final----\n", nomeInserido);
  printf("\n");

  node* novo = (node *) malloc(sizeof(node));

  strcpy(novo->nome, nomeInserido);
  novo->idade = idadeInserida;
  novo->next = NULL;


  // CASO 1: A lista encadeada está vazia
  if ((*lista)->head == NULL){
    (*lista)->head = novo;

  }
  // CASO 2: A lista encadeada não está vazia
  else {
    node *atual = (*lista)->head;

    while (atual->next != NULL){
      atual = atual->next;
    }

    atual->next = novo;
  }

  (*lista)->tamanho++;
}

void inserirInicio(list **lista, char *nomeInserido, int idadeInserida){

  printf("----Inserindo %s no início----\n", nomeInserido);
  printf("\n");

  node* novo = (node *) malloc(sizeof(node));

  strcpy(novo->nome, nomeInserido);
  novo->idade = idadeInserida;
  
  novo->next = (*lista)->head; // O novo elemento irá apontar para o HEAD (nó que apenas aponta para o primeiro elemento)
  (*lista)->head = novo; // o novo elemento SE TORNA HEAD (primeiro elemento)

  (*lista)->tamanho++;
}

void inserirIndices(list **lista, char *nomeInserido, int idadeInserida, int i){

  printf("----Inserindo %s na posição %d----\n", nomeInserido, i);
  printf("\n");

  node *atual = (*lista)->head;

  node* novo = (node *) malloc(sizeof(node));

  strcpy(novo->nome, nomeInserido);
  novo->idade = idadeInserida;

  int j = 0;
  while (j < i - 1){
    atual = atual->next;

    j++;
  }

  novo->next = atual->next;
  atual->next = novo;

  (*lista)->tamanho++;
}

void limpa(list **lista, char *nomeRemovido){

  printf("----Removendo %s----\n", nomeRemovido);
  printf("\n");

  node *atual = (*lista)->head;
  node *anterior = NULL;

  while (strcmp(atual->nome, nomeRemovido) != 0 && atual != NULL){
    anterior = atual;
    atual = atual->next;
  }
  if (anterior == NULL){
    (*lista)->head = atual-> next;
    free(atual);
  }
  else {
    anterior->next = atual->next;
    free(atual);

  }

  (*lista)->tamanho--;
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

  inserirFinal(&lista, "A", 20);

  imprimir(&lista);

  inserirFinal(&lista, "B", 20);

  imprimir(&lista);

  inserirFinal(&lista, "C", 20);

  imprimir(&lista);

  inserirInicio(&lista, "D", 20);

  imprimir(&lista);

  inserirIndices(&lista, "G", 21, 3);

  imprimir(&lista);

  limpa(&lista, "C");

  imprimir(&lista);

  return 0;
}
