#include <stdio.h>
#include <stdlib.h>

typedef struct treeNode {
  int dado;
  struct treeNode *left;
  struct treeNode *right;
}treeNode;

static int max(int a, int b){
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

  return max(alturaEsquerda, alturaDireita) + 1;
}

int searchInTree(treeNode * node, int x){
  // Retorna-se 0 caso o elemento x não esteja dentro da árvore
  // Caso contrário, retorna-se 1 se o elemento estiver dentro da árvore
 
  if (node == NULL) return 0;
  if (node->dado == x) return 1;

  int achouEsquerda = searchInTree(node->left, x);
  if (achouEsquerda) return 1;

  int achouDireita = searchInTree(node->right, x);
  if (achouDireita) return 1;

  return achouEsquerda || achouDireita;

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
  treeNode * raiz = createTreeNode(1);
  if (raiz == NULL){
    return 1;
  }
  raiz->left = createTreeNode(2);
  if (raiz->left == NULL){
    freeTree(raiz);
    return 1;
  }

  raiz->right = createTreeNode(3);
  if (raiz->right == NULL){
    freeTree(raiz);
    return 1;
  }

  (raiz->left)->left = createTreeNode(4);
  if ((raiz->left)->left == NULL){
    freeTree(raiz);
    return 1;

  }

  printf("----- IMPRIMINDO EM PRE-ORDER -----\n");
  printPreOrder(raiz);
  printf("\n");
  printf("-----\n");

  printf("----- IMPRIMINDO EM IN-ORDER -----\n");
  printInOrder(raiz);
  printf("\n");
  printf("-----\n");

  printf("----- IMPRIMINDO EM POST-ORDER -----\n");
  printPostOrder(raiz);
  printf("\n");
  printf("-----\n");


  int contagem = countTree(raiz);
  printf("A árvore possui %d nós\n", contagem);

  int altura = treeHeight(raiz);
  printf("A altura da árvore é %d\n", altura);

  int x = 67;
  if (searchInTree(raiz, x)){
    printf("O elemento x=%d está dentro da árvore\n", x);
  }
  else {
    printf("O elemento x=%d NÃO está dentro da árvore\n", x);
  }

  printf("----- IMPRIMINDO EM LEVEL-ORDER -----\n");
  printBreadthFirst(raiz);
  printf("\n");
  printf("-----\n");

  freeTree(raiz);
  return 0;
}
