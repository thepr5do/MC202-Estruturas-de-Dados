#include <stdio.h>

#define QUANTIDADE_MAXIMA_CARACTERES 256

void palindromo(char linha[QUANTIDADE_MAXIMA_CARACTERES]);

int main(){
  char linha[QUANTIDADE_MAXIMA_CARACTERES];


  while (fgets(linha, sizeof(linha), stdin) != NULL){
    linha[strcspn(linha, "\r\n")] = '\0';

    if (linha[0] != '\0'){
        palindromo(linha);
    }
  }


  return 0;
}
