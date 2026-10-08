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

typedef struct {
  treeNode **dados;
  int tamanho;
  int capacidade;
  int k;
  int encontrados;
} vetorResultado;

int comparaNodes(const void *a, const void *b) {
    treeNode *nodeA = *(treeNode **)a;
    treeNode *nodeB = *(treeNode **)b;

    if (nodeA->frequencia != nodeB->frequencia) {
        return nodeB->frequencia - nodeA->frequencia;
    }
    return strcmp(nodeA->palavra, nodeB->palavra);
}

static int pior(treeNode *a, treeNode *b){
  return comparaNodes(&a, &b) > 0;
}

static void trocar(treeNode **a, treeNode **b){
  treeNode *t = *a;
  *a = *b;
  *b = t;
}

static void subir(vetorResultado *h, int i){
  while (i > 0){
    int pai = (i - 1) /2;
    if (pior(h->dados[i], h->dados[pai])){
      trocar(&h->dados[i], &h->dados[pai]);
      i = pai;
    }
    else break;
  }
}

static void descer(vetorResultado *h, int i){
  while (1){
    int left = 2*i +1;
    int right = 2*i + 2;
    int maisPior = i;

    if (left < h->tamanho && pior(h->dados[left], h->dados[maisPior])) maisPior = left;
    if (right < h->tamanho && pior(h->dados[right], h->dados[maisPior])) maisPior = right;
 
    if (maisPior == i) break;
 
    trocar(&h->dados[i], &h->dados[maisPior]);
    i = maisPior;
  }
}


static void insereVetor(vetorResultado *h, treeNode *node){
  h->encontrados++;
 
  if (h->k <= 0) return;
 
  if (h->tamanho < h->k){
    h->dados[h->tamanho] = node;
    subir(h, h->tamanho);
    h->tamanho++;
  }
  else if (pior(h->dados[0], node)){
    h->dados[0] = node;
    descer(h, 0);
  }
}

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
  int c = strcmp(palavra, node->palavra);

  if (c < 0){
    node->left = insertNode(node->left, frequencia, palavra);
  }
  else if (c > 0) {
    node->right = insertNode(node->right, frequencia, palavra);
  }
  else{
    node->frequencia = frequencia;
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

treeNode * searchInTree(treeNode * node, const char * palavra){
  if (node == NULL || strcmp(palavra, node->palavra) == 0) return node;

  if (strcmp(palavra, node->palavra) < 0){
    return searchInTree(node->left, palavra);
  }
  else {
    return searchInTree(node->right, palavra);
  }
}

void searchInTreeWithPrefix(treeNode * node, const char * prefixo, int lenPrefixo, vetorResultado * vetorBusca){
  if (node == NULL) return;

  int c = strncmp(prefixo, node->palavra, lenPrefixo);
 
  if (c < 0){
    searchInTreeWithPrefix(node->left, prefixo, lenPrefixo, vetorBusca);
  } 
  else if (c > 0){
    searchInTreeWithPrefix(node->right, prefixo, lenPrefixo, vetorBusca);
  } 
  else{
    searchInTreeWithPrefix(node->left, prefixo, lenPrefixo, vetorBusca);
    insereVetor(vetorBusca, node);
    searchInTreeWithPrefix(node->right, prefixo, lenPrefixo, vetorBusca);
  }
}

void autocomplete(treeNode * node, const int k, char * prefixo){
  vetorResultado vetor;
  vetor.k = k;
  vetor.tamanho = 0;
  vetor.encontrados = 0;
  vetor.dados = (treeNode **) malloc((k > 0 ? k : 1)*sizeof(treeNode *));

  if (vetor.dados == NULL){
    return;
  }

  int lenPrefixo = strlen(prefixo);

  searchInTreeWithPrefix(node, prefixo, lenPrefixo, &vetor);;
  
  if (vetor.encontrados == 0){
    printf("nothing for %s.\n", prefixo);
    free(vetor.dados);
    return;
  }

  qsort(vetor.dados, vetor.tamanho, sizeof(treeNode*), comparaNodes);

  for (int i = 0; i < vetor.tamanho;i++){
    printf("(%s,%d) ", vetor.dados[i]->palavra, vetor.dados[i]->frequencia);
  }
  printf("\n");

  free(vetor.dados);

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
