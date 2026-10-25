#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAMANHO_MAXIMO 15

typedef struct treeNode {
  long identificador;
  unsigned char visibilidade; // 0: restrito, 1: interno, 2: público, 3: bloqueado
  unsigned char estado; // 0: atualizado, 1: desatualizado, 2: obsoleto

  struct treeNode *left;
  struct treeNode *right;

  int nodeHeight;
}treeNode;

const char * nomeVisibilidade(unsigned char visibilidade){
  if (visibilidade == 0) return "restrito";
  else if (visibilidade == 1) return "interno";
  else if (visibilidade == 2) return "publico";
  else return "bloqueado";
}

const char * nomeEstado(unsigned char estado){
  if (estado == 0) return "atualizado";
  else if (estado == 1) return "desatualizado";
  else return "obsoleto";
}

int codigoVisibilidade(const char *visibilidade){
  if (strcmp(visibilidade, "restrito") == 0) return 0;
  else if (strcmp(visibilidade, "interno") == 0) return 1;
  else if (strcmp(visibilidade, "publico") == 0) return 2;
  return 3; // bloqueado
}

int codigoEstado(const char *estado){
  if (strcmp(estado, "atualizado") == 0) return 0;
  if (strcmp(estado, "desatualizado") == 0) return 1;
  return 2; // bloqueado
}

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


treeNode* createTreeNode(long identificador, unsigned char visibilidade, unsigned char estado){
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
  node->visibilidade = visibilidade;
  node->estado = estado;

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

treeNode* insert(treeNode *node, long novoIdentificador, char novaVisibilidade, char novoEstado, int *inserido){
  if (node == NULL){
    treeNode * newNode = createTreeNode(novoIdentificador, novaVisibilidade, novoEstado);
    if (newNode != NULL) *inserido = 1;
    return newNode;
  }
  else {
    if (novoIdentificador < node->identificador){
      node->left = insert(node->left, novoIdentificador, novaVisibilidade, novoEstado, inserido);
    }
    else if (novoIdentificador > node->identificador) {
      node->right = insert(node->right, novoIdentificador, novaVisibilidade, novoEstado, inserido);
    }
    else return node;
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

int countDigits(long id){
  int digits = 1;
  if (id < 0){
    digits++;
    id = -id;
  }
  while (id >= 10){
    id /= 10;
    digits++;
  }

  return digits;
  
}

char * listDocuments(treeNode * node, char * p){
  if (node == NULL) return p;

  p = listDocuments(node->left, p);
  p += sprintf(p, "%ld ", node->identificador);
  return listDocuments(node->right, p);
}


int main(){
  char comando;
  long id;
  char visibilidade[TAMANHO_MAXIMO]; 
  char estado[TAMANHO_MAXIMO]; 

  treeNode * raiz;
  raiz = NULL;

  // contagem[0] = atualizado, contagem[1] = desatualizado, contagem[2] = obsoleto
  int contagem[3] = {0, 0, 0};

  char *cache = NULL;
  size_t tamanhoCache = 0;
  size_t totalCaracteres = 0;
  int cacheDesatualizado = 1;


  while (scanf(" %c", &comando) == 1){
    if (comando == 'i'){ // insere novo documento
      scanf("%ld %14s %14s", &id, visibilidade, estado);

      int v = codigoVisibilidade(visibilidade);
      int e = codigoEstado(estado);
      int inseriu = 0;

      raiz = insert(raiz, id, v, e, &inseriu);

      if (inseriu){
        contagem[e]++;
        totalCaracteres += countDigits(id) + 1;
        cacheDesatualizado = 1;
      }

    }
    
    else if (comando == 'a'){ // atualiza documento
      scanf("%ld %14s %14s", &id, visibilidade, estado);

      treeNode * resultadoBusca = searchDocument(raiz, id);

      if (resultadoBusca != NULL){
        int e = codigoEstado(estado);

        contagem[resultadoBusca->estado]--;
        contagem[e]++;

        resultadoBusca->visibilidade = codigoVisibilidade(visibilidade);
        resultadoBusca->estado = e;
      }
    }
    
    else if (comando == 'b'){ // busca por documento
      scanf("%ld", &id);

      treeNode * resultadoBusca = searchDocument(raiz, id);
      if (resultadoBusca != NULL){

        printf("%ld, %s, %s\n", 
            resultadoBusca->identificador,
            nomeVisibilidade(resultadoBusca->visibilidade),
            nomeEstado(resultadoBusca->estado));

      }
      else {
        printf("%ld nao existe\n", id);
      }
    }
    else if (comando == 'l'){ // lista todos os documentos (in-order)
      if (raiz != NULL){
        if (cacheDesatualizado){
          free(cache);
          cache = (char*) malloc(totalCaracteres + 1);
 
          char *fim = listDocuments(raiz, cache);
          tamanhoCache = fim - cache;
          cacheDesatualizado = 0;
        }
 
        printf("documentos: ");
        fwrite(cache, 1, tamanhoCache, stdout);
        printf("\n");
      }
      else {
        printf("indice vazio\n");
      }
    }
    else if (comando == 't'){
      printf("atualizado: %d, desatualizado: %d, obsoleto: %d", 
          contagem[0], contagem[1], contagem[2]);

      printf("\n");
    }
    else if (comando == 'f'){ // finaliza programa
      free(cache);
      freeTree(raiz);
      return 0;
    }
  }
}
