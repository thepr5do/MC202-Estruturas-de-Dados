#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAMANHO_MAXIMO 15

typedef struct treeNode {
  long identificador;
  char visibilidade[TAMANHO_MAXIMO];
  char estado[TAMANHO_MAXIMO];

  struct treeNode *left;
  struct treeNode *right;

  int nodeHeight;
}treeNode;

static int _max(int a, int b){
  return (a > b) ? a : b;
}

void freeTree(treeNode * node){
  if (node != NULL){
    freeTree(node->left);
    freeTree(node->right);
    free(node);
  }
}


treeNode* createTreeNode(long identificador, char *visibilidade, char *estado){
  // Convenção adotada: para um nó nulo (NULL), sua altura será 0;
  // Para uma folha, sua altura será 1;
 
  treeNode* node = (treeNode*) malloc(sizeof(treeNode));
  if (node == NULL){
    printf("Falha na alocação de memória!\n");
    return NULL;
  }

  node->left = NULL;
  node->right = NULL;
  node->identificador = identificador;
  strcpy(node->visibilidade, visibilidade);
  strcpy(node->estado, estado);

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

treeNode* insert(treeNode *node, long novoIdentificador, char *novaVisibilidade, char *novoEstado){
  if (node == NULL){
    treeNode * newNode = createTreeNode(novoIdentificador, novaVisibilidade, novoEstado);
    return newNode;
  }
  else {
    if (novoIdentificador < node->identificador){
      node->left = insert(node->left, novoIdentificador, novaVisibilidade, novoEstado);
    }
    else if (novoIdentificador > node->identificador) {
      node->right = insert(node->right, novoIdentificador, novaVisibilidade, novoEstado);
    }
  }

  updateTreeHeight(node);

  node = balanceTree(node);

  return node;
}

treeNode * searchDocument(treeNode * node, const long id){
  if (node == NULL || id == node->identificador) return node;

  if (id < node->identificador){
    return searchDocument(node->left, id);
  }
  else {
    return searchDocument(node->right, id);
  }
}

void listDocuments(treeNode * node){
  if (node != NULL){
    listDocuments(node->left);
    printf("%ld ", node->identificador);
    listDocuments(node->right);
  }
}

void countDocumentsByState(treeNode * node, int * atualizado, int *desatualizado, int * obsoleto){
  if (node != NULL){
    countDocumentsByState(node->left, atualizado, desatualizado, obsoleto);
    if (strcmp(node->estado, "atualizado") == 0){
      (*atualizado)++;
    }
    else if (strcmp(node->estado, "desatualizado") == 0){
      (*desatualizado)++;

    }
    else if (strcmp(node->estado, "obsoleto") == 0){
      (*obsoleto)++;
    }
    countDocumentsByState(node->right, atualizado, desatualizado, obsoleto);
  }


}


int main(){
  char comando;
  long id;
  char visibilidade[TAMANHO_MAXIMO];
  char estado[TAMANHO_MAXIMO];

  treeNode * raiz;
  raiz = NULL;

  while (scanf(" %c", &comando) == 1){
    if (comando == 'i'){ // insere novo documento
      scanf("%ld %s %s", &id, visibilidade, estado);

      raiz = insert(raiz, id, visibilidade, estado);
    }
    
    else if (comando == 'a'){ // atualiza documento
      scanf("%ld %s %s", &id, visibilidade, estado);

      treeNode * resultadoBusca = searchDocument(raiz, id);

      if (resultadoBusca != NULL){
        strcpy(resultadoBusca->visibilidade, visibilidade);
        strcpy(resultadoBusca->estado, estado);
      }
    }
    else if (comando == 'b'){ // busca por documento
      scanf("%ld", &id);

      treeNode * resultadoBusca = searchDocument(raiz, id);

      if (resultadoBusca != NULL){
        printf("%ld, %s, %s\n", 
            resultadoBusca->identificador, 
            resultadoBusca->visibilidade, 
            resultadoBusca->estado);

      }
      else {
        printf("%ld nao existe\n", id);
      }
    }
    else if (comando == 'l'){ // lista todos os documento (in-order)
      if (raiz != NULL){
        printf("documentos: ");
        listDocuments(raiz);
        printf("\n");
      }
      else {
        printf("indice vazio\n");
      }
    }
    else if (comando == 't'){
      int *atualizado = (int *)malloc(sizeof(int));
      int *desatualizado = (int *)malloc(sizeof(int));
      int *obsoleto = (int *)malloc(sizeof(int));

      *atualizado = 0;
      *desatualizado = 0;
      *obsoleto = 0;

      countDocumentsByState(raiz, atualizado, desatualizado, obsoleto);

      printf("atualizado: %d, desatualizado: %d, obsoleto: %d", 
          *atualizado, *desatualizado, *obsoleto);

      printf("\n");

      free(atualizado);
      free(desatualizado);
      free(obsoleto);
    }
    else if (comando == 'f'){ // finaliza programa
      freeTree(raiz);
      return 0;
    }
  }
}
