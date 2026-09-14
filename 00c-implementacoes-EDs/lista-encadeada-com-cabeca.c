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

void inserirFinal(node **head, char *nomeInserido, int idadeInserida){

  printf("----Inserindo %s no final----\n", nomeInserido);
  printf("\n");

  node* novo = (node *) malloc(sizeof(node));

  strcpy(novo->nome, nomeInserido);
  novo->idade = idadeInserida;
  novo->next = NULL;


  // CASO 1: A lista encadeada está vazia
  if (*head == NULL){
    *head = novo;

  }
  // CASO 2: A lista encadeada não está vazia
  else {
    node *atual = *head;

    while (atual->next != NULL){
      atual = atual->next;
    }

    atual->next = novo;
  }
}

void inserirInicio(node **head, char *nomeInserido, int idadeInserida){

  printf("----Inserindo %s no início----\n", nomeInserido);
  printf("\n");

  node* novo = (node *) malloc(sizeof(node));

  strcpy(novo->nome, nomeInserido);
  novo->idade = idadeInserida;
  
  novo->next = *head; // O novo elemento irá apontar para o HEAD (nó que apenas aponta para o primeiro elemento)
  *head = novo; // o novo elemento SE TORNA HEAD (primeiro elemento)
}

void inserirIndices(node **head, char *nomeInserido, int idadeInserida, int i){

  printf("----Inserindo %s na posição %d----\n", nomeInserido, i);
  printf("\n");

  node *atual = *head;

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
}

void limpa(node **head, char *nomeRemovido){

  printf("----Removendo %s----\n", nomeRemovido);
  printf("\n");

  node *atual = *head;
  node *anterior = NULL;

  while (strcmp(atual->nome, nomeRemovido) != 0 && atual != NULL){
    anterior = atual;
    atual = atual->next;
  }
  if (anterior == NULL){
    *head = atual-> next;
    free(atual);
  }
  else {
    anterior->next = atual->next;
    free(atual);

  }
}

void imprimir(node **head){
  if (*head == NULL){
    printf("Não há nós dentro da lista encadeada!\n");
  }
  else {
    node *atual = *head;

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
  
  node *head;
  head = NULL; // A cabeça (HEAD) com nenhum elemento. Assim, a lista encadeada começa como NULL

  imprimir(&head);

  inserirFinal(&head, "Gustavo Prado", 20);

  imprimir(&head);

  inserirFinal(&head, "Raul Falcão", 20);

  imprimir(&head);

  inserirInicio(&head, "Analice Prado", 43);

  imprimir(&head);

  inserirInicio(&head, "Raimundo Nonato", 20);

  imprimir(&head);

  inserirInicio(&head, "Cafeeeeeee", 23);

  imprimir(&head);

  inserirFinal(&head, "Tabacudoooooo", 17);

  imprimir(&head);

  char *nomeRemovido = "Gustavo Prado";
  limpa(&head, nomeRemovido);

  imprimir(&head);

  nomeRemovido = "Raimundo Nonato";
  limpa(&head, nomeRemovido);

  imprimir(&head);
  
  return 0;
}
