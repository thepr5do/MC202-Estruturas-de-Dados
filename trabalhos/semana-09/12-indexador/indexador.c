#include <stdio.h>
#include <stdlib.h>

#define TAMANHO_MAXIMO 15

typedef struct treeNode {
  int identificador;
  char visibilidade[TAMANHO_MAXIMO];
  char estado[TAMANHO_MAXIMO];

  struct treeNode *left;
  struct treeNode *right;
}treeNode;

int main(){
  char comando;
  int id;
  char acesso[TAMANHO_MAXIMO];
  char estado[TAMANHO_MAXIMO];

  while (scanf(" %c") != EOF){
    if (comando == 'f'){ // termina programa
      return 0;
    }

    switch (comando){
      case 'i': // inserir 
        scanf("%d %s %s", &id, acesso, estado);

        break;

      case 'a': // atualizar
        scanf("%d %s %s", &x, nivel, estado);
        break;

      case 'b':  // buscar
        scanf("%d", &id);
        break;
      
      case 'l': // listar em ordem crescente

        break;

      case 't': // categorizar por estado
        break;

    }

  }
  return 0;
}
