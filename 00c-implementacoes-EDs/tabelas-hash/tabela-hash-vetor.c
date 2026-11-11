#include <stdio.h>
#include <stdlib.h>

#define TAM 31

void inicializarTabela(int t[]){
  int i;

  for (int i = 0; i < TAM; i++){
    t[i] = 0;
  }
}

int funcaoHash(int chave) {
  return chave % TAM;
}

void inserir(int t[], int valor){
  int id = funcaoHash(valor);
  
  while (t[id] != 0){
    id = funcaoHash(id + 1);

  }

  t[id] = valor;
}

int buscar(int t[], int chave){
  int id = funcaoHash(chave);

  while (t[id] != 0){
    if (t[id] == chave)
      return t[id];
    else 
      id = funcaoHash(id + 1);
  }
  return -1;

}

void imprimir(int t[]){
  int i;
  for (i = 0; i < TAM; i++){
    if (t[i] != 0){
      printf("t[%d] = %d\n", i, t[i]);
    }
  }
}

int main(){
  // quantidade de elementos = 15
  /* fórmula para calcular o número de elementos:
   * TAM = 2 * 15 = 31 (pegar primo mais próximo)
  */
  int tabela[TAM];
  inicializarTabela(tabela);

  char comando;

  while (scanf(" %c", &comando) == 1){
    if (comando == 'i'){
      int x;
      scanf("%d", &x);

      inserir(tabela, x);
    }
    else if (comando == 'b'){
      int x;
      scanf("%d", &x);

      int resultado = buscar(tabela, x);

      if (resultado == -1){
        printf("elemento não encontrado.\n");
      }
      else {
        printf("%d\n", resultado);
      }
    }
    else if (comando == 'p') {
      imprimir(tabela);
    }
    else if (comando == 'f'){
      return 0;
    }
  }

}
