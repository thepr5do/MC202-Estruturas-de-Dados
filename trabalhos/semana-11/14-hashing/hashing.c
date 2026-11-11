#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>

typedef struct espaco {
  long long chave;
  int valor;
  char ocupado; // 0: espaco não está ocupado 1: espaço está ocupado;
} espaco;

typedef struct Tabela {
  espaco *t1, *t2;
  uint32_t m;
  uint64_t semente;
} Tabela;

void liberaTabela(Tabela *t) {
  free(t->t1);
  free(t->t2);
  t->t1 = NULL;
  t->t2 = NULL;
  t->m = 0;
}

// Foi utilizada a função de hash fmix64 (da murmurHash)
static uint64_t fmix64(uint64_t x) {
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

// Calcula as duas posições a partir de uma única mistura de 64 bits
static void calcula_hashes(uint64_t chave, uint64_t semente,
                           uint32_t m, uint32_t *p1, uint32_t *p2) {
    uint64_t funcao = fmix64(chave ^ semente);
    *p1 = (uint32_t)(funcao & 0xFFFFFFFFULL) % m;  // 32 bits baixos -> h1
    *p2 = (uint32_t)(funcao >> 32) % m;            // 32 bits altos  -> h2
}


void inicializarTabela(Tabela *t, unsigned int n){
  liberaTabela(t);
  uint64_t total = ((uint64_t)n * 10 + 6) / 7;
  uint64_t m = (uint32_t)((total + 1) / 2);
  if (m < 1) m = 1;

  t->m = m;

  t->semente = 0x9e3779b97f4a7c15ULL;
  t->t1 = calloc(m, sizeof(espaco));
  t->t2 = calloc(m, sizeof(espaco));
}

void inserir(Tabela *t, unsigned int chave, int x){
  uint32_t p1, p2;
  calcula_hashes(chave, t->semente, t->m, &p1, &p2);

  if (t->t1[p1].ocupado == 0){
    espaco atual = t->t1[p1];
    atual.valor = x;
    atual.ocupado = 1;
    return;
  }
   if (t->t1[p1].ocupado == 1){
     espaco atual = t->t1[p1];
    return;
  }

}

int main(){
  char comando;

  Tabela tabela = {NULL, NULL, 0 , 0};

  while (scanf(" %c", &comando) == 1){
    if (comando == 'c'){
      // criar uma tabela vazia para armazenar n pares
      unsigned int n;

      scanf("%u", &n);

      inicializarTabela(&tabela, n);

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
      liberaTabela(&tabela);

      return 0;
    }
  }
}
