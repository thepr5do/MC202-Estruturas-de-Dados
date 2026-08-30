#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define TAMANHO_MAXIMO_FRASE 300000
#define TAMANHO_MAXIMO_PALAVRA 100
#define QUANTIDADE_MAXIMA_DIGITOS 5

int verificaVogal(char c){
  c = tolower(c);
  return (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u');
}

void goatLatin(char frase[TAMANHO_MAXIMO_FRASE]){
  char resultado[2*TAMANHO_MAXIMO_FRASE];
  char *pResultado = resultado;

  int numeroAtual = 0;
  int soma = 0;
  int construindoNumero = 0;

  char palavraAtual[TAMANHO_MAXIMO_PALAVRA];
  int posicaoPalavra = 0;

  int tamanhoFrase = strlen(frase);
  for (int i = 0; i <= tamanhoFrase; i++){
    char caracter = frase[i];

    if (isdigit(caracter)){
      numeroAtual = numeroAtual * 10 + (caracter - '0'); // concatena digitos por meio de aritmética (mais eficiente)
      construindoNumero = 1;
      continue;
    } 

    else if (construindoNumero){
      soma += numeroAtual;
      numeroAtual = 0;
      construindoNumero = 0;
    }

    if (ispunct(caracter)){
      continue;
    }

    if (isalpha(caracter)){
      if (posicaoPalavra < TAMANHO_MAXIMO_PALAVRA - 1){
        palavraAtual[posicaoPalavra++] = caracter;
      }
    }
    else if (isspace(caracter) || caracter == '\0'){
      if (posicaoPalavra > 0){
        palavraAtual[posicaoPalavra] = '\0';

        if (pResultado != resultado){
          *pResultado++ = ' ';
        }
        char primeiraLetra = palavraAtual[0];
        
        if (verificaVogal(primeiraLetra)){
            strcpy(pResultado, palavraAtual);
            pResultado += posicaoPalavra;

            *pResultado++ = 'm';
            *pResultado++ = 'a';
          }
        else {
            strcpy(pResultado, palavraAtual + 1);
            pResultado += posicaoPalavra - 1;

            *pResultado++ = primeiraLetra;
            *pResultado++ = 'm';
            *pResultado++ = 'a';
          }

        int tamanhoPalavra = strlen(palavraAtual);

        for (int i = 0; i < tamanhoPalavra; i++){
            *pResultado++ = 'a';
        }
        posicaoPalavra = 0;
        }
      }
    }
  
  if (construindoNumero){
    soma += numeroAtual;
    construindoNumero = 0;
  }

  *pResultado = '\0';

  if (soma == 1){
    if (resultado[0] == '\0'){
      printf("1 goat says:\n");
    }

    else {
      printf("1 goat says: %s\n", resultado);
    }
  }
  else {
    if (resultado[0] == '\0'){
      printf("%d goats say:\n", soma);
    }

    else{
      printf("%d goats say: %s\n", soma, resultado);
    }
  }
}

int main(){
  char frase[TAMANHO_MAXIMO_FRASE];

  while (fgets(frase, sizeof(frase), stdin) != NULL){
    frase[strcspn(frase, "\r\n")] = '\0';

    if (frase[0] != '\0'){
      goatLatin(frase);
    }
  }

  return 0;
}
