#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct treeNode {
  int dado;

  struct treeNode *left;
  struct treeNode *right;

  int nodeHeight;
}treeNode;

void freeTree(treeNode * node){
  if (node != NULL){
    freeTree(node->left);
    freeTree(node->right);
    free(node);
  }
}

void printInOrder(treeNode *x){
  if (x != NULL){
    printInOrder(x->left);
    printf("%d ", x->dado);
    printInOrder(x->right);
  }
}

void printInLevels(node * raiz, int n);



int main(){
  char comando;
  treeNode * raiz;
  raiz = NULL;

  while (scanf(" %c", &comando) == 1){
    if (comando == 'c'){ 
      // cria uma árvore B com grau t vazia
      int t;
      scanf("%d", &t);
    }
    
    else if (comando == 'i'){ 
      // adiciona uma entrada ao índice, com código x (long), inicio ini (long) e fim fim (long)
      long x;
      long ini;
      long fim;

      scanf("%ld %ld %ld", &x, &ini, &fim);
    }
    
    else if (comando == 'b'){ 
      // recupera as posições de início e fim para o código x  
      long x;
      scanf("%ld", &x);
    }
    else if (comando == 'l'){ 
      // imprime os códigos na árvore em ordem em uma única linha, separados por espaços
      printInOrder(raiz);
      printf("\n");

    }
    else if (comando == 'p'){
      // imprime a árvore por níveis
      printInLevels(raiz);
      printf("\n");
    }
    else if (comando == 'f'){ // finaliza programa
      freeTree(raiz);
      return 0;
    }
  }
}
