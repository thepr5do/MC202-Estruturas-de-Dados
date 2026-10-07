#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAMANHO_MAXIMO_PALAVRA 50

typedef struct treeNode {
  int frequencia;
  char palavra[TAMANHO_MAXIMO_PALAVRA];

  struct treeNode *left;
  struct treeNode *right;
}treeNode;

treeNode* createTreeNode(int frequencia, char * palavra){
  treeNode* Node = (treeNode*) malloc(sizeof(treeNode));

  if (Node == NULL){
    printf("Falha na alocação de memória!\n");
    return NULL;
  }

  Node->left = NULL;
  Node->right = NULL;
  Node->frequencia = frequencia;
  Node->palavra = palavra;

  return Node;
}

void freeTree(treeNode * node){
  if (node != NULL){
    freeTree(node->left);
    freeTree(node->right);
    free(node);
  }
}

treeNode* insertNode(treeNode *node, int frequencia, char * palavra){
  if (node == NULL){
    treeNode * newNode = createTreeNode(frequencia, palavra);
    return newNode;
  }
  if (frequencia < node->frequencia){
    node->left = insertNode(node->left, frequencia, palavra);
  }
  else if (frequencia > node->frequencia) {
    node->right = insertNode(node->right, frequencia, palavra);
  }

  return node;
}

treeNode* removeNode(treeNode *node, int frequencia, char * palavra){
  if (node == NULL) return NULL;

  if (frequencia < node->frequencia){
    node->left = removeNode(node->left, frequencia, palavra);
  }
  else if (frequencia > node->frequencia) {
    node->right = removeNode(node->right, frequencia, palavra);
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
    node->dado = temp->dado;
    node->left = removeNode(node->left, temp->dado);
  }

  return node;
}


int main(){
  treeNode * raiz;
  raiz = NULL;

  char operacao[13];

  while(scanf(" %c", &operacao) != EOF){
    switch (operacao) {
      case "PRINT"{
        break;
      }
      case "SEARCH"{
        break;
      }
      case "AUTOCOMPLETE"{
        int x;
        int k;

        scanf("%d %d", &x, &k);
        break;
      }
      case "DELETE"{
        int w[TAMANHO_MAXIMO_PALAVRA];

        scanf("%s", w);

        raiz = insertNode(raiz, f, w);

        break;
      }
      case "INSERT"{
        char w[TAMANHO_MAXIMO_PALAVRA];
        int f;

        scanf("%s %d", w, &f);

        raiz = insertNode(raiz, f, w);

        break;
      }
      case "EXIT"{
        freeTree(raiz);
        return 0;
      }
    }
  }

  return 0;
}
