#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
  int n;
  int folha;
  long *chaves;
  long *ini, *fim;
  struct node **filhos;
}node;

typedef struct BTree{
  node * raiz;
  int t;
}BTree;

node * createNode(int t, int folha){
  node * x = malloc(sizeof(node));
  x->n = 0;
  x->folha = folha;
  x->chaves  = malloc((2*t - 1) * sizeof(long));
  x->ini     = malloc((2*t - 1) * sizeof(long));
  x->fim     = malloc((2*t - 1) * sizeof(long));
  x->filhos  = malloc(2*t * sizeof(node *));
  for (int i = 0; i < 2*t; i++) x->filhos[i] = NULL;
  return x;
}

void freeTree(node * x){
  if (x == NULL) return;
  if (!x->folha){
    for (int i = 0; i <= x->n; i++){
      freeTree(x->filhos[i]);
    }
  }

  free(x->chaves);
  free(x->ini);
  free(x->fim);
  free(x->filhos);
  free(x);
}

void splitChild(node * parent, int i, int t){
  node *y = parent->filhos[i];
  node *z = createNode(t, y->folha);
  z->n = t - 1;

  for (int j = 0; j < t - 1; j++){
    z->chaves[j] = y->chaves[j + t];
    z->ini[j] = y->ini[j + t];
    z->fim[j] = y->fim[j + t];
  }

  if (!y->folha){
    for (int j = 0; j < t; j++)
      z->filhos[j] = y->filhos[j + t];
  }
  y->n = t - 1;

  for (int j = parent->n; j >= i + 1; j--)
    parent->filhos[j + 1] = parent->filhos[j];

  parent->filhos[i + 1] = z;

  for (int j = parent->n - 1; j>=i;j--){
    parent->chaves[j + 1] = parent->chaves[j];
    parent->ini[j + 1] = parent->ini[j];
    parent->fim[j + 1] = parent->fim[j];
  }

  parent->chaves[i] = y->chaves[t - 1];
  parent->ini[i] = y->ini[t - 1];
  parent->fim[i] = y->fim[t - 1];
  parent->n++;

}
void insertNotFull(node *x, long k, long ini, long fim, int t) {
    int i = x->n - 1;

    if (x->folha) {
        // desloca chaves maiores e insere ordenado
        while (i >= 0 && k < x->chaves[i]) {
            x->chaves[i + 1] = x->chaves[i];
            x->ini[i + 1] = x->ini[i];
            x->fim[i + 1] = x->fim[i];
            i--;
        }
        x->chaves[i + 1] = k;
        x->ini[i + 1] = ini;
        x->fim[i + 1] = fim;
        x->n++;
    } else {
        while (i >= 0 && k < x->chaves[i]) i--;
        i++;                                   // filho onde k deve entrar

        if (x->filhos[i]->n == 2*t - 1) {       // filho cheio? divide antes
            splitChild(x, i, t);
            if (k > x->chaves[i]) i++;          // a chave que subiu pode mudar o caminho
        }
        insertNotFull(x->filhos[i], k, ini, fim, t);
    }
}

void insert(BTree *arvore, long k, long ini, long fim) {
    int t = arvore->t;
    node *r = arvore->raiz;
    if (r->n == 2*t - 1) {         // raiz cheia: a árvore cresce em altura
        node *s = createNode(t, 0);
        s->filhos[0] = r;
        arvore->raiz = s;
        splitChild(s, 0, t);
        insertNotFull(s, k, ini, fim, t);
    } else {
        insertNotFull(r, k, ini, fim, t);
    }
}

void printInOrderRec(node *x, int *primeiro) {
  for (int i = 0; i < x->n; i++) {
    if (!x->folha) printInOrderRec(x->filhos[i], primeiro);
    if (!*primeiro) printf(" ");
    *primeiro = 0;
    printf("%ld", x->chaves[i]);
  }
  if (!x->folha) printInOrderRec(x->filhos[x->n], primeiro);
}

void printInOrder(node * raiz){
  if (raiz == NULL || raiz->n == 0) {
    printf("A arvore esta vazia.\n");
    return;
  }
  int primeiro = 1;
  printInOrderRec(raiz, &primeiro);
  printf("\n");
}

int height(node * x){
  int h = 0;
  while(!x->folha){
    x = x->filhos[0];
    h++;
  }
  return h;
}

void printInLevel(node *x, int nivel, int *primeiro){
  if (x == NULL) return;

  if (nivel == 0){
    if (!*primeiro) printf(" ");
    *primeiro = 0;

    printf("[");
    for (int i = 0; i < x->n; i++){
      if (i > 0) printf(",");
      printf("%ld", x->chaves[i]);
    }
    printf("]");
    return;
  }

  if (x->folha) return;
  for (int i = 0; i <= x->n; i++){
    printInLevel(x->filhos[i], nivel - 1, primeiro);
  }
}

void printInLevels(node * raiz){
  if (raiz == NULL || raiz->n == 0){

    printf("A arvore esta vazia.\n");

    return;
  } 
  int h = height(raiz);
  for (int l = 0; l <= h; l++){
    int primeiro = 1;
    printf("nivel %d: ", l);
    printInLevel(raiz, l, &primeiro);
    printf("\n");
  }
}

node *search(node *x, long k, int *pos) {
  if (x == NULL) return NULL;
  int i = 0;
  while (i < x->n && k > x->chaves[i]) i++;

  if (i < x->n && k == x->chaves[i]) {
    *pos = i;
    return x;
  }
  if (x->folha) return NULL;
  return search(x->filhos[i], k, pos);
}

int main(){
  char comando;
  BTree arvore;
  arvore.raiz = NULL;
  arvore.t = 0;

  while (scanf(" %c", &comando) == 1){
    if (comando == 'c'){ 
      // cria uma árvore B com grau t vazia
      int t;
      scanf("%d", &t);

      freeTree(arvore.raiz);
      arvore.t = t;

      arvore.raiz = createNode(t, 1);
    }
    
    else if (comando == 'i'){ 
      // adiciona uma entrada ao índice, com código x (long), inicio ini (long) e fim fim (long)
      int x;
      long ini;
      long fim;

      scanf("%d %ld %ld", &x, &ini, &fim);
      int pos;
      if (arvore.raiz != NULL && search(arvore.raiz, x, &pos) == NULL)
        insert(&arvore, x, ini, fim);
    }
    
    else if (comando == 'b'){ 
      // recupera as posições de início e fim para o código x  
      int x;
      int pos;

      scanf("%d", &x);

      node * r = search(arvore.raiz, x, &pos);
      if (r != NULL)
        printf("%d: %ld %ld\n", x, r->ini[pos], r->fim[pos]);
      else
        printf("%d nao esta na arvore\n", x);

    }
    else if (comando == 'l'){ 
      // imprime os códigos na árvore em ordem em uma única linha, separados por espaços
      printInOrder(arvore.raiz);

    }
    else if (comando == 'p'){
      // imprime a árvore por níveis
      printInLevels(arvore.raiz);
    }
    else if (comando == 'f'){ // finaliza programa
      freeTree(arvore.raiz);
      return 0;
    }
  }
}
