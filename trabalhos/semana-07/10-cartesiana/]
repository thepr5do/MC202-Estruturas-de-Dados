#include <stdio.h>
#include <stdlib.h>

typedef struct node {
  int indice;
  struct node *left;
  struct node *right;
} node;

node* createNode(int data){
  node* newNode = (node *) malloc(sizeof(node));
  newNode->indice = data;
  newNode->left = NULL;
  newNode->right = NULL;

  return newNode;
}

void freeTree(node * node){
  if(node == NULL) return;
  freeTree(node->left);
  freeTree(node->right);
  free(node);
}

int lowestValue(int array[], int n, int inicio, int fim){
  int lowestValue = array[inicio];
  int iLowestValue = inicio;
  for (int i = inicio+1; i <= fim; i++){
    if (array[i] < lowestValue){
      lowestValue = array[i];
      iLowestValue = i;
    }
  }

  return iLowestValue;
}

node* createCartesianTree(int array[], int n, int inicio, int fim){
  if (inicio > fim) return NULL;

  int m = lowestValue(array, n, inicio, fim);

  node * nodeM = createNode(m);

  nodeM->left = createCartesianTree(array, n, inicio, m-1);
  nodeM->right = createCartesianTree(array, n, m+1, fim);

  return nodeM;

}

void printInLevels(node * raiz, int n){
  node ** fila = (node **) malloc(n*sizeof(node*));
  int inicio = 0;
  int fim = 0;

  fila[fim] = raiz;
  fim++;
  while (inicio < fim){
    int quantidade = fim - inicio;
    for (int i = 0; i < quantidade; i++){
      node * atual = fila[inicio];
      inicio++;
      printf("%d ", atual->indice);

      if (atual->left != NULL){
        fila[fim] = atual->left;
        fim++;
      }
      if (atual->right != NULL){
        fila[fim] = atual->right;
        fim++;
      }

    }
    printf("\n");

  }

  free(fila);

}

int main(){
  int n;

  while (scanf("%d", &n) == 1 && n != 0){
    int vetorA[n];

    for (int i = 0; i < n; i++){
      int elemento;
      scanf("%d", &elemento);
      vetorA[i] = elemento;
    }

    node * raiz = createCartesianTree(vetorA, n, 0, n-1);

    printInLevels(raiz, n);
    printf("\n");
    freeTree(raiz);
  }
  
  return 0;
}
