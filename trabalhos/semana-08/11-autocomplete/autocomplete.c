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

static treeNode * _maiorEsquerda(treeNode ** node){
  treeNode *aux = *node;
  while (aux->right != NULL){
    aux = aux->right;
  }

  return aux;
}


treeNode* createTreeNode(int frequencia, const char * palavra){
  treeNode* Node = (treeNode*) malloc(sizeof(treeNode));

  if (Node == NULL){
    printf("Falha na alocação de memória!\n");
    return NULL;
  }

  Node->left = NULL;
  Node->right = NULL;
  Node->frequencia = frequencia;
  strcpy(Node->palavra, palavra);

  return Node;
}

void freeTree(treeNode * node){
  if (node != NULL){
    freeTree(node->left);
    freeTree(node->right);
    free(node);
  }
}

void printInOrder(treeNode *node){
  if (node != NULL){
    printInOrder(node->left);
    printf("%s ", node->palavra);
    printInOrder(node->right);
  }
}

treeNode* insertNode(treeNode *node, int frequencia, char * palavra){
  if (node == NULL){
    treeNode * newNode = createTreeNode(frequencia, palavra);
    return newNode;
  }

  if (strcmp(palavra, node->palavra) < 0){
    node->left = insertNode(node->left, frequencia, palavra);
  }
  else if (strcmp(palavra, node->palavra) > 0) {
    node->right = insertNode(node->right, frequencia, palavra);
  }
  else{
    node->frequencia = frequencia;
    return node;
  }

  return node;
}

treeNode* removeNode(treeNode *node, char * palavra){
  if (node == NULL) return NULL;

  if (strcmp(palavra, node->palavra) < 0){
    node->left = removeNode(node->left, palavra);
  }
  else if (strcmp(palavra, node->palavra) > 0) {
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

treeNode * searchInTree(treeNode * node, const char * palavra){
  if (node == NULL || strcmp(palavra, node->palavra) == 0) return node;

  if (strcmp(palavra, node->palavra) < 0){
    return searchInTree(node->left, palavra);
  }
  else {
    return searchInTree(node->right, palavra);
  }
}

int countTree(treeNode * node, const char * prefixo){
  if (node == NULL) return 0;

  int match = 0;
  if (strncmp(prefixo, node->palavra, strlen(prefixo)) == 0){
    match = 1;
  }

  return match + countTree(node->left, prefixo) + countTree(node->right, prefixo);
}

void searchInTreeWithPrefix(treeNode * node, const char * prefixo, treeNode ** vetorBusca, int *indice){
  if (node == NULL) return;

  int c = strncmp(prefixo, node->palavra, strlen(prefixo));
 
  if (c < 0){
    searchInTreeWithPrefix(node->left, prefixo, vetorBusca, indice);
  } 
  else if (c > 0){
    searchInTreeWithPrefix(node->right, prefixo, vetorBusca, indice);
  } 
  else{
    vetorBusca[*indice] = node;
    (*indice)++;
  }
}

void autocomplete(treeNode * node, const int k, char * prefixo){
  int m = countTree(node, prefixo);

  treeNode ** vetorBusca = (treeNode **) malloc(m*sizeof(treeNode*));

  searchInTreeWithPrefix(node, prefixo, vetorBusca, 0);

  for (int i = 0; i < m;i++){
    printf("%s", vetorBusca[i]->palavra);
  }

}

int main(){
  treeNode * raiz;
  raiz = NULL;

  char comando[13];

  while(scanf(" %s", comando) != EOF){
      if (strcmp(comando, "PRINT") == 0){
        if (raiz == NULL){
          printf("the dictionary is empty.\n");
        }
        else {
          printInOrder(raiz);
          printf("\n");
        }
      }
      else if (strcmp(comando, "SEARCH") == 0){
        char w[TAMANHO_MAXIMO_PALAVRA];

        scanf("%s", w);

        treeNode * resultadoBusca = searchInTree(raiz, w);
        
        if (resultadoBusca == NULL){
          printf("%s not found.\n", w);
        }
        else {
          printf("%s %d\n", resultadoBusca->palavra, resultadoBusca->frequencia);
        }
      }
      else if (strcmp(comando,"AUTOCOMPLETE") == 0){
        char x[TAMANHO_MAXIMO_PALAVRA];
        int k;

        scanf("%s %d", x, &k);

        autocomplete(raiz ,k, x);
      }
      else if (strcmp(comando, "DELETE") == 0){
        char w[TAMANHO_MAXIMO_PALAVRA];

        scanf("%s", w);

        raiz = removeNode(raiz, w);
      }
      else if (strcmp(comando, "INSERT") == 0){
        char w[TAMANHO_MAXIMO_PALAVRA];
        int f;

        scanf("%s %d", w, &f);

        raiz = insertNode(raiz, f, w);
      }
      else if (strcmp(comando, "EXIT") == 0) {
        freeTree(raiz);
        return 0;
      }
    }

  return 0;
}
