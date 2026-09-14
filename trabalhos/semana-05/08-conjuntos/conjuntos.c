#include <stdio.h>
#include <stdlib.h>

#define NUMERO_MAXIMO_CONJUNTOS 128

typedef struct Elemento {
  int valor;

  struct Elemento *proximo;
} Elemento;

void inserirElemento(Elemento **head, int elemento){ // realiza inserção ordenada dos elementos
  Elemento *novo = (Elemento *) malloc(sizeof(Elemento));
  novo->valor = elemento;

  if (*head == NULL || elemento < (*head)->valor){
    novo->proximo = *head;
    *head = novo;
    return;
  }

  Elemento *anterior = *head;
  Elemento *atual = (*head)->proximo;

  while (atual != NULL && atual->valor < elemento){
    anterior = atual;
    atual = atual->proximo;
  }

  novo->proximo = atual;
  anterior->proximo = novo;

}

void removerElemento(Elemento **head, int elemento){ // realiza remoção ordenada dos elementos
  Elemento *atual = *head;
  Elemento *anterior = NULL;

  while (atual != NULL && atual->valor < elemento){
    anterior = atual;
    atual = atual->proximo;
  }

  if (anterior == NULL){
    *head = atual->proximo;
  }
  else {
    anterior->proximo = atual->proximo;
  }

  free(atual);

}

int pertence(Elemento **head, int elemento){
  Elemento *atual = *head;

  while (atual != NULL){
    if (atual->valor == elemento){
      return 1; // elemento repete
    }
    atual = atual->proximo;
  }

  return 0; // elemento não repete
}

void imprimirElementos(Elemento **head, int i){
  printf("C%d = {", i);

  Elemento *atual = *head;
  while (atual != NULL){
    printf("%d", atual->valor);

    if (atual->proximo != NULL){
      printf(", ");
    }

    atual = atual->proximo;
  }

  printf("}\n");

}

void diferencaConjuntos(Elemento **destino, Elemento *a, Elemento *b){
  Elemento *resultado = NULL;
  Elemento *ultimo = NULL;

  while (a != NULL && b != NULL){
    if (a->valor < b->valor){
      Elemento *novo = malloc(sizeof(Elemento));

      novo->valor = a->valor;
      novo->proximo = NULL;

      if (resultado == NULL){
        resultado = novo;
        ultimo = novo;
      }
      else {
        ultimo->proximo = novo;
        ultimo = novo;
      }

      a = a->proximo;

    }
    else if (a->valor > b->valor){
      b = b->proximo;
    }
    else {
      a = a->proximo;
      b = b->proximo;
    }

  }

  while (a != NULL){ 
    Elemento *novo = malloc(sizeof(Elemento));
    novo-> valor = a->valor;
    novo->proximo = NULL;

    if (resultado == NULL){
      resultado = novo;
      ultimo = novo;
    }
    else {
      ultimo->proximo = novo;
      ultimo = novo;
    }

    a = a->proximo;
  }

  *destino = resultado;

}

void interseccaoConjuntos(Elemento **destino, Elemento *a, Elemento *b){
  Elemento *resultado = NULL;
  Elemento *ultimo = NULL;

  while (a != NULL && b != NULL){
    int valor;

    if (a->valor < b->valor){
      a = a->proximo;
    }
    else if (a->valor > b->valor){
      b = b->proximo;
    }
    else {
      valor = a->valor;
      Elemento *novo = malloc(sizeof(Elemento));

      novo->valor = valor;
      novo->proximo = NULL;

      if (resultado == NULL){
        resultado = novo;
        ultimo = novo;
      }
      else {
        ultimo->proximo = novo;
        ultimo = novo;
      }

      a = a->proximo;
      b = b->proximo;
    }

  }

  *destino = resultado;

}

void unirConjuntos(Elemento **destino, Elemento *a, Elemento *b){
  Elemento *resultado = NULL;
  Elemento *ultimo = NULL;

  while (a != NULL && b != NULL){
    int valor;

    if (a->valor < b->valor){
      valor = a->valor;
      a = a->proximo;
    }
    else if (a->valor > b->valor){
      valor = b->valor;
      b = b->proximo;
    }
    else {
      valor = a->valor;
      a = a->proximo;
      b = b->proximo;
    }

    Elemento *novo = malloc(sizeof(Elemento));

    novo->valor = valor;
    novo->proximo = NULL;

    if (resultado == NULL){
      resultado = novo;
      ultimo = novo;
    }
    else {
      ultimo->proximo = novo;
      ultimo = novo;
    }
  }

  Elemento *resto = (a != NULL) ? a : b;
  while (resto != NULL){ 
    Elemento *novo = malloc(sizeof(Elemento));
    novo-> valor = resto->valor;
    novo->proximo = NULL;

    if (resultado == NULL){
      resultado = novo;
      ultimo = novo;
    }
    else {
      ultimo->proximo = novo;
      ultimo = novo;
    }

    resto = resto->proximo;
  }

  *destino = resultado;

}

int main(){
  char operacao;

  Elemento *arrayConjuntos[NUMERO_MAXIMO_CONJUNTOS];

  for (int k = 0; k < NUMERO_MAXIMO_CONJUNTOS; k++){
    arrayConjuntos[k] = NULL;
  }

  while(scanf(" %c", &operacao) != EOF){
    switch (operacao){
      case 'c': { // cria conjunto vazio
        int i;
        scanf(" %d", &i);

        if (arrayConjuntos[i] != NULL){
            free(arrayConjuntos[i]);
        }

        arrayConjuntos[i] = NULL;

        break;
      }
      case 'i': { // inserir elementos 
        int i;
        scanf("%d", &i);

        int quantidadeInserida;
        scanf("%d", &quantidadeInserida);
        
        for (int j = 0; j < quantidadeInserida; j++) {
          int x;
          scanf("%d", &x);

          if (!pertence(&arrayConjuntos[i], x)){
            inserirElemento(&arrayConjuntos[i], x);
          }
        }

        break;
      }
      case 'r': { // remover elementos
        int i;
        scanf("%d", &i);

        int quantidadeRemovida;
        scanf("%d", &quantidadeRemovida);
        
        for (int j = 0; j < quantidadeRemovida; j++) {
          int x;
          scanf("%d", &x);

          if (pertence(&arrayConjuntos[i], x)){
            removerElemento(&arrayConjuntos[i], x);
          }
        }

        break;
      }
      case 'u': { // unir conjuntos
        int i;
        int j;
        int k;

        Elemento * resultado = NULL;

        scanf("%d %d %d", &i, &j, &k);

        unirConjuntos(&resultado, arrayConjuntos[j], arrayConjuntos[k]);

        Elemento *atual = arrayConjuntos[i];

        while (atual != NULL){
          Elemento *tmp = atual;
          atual = atual->proximo;
          free(tmp);
        }

        arrayConjuntos[i] = resultado;

        break;
      }
      case 'n': { // intersecção de conjuntos
        int i;
        int j;
        int k;

        Elemento * resultado = NULL;

        scanf("%d %d %d", &i, &j, &k);

        interseccaoConjuntos(&resultado, arrayConjuntos[j], arrayConjuntos[k]);

        Elemento *atual = arrayConjuntos[i];

        while (atual != NULL){
          Elemento *tmp = atual;
          atual = atual->proximo;
          free(tmp);
        }

        arrayConjuntos[i] = resultado;

        break;
      }
      case 'm': { // diferença de conjuntos
        int i;
        int j;
        int k;

        Elemento * resultado = NULL;

        scanf("%d %d %d", &i, &j, &k);

        diferencaConjuntos(&resultado, arrayConjuntos[j], arrayConjuntos[k]);

        Elemento *atual = arrayConjuntos[i];

        while (atual != NULL){
          Elemento *tmp = atual;
          atual = atual->proximo;
          free(tmp);
        }

        arrayConjuntos[i] = resultado;

        break;
        }
      case 'e': { // imprimir "x esta em Ci" ou "x nao esta em Ci"
        int i;
        scanf(" %d", &i);

        int x;
        scanf(" %d", &x);

        if (pertence(&arrayConjuntos[i], x)){
          printf("%d esta em C%d\n", x, i);
        }
        else {
          printf("%d nao esta em C%d\n", x, i);
        }

        break;
      }
      case 'p': { // imprimir os elementos do conjunto ci em ordem crescente
        int i;
        scanf(" %d", &i);

        imprimirElementos(&arrayConjuntos[i], i);

        break;
      }
      case 't': { // terminar programa (liberar a memória ocupada pelos conjuntos)

        for (int k = 0; k < NUMERO_MAXIMO_CONJUNTOS; k++){
          free(arrayConjuntos[k]);
        }

        return 0;
      }
    }
  }

  return 0;
}
