#include <stdio.h>
#include <stdlib.h>


int main(){
  char comando;

  while (scanf(" %c", comando) == 1){
    if (comando == 'c'){
      // criar uma tabela vazia para armazenar n pares
      unsigned int n;

      scanf("%d", &n);
    }
    else if (comando == 'i'){
      // inserir o par (chave, valor) dado
      unsigned int chave;
      int valor;

      scanf("%u %d", &chave, &valor);
    }
    else if (comando == 'r'){
      // remover o par com a chave dada da tabela, se houver.
      unsigned int chave;

      scanf("%u", &chave);
    }
    else if (comando == 'b'){
      // imprimir uma linha indicando se a chave está ou não na tabela
      unsigned int chave;

      scanf("%u", &chave);

    }
    else if (comando == 'f'){
      // programa deve terminar. Qualquer memória alocada dinamicamente deve ser liberada antes do término. 

      return 0;
    }
  }
}
