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

void split(node * parent, int i){

}

int main(){
  node *raiz;
  raiz = NULL;
}
