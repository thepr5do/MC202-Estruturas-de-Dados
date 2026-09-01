#include <stdio.h>
#include <string.h>

#define QUANTIDADE_MAXIMA_CONTATOS 1000
#define QUANTIDADE_MAXIMA_CARACTERES_ENDERECO 100
#define QUANTIDADE_MAXIMA_LETRAS_NOME 50
#define QUANTIDADE_MAXIMA_DIGITOS_TELEFONE 15

typedef struct {
  char nome[QUANTIDADE_MAXIMA_LETRAS_NOME + 1];
  char endereco[QUANTIDADE_MAXIMA_CARACTERES_ENDERECO + 1];
  char telefone[QUANTIDADE_MAXIMA_DIGITOS_TELEFONE + 1];
  char aniversario[13];
  int ativo;

} Contato;


int insercao(Contato listaContatos[], int NumeroMaximoContatos, int indiceContatoAtual, int *n){
  int posicao = indiceContatoAtual;

  if (posicao >= NumeroMaximoContatos){
    return 0;
  }

  // for (int i = 0; i < indiceContatoAtual; i++){
  //   if (listaContatos[i].ativo == 0){
  //     posicao = i;
  //     break;
  //   }
  // }
  //
  // if (posicao == -1){
  //   posicao = indiceContatoAtual;
  // }

  Contato novoContato = {0};

  scanf(" %49[^\n]", novoContato.nome);
  scanf(" %99[^\n]", novoContato.endereco);
  scanf(" %14[^\n]", novoContato.telefone);
  scanf(" %11[^\n]", novoContato.aniversario);

  novoContato.ativo = 1;

  (*n)++;

  listaContatos[posicao] = novoContato;

  printf("Contato para %s inserido.\n", novoContato.nome);
  printf("\n");

  return 1;
  
}

void remocao(Contato listaContatos[], int NumeroMaximoContatos, int indiceContatoAtual, int *n){
  (void) NumeroMaximoContatos;

  int quantidadeRemovida = 0;
  char nomeContatoRemovido[QUANTIDADE_MAXIMA_LETRAS_NOME + 1];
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
  (void) NumeroMaximoContatos;

  char nomeContatoBuscado[QUANTIDADE_MAXIMA_LETRAS_NOME + 1];
  scanf(" %49[^\n]", nomeContatoBuscado);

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
