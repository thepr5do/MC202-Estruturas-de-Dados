#include <stdio.h>
#include <stdlib.h>

typedef struct treeNode {
  int dado;
  struct treeNode *left;
  struct treeNode *right;
}treeNode;

static int _max(int a, int b){
  return (a > b) ? a : b;
}

treeNode* createTreeNode(int x){
  treeNode* Node = (treeNode*) malloc(sizeof(treeNode));
  if (Node == NULL){
    printf("Falha na alocação de memória!\n");
    return NULL;
  }

  Node->left = NULL;
  Node->right = NULL;
  Node->dado = x;

  return Node;
}

treeNode* insert(treeNode *node, int x){
  if (node == NULL){
    treeNode * newNode = createTreeNode(x);
    return newNode;
  }
  if (x < node->dado){
    node->left = insert(node->left, x);
  }
  else if (x > node->dado) {
    node->right = insert(node->right, x);
  }

  return node;
}

treeNode* removeNode(treeNode *node, char * palavra){
  if (node == NULL) return NULL;

  int c = strcmp(palavra, node->palavra);

  if (c < 0){
    node->left = removeNode(node->left, palavra);
  }
  else if (c > 0) {
    node->right = removeNode(node->right, palavra);
  }
  else { 
    if (node->left == NULL){
      treeNode *temp = node->right;
      free(node);
      return temp;
    }
    else if (node->right == NULL){
      treeNode *temp = node->left;
      free(node);
      return temp;
    }

    treeNode *temp = _maiorEsquerda(&(node->left));

    node->frequencia = temp->frequencia;
    strcpy(node->palavra, temp->palavra);
    node->left = removeNode(node->left, temp->palavra);
  }

  return node;
}

treeNode * min(treeNode * node){
  if (node == NULL) return NULL;

  while (node->left != NULL) node = node->left;

  return node;
}

treeNode * max(treeNode *node){
  if (node == NULL) return NULL;

  while (node->right != NULL) node = node->right;

  return node;
}

void printPreOrder(treeNode *x){
  if (x != NULL){
    printf("%d ", x->dado);
    printPreOrder(x->left);
    printPreOrder(x->right);
  }
}

void printInOrder(treeNode *x){
  if (x != NULL){
    printInOrder(x->left);
    printf("%d ", x->dado);
    printInOrder(x->right);
  }
}

void printPostOrder(treeNode *x){
  if (x != NULL){
    printPostOrder(x->left);
    printPostOrder(x->right);
    printf("%d ", x->dado);
  }
}

void freeTree(treeNode * node){
  if (node != NULL){
    freeTree(node->left);
    freeTree(node->right);
    free(node);
  }
}

int countTree(treeNode * node){
  if (node == NULL) return 0;

  int contagemEsquerda = countTree(node->left);
  int contagemDireita = countTree(node->right);

  return contagemEsquerda + contagemDireita + 1;
}

int treeHeight(treeNode * node){
  // Retorna-se 0 caso a árvore seja vazia
  // Caso contrário, retorna-se a altura da árvore
  if (node == NULL) return 0;

  int alturaEsquerda = treeHeight(node->left);
  int alturaDireita = treeHeight(node->right);

  return _max(alturaEsquerda, alturaDireita) + 1;
}

int searchInTree(treeNode * node, int x){ // => MUDA EM RELAÇÃO A ÁRVORE BINÁRIA SIMPLES
  // Retorna-se 0 caso o elemento x não esteja dentro da árvore
  // Caso contrário, retorna-se 1 se o elemento estiver dentro da árvore
  if (node == NULL) return 0;
 
  if (x < node->dado){ // Vai para a esquerda
    int achouEsquerda = searchInTree(node->left, x);
    if (achouEsquerda) return 1;
  }
  else if (x > node->dado){ // Vai para a direita
    int achouDireita = searchInTree(node->right, x);
    if (achouDireita) return 1;
  } 
  else {
    return 1;
  }

  return 0; // Se chegou até aqui, a função não achou o valor x
}

treeNode * searchInTreeAndReturn(treeNode * node, int x){
  if (node == NULL || node->dado == x) return node;

  if (x < node->dado){
    return searchInTreeAndReturn(node->left, x);
  }
  else {
    return searchInTreeAndReturn(node->right, x);
  }
}

void printBreadthFirst(treeNode * node){
  if (node == NULL) return;

  int n = countTree(node);

  treeNode ** fila = (treeNode **) malloc(n*sizeof(treeNode*));

  if (fila == NULL){
    printf("Falha na alocação de memória!\n");
    return;
  }

  int inicio = 0;
  int fim = 0;
  fila[fim] = node;
  fim++;

  while (inicio < fim){
    treeNode * currentNode = fila[inicio];
    inicio++;
    printf("%d ", currentNode->dado);

    if (currentNode->left != NULL){
      fila[fim] = currentNode->left;
      fim++;
    }
    if (currentNode->right != NULL){
      fila[fim] = currentNode->right;
      fim++;
    }
  }

  free(fila);
}


int main(){
  treeNode * raiz;
  raiz = NULL;
  raiz = insert(raiz, 50);
  raiz = insert(raiz, 30);
  raiz = insert(raiz, 70);
  raiz = insert(raiz, 20);
  raiz = insert(raiz, 40);
  raiz = insert(raiz, 60);
  raiz = insert(raiz, 80);

  printBreadthFirst(raiz);
  printf("\n");

  printInOrder(raiz);
  printf("\n");

  printf("O maior valor da árvore é %d\n", max(raiz)->dado);
  printf("O menor valor da árvore é %d\n", min(raiz)->dado);

  treeNode * resultado = searchInTreeAndReturn(raiz, 11);
  if (resultado == NULL){
    printf("Nenhum resultado encontrado!\n");
  }
  else {
    printf("O resultado encontrado foi %d\n", resultado->dado);
  }




  freeTree(raiz);
  return 0;
}
