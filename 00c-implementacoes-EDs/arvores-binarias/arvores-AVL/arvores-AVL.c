#include <stdio.h>
#include <stdlib.h>

typedef struct treeNode {
  int dado;
  struct treeNode *left;
  struct treeNode *right;
  int nodeHeight;
}treeNode;

static int _max(int a, int b){
  return (a > b) ? a : b;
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


treeNode* createTreeNode(int x){
  // Convenção adotada: para um nó nulo (NULL), sua altura será 0;
  // Para uma folha, sua altura será 1;
 
  treeNode* node = (treeNode*) malloc(sizeof(treeNode));
  if (node == NULL){
    printf("Falha na alocação de memória!\n");
    return NULL;
  }

  node->left = NULL;
  node->right = NULL;
  node->dado = x;

  node->nodeHeight = 1; 

  return node;
}

int returnTreeHeight(treeNode * node){
  if (node == NULL){
   return 0;
  }
  else {
    return node->nodeHeight;
  }
}

void updateTreeHeight(treeNode * node){
  node->nodeHeight = _max(returnTreeHeight(node->left), returnTreeHeight(node->right)) + 1;
}

static int calculateBalancingFactor(treeNode * node){
  /*
  A convenção foi positivo para a esquerda e negativo para a direita:
    * 0: As alturas da subárvore esquerda e direita são iguais;
    * +1: A subárvore esquerda é mais alta que a direita em uma unidade;
    * -1: A subárvore direita é mais alta que a esquerda em uma unidade;
  */

  if (node)
    return returnTreeHeight(node->left) - returnTreeHeight(node->right);
  else
    return 0;
}

treeNode * leftRotate(treeNode* root){
  treeNode *y, *x;

  y = root->right;
  x = y->left;

  y->left = root;
  root->right = x;

  updateTreeHeight(root);
  updateTreeHeight(y);

  return y;

}
treeNode * rightRotate(treeNode* root){
  treeNode *y, *x;

  y = root->left;
  x = y->right;

  y->right = root;
  root->left = x;

  updateTreeHeight(root);
  updateTreeHeight(y);

  return y;
}

treeNode * rightLeftRotate(treeNode * root){
  root->right = rightRotate(root->right);
  return leftRotate(root);
}

treeNode * leftRightRotate(treeNode * root){
  root->left = leftRotate(root->left);
  return rightRotate(root);
}

treeNode * balanceTree(treeNode * node){
  int fb = calculateBalancingFactor(node);

  if (fb < -1 && calculateBalancingFactor(node->right) <= 0){
    node = leftRotate(node);
  }
  else if (fb > 1 && calculateBalancingFactor(node->left) >= 0){
    node = rightRotate(node);
  }
  else if (fb > 1 && calculateBalancingFactor(node->left) < 0){
    node = leftRightRotate(node);
  }
  else if (fb < -1 && calculateBalancingFactor(node->right) > 0){
    node = rightLeftRotate(node);
  }

  return node;
}


treeNode* insert(treeNode *node, int x){
  if (node == NULL){
    treeNode * newNode = createTreeNode(x);
    return newNode;
  }
  else {
    if (x < node->dado){
      node->left = insert(node->left, x);
    }
    else if (x > node->dado) {
      node->right = insert(node->right, x);
    }
  }

  updateTreeHeight(node);

  node = balanceTree(node);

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

void debugPrint(treeNode *x){
  if (x != NULL){
    debugPrint(x->left);
    printf("%d ", x->dado);
    printf("altura: %d", x->nodeHeight);
    printf("\n");
    debugPrint(x->right);
  }
}


int main(){
  treeNode * raiz;
  raiz = NULL;
  raiz = insert(raiz, 10);
  raiz = insert(raiz, 20);
  raiz = insert(raiz, 30);

  debugPrint(raiz);
  printf("\n");

  freeTree(raiz);
  return 0;
}
