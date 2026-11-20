#include <stdio.h>
#include <stdlib.h>

#define MAX_VERTICES 102
#define MAX_ARESTAS 202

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

Grafo * inicializaGrafo(int numeroVertices){
  Grafo *G = (Grafo*) malloc(sizeof(Grafo));
  G->numeroVertices = numeroVertices;
  G->numeroArestas = 0;
  
  G->vetorEstado = (double*) malloc((size_t) numeroVertices * sizeof(double));
  G->head = (int*) malloc((size_t) numeroVertices * sizeof(int));
  G->vetorArestas = (Aresta*) malloc(MAX_ARESTAS * sizeof(Aresta));

  for (int i = 0; i < numeroVertices; i++){
    G->head[i] = -1;
  }

  return G;
}

void adicionaArestaSimples(Grafo *G, int origem, int destino){
  if (G->numeroArestas >= MAX_ARESTAS) return;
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

  Grafo *grafo = inicializaGrafo(N);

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

  return 0;
}
