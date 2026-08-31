#include <stdio.h>
#include <string.h>

#define QUANTIDADE_MAXIMA_CONTATOS 1000
#define QUANTIDADE_MAXIMA_CARACTERES_ENDERECO 100
#define QUANTIDADE_MAXIMA_LETRAS_NOME 50
#define QUANTIDADE_MAXIMA_DIGITOS_TELEFONE 15

/* 
 * TODO:
	 [] definir operações (como fazer-las)
	 [x] definir como será a estrutura de dados que foi utilizar (isso vai me salvar muito tempo se acertar de primeira,
   então é melhor pensar bem!)
	 [] utilizar tabulação (\t)
   [] implementar função de impressão
   [] ordenar o vetor listaContatos em ordem alfabética em relação aos nomes;
   [] implementar função de busca binária dos nomes
*/

typedef struct {
  char nome[QUANTIDADE_MAXIMA_LETRAS_NOME];
  char endereco[QUANTIDADE_MAXIMA_CARACTERES_ENDERECO];
  char telefone[QUANTIDADE_MAXIMA_DIGITOS_TELEFONE];
  char aniversario[12];
  int ativo;

} Contato;

// typedef struct{
//   char nome[QUANTIDADE_MAXIMA_LETRAS_NOME];
//   int indicePrincipal;
// } ContatoNome;

// int buscaBinariaNomes(Contato listaContatos[], int NumeroMaximoContatos, char nomeProcurado[QUANTIDADE_MAXIMA_LETRAS_NOME]);

void insercao(Contato listaContatos[], int NumeroMaximoContatos, int indiceContatoAtual, int *n){
  /*
   * Insere elementos de forma ordenada em listaNomeContatos
  */
  Contato novoContato = {0};

  // ContatoNome novoContatoNome = {0};

  scanf(" %49[^\n]", novoContato.nome);

  // strcpy(novoContatoNome.nome, novoContato.nome);

  // novoContatoNome.indicePrincipal = indiceContatoAtual;

  novoContato.ativo = 1;

  scanf(" %99[^\n]", novoContato.endereco);

  scanf(" %14[^\n]", novoContato.telefone);
  scanf(" %11[^\n]", novoContato.aniversario);

  // int i = indiceContatoAtual - 1;
  // while (i >= 0 && strcmp(listaNomesContatos[i].nome, novoContatoNome.nome) > 0){
  //   listaNomesContatos[i + 1] = listaNomesContatos[i];
  //   i--;
  // }
  //
  // listaNomesContatos[i+1] = novoContatoNome;

  (*n)++;

  listaContatos[indiceContatoAtual] = novoContato;

  printf("Contato para %s inserido.\n", novoContato.nome);
  printf("\n");
  
}

void remocao(Contato listaContatos[], int NumeroMaximoContatos, int indiceContatoAtual, int *n){
  // int posicao = -1;
  //
  // for (int i = 0; i < *total; i++){
  //   if (strcmp(NomeContatoRemovido, listaNomesContatos[i]) == 0){
  //     posicao = i;
  //     break;
  //   }
  // }
  //
  // for (int i = posicao; i < *total - 1; i++){
  //   listaNomesContatos[i] = listaNomesContatos[i+1];
  // }
  //
  //
  //


  int quantidadeRemovida = 0;
  char nomeContatoRemovido[QUANTIDADE_MAXIMA_LETRAS_NOME];
  scanf(" %49[^\n]", nomeContatoRemovido);
  
  for (int i = 0;  i < indiceContatoAtual; i++){
    if (listaContatos[i].ativo == 1){
      if(strcmp(listaContatos[i].nome, nomeContatoRemovido) == 0){
        listaContatos[i].ativo = 0;
        quantidadeRemovida++;
        (*n)--;
      }
    }
  }


  printf("Contatos de %s removidos: %d.\n", nomeContatoRemovido, quantidadeRemovida);
  printf("\n");

 }

void busca(Contato listaContatos[], int NumeroMaximoContatos, int indiceContatoAtual){
  /*
    * Pensar em implementações eficientes dessa operação
  */

  char nomeContatoBuscado[QUANTIDADE_MAXIMA_LETRAS_NOME];
  scanf(" %49[^\n]", nomeContatoBuscado);

  printf("Resultado da busca:\n");
  
  int ordem = 1;
  int nomesEncontrados = 0;
  for (int i = 0; i < indiceContatoAtual; i++){
    if (listaContatos[i].ativo == 1){
      if(strcmp(listaContatos[i].nome, nomeContatoBuscado) == 0){
        printf("(%d) %s\t%s\t%s\t%s\n", 
              ordem, 
              listaContatos[i].nome, 
              listaContatos[i].endereco, 
              listaContatos[i].telefone,
              listaContatos[i].aniversario);
        nomesEncontrados++;
      }
      ordem++;
    }
  }

  if (nomesEncontrados == 0){
    printf("Nenhum contato.\n");
  }

  printf("\n");

}

void impressao(Contato listaContatos[], int NumeroMaximoContatos, int indiceContatoAtual, int *n){
  printf("Listagem:\n");
  
  if (*n == 0){
    printf("Nenhum contato.\n");
    printf("\n");

  }

  else {
    int ordem = 1;
    for (int i = 0; i < indiceContatoAtual; i++){
      if (listaContatos[i].ativo == 1){
        printf("(%d) %s\t%s\t%s\t%s\n", 
              ordem, 
              listaContatos[i].nome, 
              listaContatos[i].endereco, 
              listaContatos[i].telefone,
              listaContatos[i].aniversario);
        ordem++;
      }
    }
  }

  printf("\n");
}

int main(){
	char operacao;
  int indiceContatoAtual = 0;
  int n = 0;
  
  Contato listaContatos[QUANTIDADE_MAXIMA_CONTATOS];
  // ContatoNome listaNomesContatos[QUANTIDADE_MAXIMA_CONTATOS];

	while (scanf(" %c", &operacao) == 1 && operacao != 'f'){
		if (operacao == 'i'){
			insercao(listaContatos, QUANTIDADE_MAXIMA_CONTATOS, indiceContatoAtual, &n);
      indiceContatoAtual++;
		}	
		if (operacao == 'r'){
			remocao(listaContatos, QUANTIDADE_MAXIMA_CONTATOS, indiceContatoAtual, &n); 
		}	
		if (operacao == 'b'){
			busca(listaContatos, QUANTIDADE_MAXIMA_CONTATOS, indiceContatoAtual); 
		}	
		if (operacao == 'p'){
			impressao(listaContatos, QUANTIDADE_MAXIMA_CONTATOS, indiceContatoAtual, &n); 
		}	
		
	}

	return 0;

}
