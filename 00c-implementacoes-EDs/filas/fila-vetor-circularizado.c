#include <stdio.h>
#include <stdlib.h>

typedef struct queue{
  float *data;
  long first;
  long size;
  long cap;
}

queue* startQueue(long capacity, long factor){
  queue *fila = malloc(sizeof(queue));
  if (fila == NULL){
    return NULL;
  }

  fila->cap = capacity;
  fila->mincap = capacity;
  fila->size = 0;
  

  fila->data
}


int main(){
  queue fila;
  
  return 0;
}
