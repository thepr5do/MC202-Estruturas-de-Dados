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


int insercao(Contato listaContatos[], int NumeroMaximoContatos, int indiceContatoAtual, int *n){
  /*
   * Insere elementos de forma ordenada em listaNomeContatos
  */

  int posicao = -1;

  for (int i = 0; i < indiceContatoAtual; i++){
    if (listaContatos[i].ativo == 0){
      posicao = i;
      break;
    }
  }

  if (posicao == -1){
    posicao = indiceContatoAtual;
  }

  if (posicao >= NumeroMaximoContatos){
    return 0;
  }

  Contato novoContato = {0};

  scanf(" %50[^\n]", novoContato.nome);
  scanf(" %100[^\n]", novoContato.endereco);
  scanf(" %15[^\n]", novoContato.telefone);
  scanf(" %12[^\n]", novoContato.aniversario);

  novoContato.ativo = 1;

  (*n)++;

  listaContatos[posicao] = novoContato;

  printf("Contato para %s inserido.\n", novoContato.nome);
  printf("\n");

  return posicao == indiceContatoAtual;
  
}

void remocao(Contato listaContatos[], int NumeroMaximoContatos, int indiceContatoAtual, int *n){
  (void) NumeroMaximoContatos;

  int quantidadeRemovida = 0;
  char nomeContatoRemovido[QUANTIDADE_MAXIMA_LETRAS_NOME];
  scanf(" %50[^\n]", nomeContatoRemovido);
  
  for (int i = 0;  i < indiceContatoAtual; i++){
    if (listaContatos[i].ativo == 1){
      if(strstr(listaContatos[i].nome, nomeContatoRemovido) != NULL){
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
  (void) NumeroMaximoContatos;

  char nomeContatoBuscado[QUANTIDADE_MAXIMA_LETRAS_NOME];
  scanf(" %50[^\n]", nomeContatoBuscado);

  printf("Resultado da busca:\n");
  
  int ordem = 1;
  int nomesEncontrados = 0;
  for (int i = 0; i < indiceContatoAtual; i++){
    if (listaContatos[i].ativo == 1){
      if(strstr(listaContatos[i].nome, nomeContatoBuscado) != NULL){
        nomesEncontrados++;
        printf("(%d) %s\t%s\t%s\t%s\n", 
              ordem, 
              listaContatos[i].nome, 
              listaContatos[i].endereco, 
              listaContatos[i].telefone,
              listaContatos[i].aniversario);
        printf("\n");
      }
      ordem++;
    }
  }

  if (nomesEncontrados == 0){
    printf("Nenhum contato.\n");
    printf("\n");
  }
}

void impressao(Contato listaContatos[], int NumeroMaximoContatos, int indiceContatoAtual, int *n){
  (void) NumeroMaximoContatos;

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
    printf("\n");
  }
}

int main(){
	char operacao;
  int n = 0;
  int indiceContatoAtual = 0;
  
  Contato listaContatos[QUANTIDADE_MAXIMA_CONTATOS];

  for (int i = 0; i < QUANTIDADE_MAXIMA_CONTATOS; i++){
    listaContatos[i].ativo = 0;

  }

	while (scanf(" %c", &operacao) == 1 && operacao != 'f'){
		if (operacao == 'i'){
      if (insercao(listaContatos, QUANTIDADE_MAXIMA_CONTATOS, indiceContatoAtual, &n)){
        indiceContatoAtual++;
      }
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
