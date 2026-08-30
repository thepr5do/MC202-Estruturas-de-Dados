#include <stdio.h>

#define QUANTIDADE_MAXIMA_CONTATOS 1000
#define QUANTIDADE_MAXIMA_CARACTERES_ENDERECO 100
#define QUANTIDADE_MAXIMA_LETRAS_NOME 50
#define QUANTIDADE_MAXIMA_DIGITOS_TELEFONE 15

/* 
 * TODO:
	 [] definir operações (como fazer-las)
	 [] definir como será a estrutura de dados que foi utilizar (isso vai me salvar muito tempo se acertar de primeira,
   então é melhor pensar bem!)
	 [] utilizar tabulação (\t)
*/

void insercao(void){
  char nome[QUANTIDADE_MAXIMA_LETRAS_NOME];
  scanf("%s", &nome);

  char endereco[QUANTIDADE_MAXIMA_CARACTERES_ENDERECO];
  scanf("%s", &endereco);

  char telefone[QUANTIDADE_MAXIMA_DIGITOS_TELEFONE];
  scanf("%s", &telefone);

  char dia[2];
  char mes[2];
  char ano[2];
  scanf("%s/%s/%s", &dia, &mes, &ano);
  
}

void remocao(void){
	printf("A operação escolhida foi \'remocao\'\n");
}

void busca(void){
	printf("A operação escolhida foi \'busca\'\n");
}

void impressao(void){
	printf("A operação escolhida foi \'impressao\'\n");
}

int main(){
	char operacao;
	while (scanf(" %c", &operacao) == 1 && operacao != 'f'){
		if (operacao == 'i'){
			insercao(); // definir parametros e como fazer cada função
		}	
		if (operacao == 'r'){
			remocao(); // definir parametros e como fazer cada função
		}	
		if (operacao == 'b'){
			busca(); // definir parametros e como fazer cada função
		}	
		if (operacao == 'p'){
			impressao(); // definir parametros e como fazer cada função
		}	
		
	}

	return 0;

}
