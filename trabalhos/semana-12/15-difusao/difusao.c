#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct Aresta {
  int destino;
  int proxima;
} Aresta;

typedef struct Grafo{
  int numeroVertices;
  int numeroArestas;
  Aresta * vetorArestas;
  double * vetorEstado; // guarda os valores de estado para cada vértice
  int * head;
} Grafo;

double calculaMediaVizinhaca(Grafo *G, int origem, int D, const double * estado, int *dist, int *marca, int *fila, int sinal){
  int ini = 0;
  int fim = 0;

  double soma = 0.0;

  fila[fim++] = origem;
  marca[origem] = sinal;
  dist[origem] = 0;

  while (ini < fim){
    int u = fila[ini++];
    soma += estado[u];

    if(dist[u] == D) continue;

    for (int e = G->head[u]; e != -1; e = G->vetorArestas[e].proxima){
      int w = G->vetorArestas[e].destino;
      if (marca[w] != sinal){
        marca[w] = sinal;
        dist[w] = dist[u] + 1;
        fila[fim++] = w;
      }
    }
  }

  return soma / fim;
}

int difusao(Grafo *G, int K, int D){
  int N = G->numeroVertices;

  int iteracoes = 0;
  int sinal = 0;

  int *dist = malloc(N * sizeof(int));
  int *fila = malloc(N * sizeof(int));
  int *marca = malloc(N * sizeof(int));
  double *atual = G->vetorEstado;
  double *novo = malloc(N * sizeof(double));

  for (int iteracao = 0; iteracao < K; iteracao++){
    double diferencaMaxima = 0.0;

    for (int v = 0; v < N; v++){
      novo[v] = calculaMediaVizinhaca(G, v, D, atual, dist, marca, fila, ++sinal);

      double diferenca = fabs(novo[v] - atual[v]);
      if (diferenca > diferencaMaxima) diferencaMaxima = diferenca;
    }

    for (int v = 0; v < N; v++) atual[v] = novo[v];

    iteracoes++;
    if (diferencaMaxima < 0.0001) break;
  }

  free(novo); 
  free(dist);
  free(fila);
  free(marca);

  return iteracoes;

}

Grafo * inicializaGrafo(int numeroVertices, int numeroArestas){
  Grafo *G = (Grafo*) malloc(sizeof(Grafo));
  G->numeroVertices = numeroVertices;
  G->numeroArestas = 0;
  
  G->vetorEstado = (double*) malloc((size_t) numeroVertices * sizeof(double));
  G->head = (int*) malloc((size_t) numeroVertices * sizeof(int));
  G->vetorArestas = (Aresta*) malloc(2*numeroArestas * sizeof(Aresta));

  for (int i = 0; i < numeroVertices; i++){
    G->head[i] = -1;
  }

  return G;
}

void adicionaArestaSimples(Grafo *G, int origem, int destino){
  int i = G->numeroArestas++;
  G->vetorArestas[i].destino = destino;
  G->vetorArestas[i].proxima = G->head[origem];
  G->head[origem] = i;
}

void adicionaAresta(Grafo *G, int a, int b){
  adicionaArestaSimples(G, a, b);
  adicionaArestaSimples(G, b, a);
}

int main(){

  int N, E, K, D;

  scanf("%d %d %d %d", &N, &E, &K, &D);

  Grafo *grafo = inicializaGrafo(N, E);

  for (int i = 0; i < N; i++){
    int id;

    double s;
    scanf("%d %lf", &id, &s);
    grafo->vetorEstado[id] = s;
  }

  for (int i = 0; i < E; i++){
    int v1, v2;

    scanf("%d %d", &v1, &v2);
    adicionaAresta(grafo, v1, v2);
  }

  int iteracoes = difusao(grafo, K, D);

  for (int i = 0; i < N; i++){
    printf("Vertice %d: %.2f\n", i, grafo->vetorEstado[i]);
  }

  printf("Iteracoes: %d\n", iteracoes);

  return 0;
  }
