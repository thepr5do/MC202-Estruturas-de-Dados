#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>

#define P 4294967311ULL   // primo > 2^32
#define LIMITE 50

typedef struct espaco {
  long long chave;
  int valor;
  char ocupado; // 0: espaco não está ocupado 1: espaço está ocupado;
} espaco;

typedef struct Tabela {
  espaco *t1, *t2;
  uint32_t m;
  uint64_t a1, a2, b1, b2;
} Tabela;

static uint64_t aleatorio(){
  return ((uint64_t)rand() << 45) ^ ((uint64_t)rand() << 30)
          ^ ((uint64_t)rand() << 15) ^ (uint64_t)rand();
}

static void sorteiaParametros(Tabela *t){
  do {
    t->a1 = aleatorio() % (P - 1) + 1; t->b1 = aleatorio() % P;
    t->a2 = aleatorio() % (P - 1) + 1; t->b2 = aleatorio() % P;
  } while (t->a1 == t->a2 && t->b1 == t->b2); // h1 e h2 não podem ser iguais
}

static void calculaHashes(Tabela * t, uint64_t chave, uint32_t *p1, uint32_t *p2){
  *p1 = (uint32_t)(((t->a1 * chave + t->b1) % P) % t->m);
  *p2 = (uint32_t)(((t->a2 * chave + t->b2) % P) % t->m);
}

void liberaTabela(Tabela *t) {
  free(t->t1);
  free(t->t2);
  t->t1 = NULL;
  t->t2 = NULL;
  t->m = 0;
}

void inicializarTabela(Tabela *t, unsigned int n){
  liberaTabela(t);

  uint64_t total = ((uint64_t)n * 10 + 6) / 7;
  uint64_t m = (total + 1) / 2;
  if (m < 1) m = 1;

  t->m = m;
  sorteiaParametros(t);
  t->t1 = calloc(m, sizeof(espaco));
  t->t2 = calloc(m, sizeof(espaco));
}

static int coloca(Tabela * t, espaco atual, espaco *sobra){
  uint32_t p1, p2;

  for (int i = 0; i < LIMITE; i++){
    calculaHashes(t, atual.chave, &p1, &p2);
    espaco expulso = t->t1[p1];
    t->t1[p1] = atual;
    if (!expulso.ocupado) return 1;
    atual = expulso;

    calculaHashes(t, atual.chave, &p1, &p2);
    expulso = t->t2[p2];
    t->t2[p2] = atual;
    if (!expulso.ocupado) return 1;
    atual = expulso;
  }

  *sobra= atual;
  return 0;
}

static void rehash(Tabela * t, espaco pendente){
  espaco * antigo1 = t->t1;
  espaco * antigo2 = t->t2;
  uint32_t m_antigo = t->m;
  uint32_t m_novo = m_antigo;
  espaco sobra;
  int ok;

  do {
    m_novo *= 2;
    t->m = m_novo;
    sorteiaParametros(t);
    t->t1 = calloc(m_novo, sizeof(espaco));
    t->t2 = calloc(m_novo, sizeof(espaco));

    ok = coloca(t, pendente, &sobra);
    for (uint32_t i = 0; i < m_antigo && ok; i++){
      if (antigo1[i].ocupado) ok = coloca(t, antigo1[i], &sobra);
      if (ok && antigo2[i].ocupado) ok = coloca(t, antigo2[i], &sobra);
    }

    if (!ok){
      free(t->t1);
      free(t->t2);
    }
  } while (!ok);

  free(antigo1);
  free(antigo2);
}

static espaco *achar(Tabela *t, long long chave) {
  if (t->m == 0) return NULL;

  uint32_t p1, p2;
  calculaHashes(t, chave, &p1, &p2);

  if (t->t1[p1].ocupado && t->t1[p1].chave == chave) return &t->t1[p1];
  if (t->t2[p2].ocupado && t->t2[p2].chave == chave) return &t->t2[p2];
  return NULL;
}

void inserir(Tabela *t, long long chave, int x){
  if (t->m == 0) return;
  
  espaco *e = achar(t, chave);
  if (e != NULL){
    e->valor = x;
    return;
  }

  espaco atual;
  atual.chave = chave;
  atual.valor = x;
  atual.ocupado = 1;

  espaco sobra;
  if (!coloca(t, atual, &sobra)) rehash(t, sobra);
}

void remover(Tabela *t, long long chave){ 
  espaco *e = achar(t, chave);
  if (e != NULL) e->ocupado = 0;
}

void buscar(Tabela *t, long long chave){
  espaco *e = achar(t, chave);
  if (e != NULL) printf("%lld -> %d\n", chave, e->valor);
  else printf("%lld -> !E\n", chave);
}

int main(){
  char comando;

  Tabela tabela = {NULL, NULL, 0 , 0, 0, 0, 0};

  srand(12345);
  while (scanf(" %c", &comando) == 1){
    if (comando == 'c'){
      // criar uma tabela vazia para armazenar n pares
      unsigned int n;

      scanf("%u", &n);

      inicializarTabela(&tabela, n);

    }
    else if (comando == 'i'){
      // inserir o par (chave, valor) dado
      long long chave;
      int valor;

      scanf("%lld %d", &chave, &valor);
      inserir(&tabela, chave, valor);
    }
    else if (comando == 'r'){
      // remover o par com a chave dada da tabela, se houver.
      long long chave;

      scanf("%lld", &chave);
      remover(&tabela, chave);
    }
    else if (comando == 'b'){
      // imprimir uma linha indicando se a chave está ou não na tabela
      long long chave;

      scanf("%lld", &chave);

      buscar(&tabela, chave);

    }
    else if (comando == 'f'){
      // programa deve terminar. Qualquer memória alocada dinamicamente deve ser liberada antes do término. 
      liberaTabela(&tabela);

      return 0;
    }
  }
}
