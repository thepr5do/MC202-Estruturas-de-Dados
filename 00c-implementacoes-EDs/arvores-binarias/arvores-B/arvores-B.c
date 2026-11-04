#include <stdio.h>
#include <stdlib.h>

#define T 3 // grau mínimo

typedef struct node {
  int n; // quantidade de chaves atuais
  int chaves[2*T - 1];
  struct node *filhos[2*T];
  int folha; // 1 se é folha, caso contrário, 0
} node;

node * createNode(int folha){
  node * x = malloc(sizeof(node));
  x->n = 0;
  x->folha = folha;
  for (int i = 0; i < 2*T; i++) x->filhos[i] = NULL;
  return x;
}

node * buscar(node *x, int k){
  int i = 0;
  while (i < x->n && k > x->chaves[i]) i++;

  if (i < x->n && k == x->chaves[i]) return x; // achou o elemento
  if (x->folha) return NULL; // elemento não existe
  return buscar(x->filhos[i], k); // desce a árvore
}

void splitChild(node * parent, int i){
  node *y = parent->filhos[i];
  node *z = createNode(y->folha);
  z->n = T - 1;

  for (int j = 0; j < T - 1; j++)
    z->chaves[j] = y->chaves[j + T];

  if (!y->folha){
    for (int j = 0; j < T; j++)
      z->filhos[j] = y->filhos[j + T];
  }
  y->n = T - 1;

  for (int j = parent->n; j >= i + 1; j--)
    parent->filhos[j + 1] = parent->filhos[j];

  parent->filhos[i + 1] = z;

  for (int j = parent->n - 1; j>=1;j--)
    parent->chaves[j + 1] = parent->chaves[j];

  parent->chaves[i] = y->chaves[T - 1];
  parent->n++;

}
void insertNotFull(node *x, int k) {
    int i = x->n - 1;

    if (x->folha) {
        // desloca chaves maiores e insere ordenado
        while (i >= 0 && k < x->chaves[i]) {
            x->chaves[i + 1] = x->chaves[i];
            i--;
        }
        x->chaves[i + 1] = k;
        x->n++;
    } else {
        while (i >= 0 && k < x->chaves[i]) i--;
        i++;                                   // filho onde k deve entrar

        if (x->filhos[i]->n == 2*T - 1) {       // filho cheio? divide antes
            splitChild(x, i);
            if (k > x->chaves[i]) i++;          // a chave que subiu pode mudar o caminho
        }
        insertNotFull(x->filhos[i], k);
    }
}

void insert(node **root, int k) {
    node *r = *root;
    if (r->n == 2*T - 1) {         // raiz cheia: a árvore cresce em altura
        node *s = createNode(0);
        s->filhos[0] = r;
        *root = s;
        splitChild(s, 0);
        insertNotFull(s, k);
    } else {
        insertNotFull(r, k);
    }
}


int main(){
  node *raiz;
  raiz = NULL;
}
