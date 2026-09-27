#include <stdlib.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

#include "dequef.h"


/**
   Create an empty deque of floats.

   capacity is both the initial and minimum capacity.
   factor is the resizing factor, larger than 1.0.

   On success it returns the address of a new dequef.
   On failure it returns NULL.
**/
dequef* df_alloc(long capacity, double factor) { // create
  dequef *deque = malloc(sizeof(dequef));

  if (deque == NULL){
    return NULL;
  }

  deque->cap = capacity;
  deque->mincap = capacity;
  deque->size = 0;

  deque->factor = factor;

  deque->data = malloc(capacity*sizeof(float));

  if (deque->data == NULL){
    free(deque);
    return NULL;
  }

  deque->first = 0;

  return deque;
}

/**
  Release a dequef and its data.
**/
void df_free(dequef* D) {
  if (D == NULL){
    return;
  }
  else {
    free(D->data);
    free(D);
  }
}

/**
   The size of the deque.
**/
long df_size(dequef* D) {
  return D->size;
}

static int redimensionaDeque(dequef *D, int aumenta){
  long newCap;

  if (aumenta){
    newCap = D->cap * D->factor;

    if (newCap <= D->cap){
      newCap = D->cap + 1;
    }
  }
  else {
    newCap = D->cap / D->factor;

    if (newCap < D->mincap){
      newCap = D->mincap;
    }
  }

  float *newData = (float *) malloc(newCap*sizeof(float));

  if (newData == NULL){
    return 0;
  }

  long i;
  for (long k = 0; k < D->size; k++){
    i = (k + D->first)% D->cap;
    newData[k] = D->data[i];
  }

  free(D->data);

  D->data = newData;
  D->first = 0;
  D->cap = newCap;

  return 1;
}

/**
   Add x to the end of D.

   If the array is full, it first tries to increase the array size to
   capacity*factor.

   On success it returns 1.
   If attempting to resize the array fails then it returns 0 and D remains unchanged.
**/
int df_push(dequef* D, float x) {
  if (D->size == D->cap){ // Array está cheio
    int sucesso = redimensionaDeque(D, 1);
    if(!sucesso){
      return 0;
    }
  }

  long i;
  i = (D->size + D->first) % D->cap;
  D->data[i] = x;
  D->size++;

  return 1;
}


/**
   Remove a float from the end of D and return it.

   If the deque has capacity/(factor^2) it tries to reduce the array size to
   capacity/factor.  If capacity/factor is smaller than the minimum capacity,
   the minimum capacity is used instead.  If it is not possible to resize, then
   the array size remains unchanged.

   It returns the float removed from D.
   What happens if D is empty before the call?
**/
float df_pop(dequef* D) {
  // Caso D seja vazio, retorna-se 0.0
  if (D->size == 0){
    return 0.0;
  }

  double factorSquared = pow(D->factor, 2);
  if (D->size == (D->cap/factorSquared)){ // Array precisa diminuir
    int sucesso = redimensionaDeque(D, 0);
    if(!sucesso){
      return 0;
    }
  }

  long i;
  i = (D->size - 1 + D->first) % D->cap; // Último elemento

  float valorRetornado = D->data[i];

  D->size--;

  return valorRetornado;
}

/**
   Add x to the beginning of D.

   If the array is full, it first tries to increase the array size to
   capacity*factor.

   On success it returns 1.
   If attempting to resize the array fails then it returns 0 and D remains unchanged.
**/
int df_inject(dequef* D, float x) {
  if (D->size == D->cap){ // Array está cheio
    int sucesso = redimensionaDeque(D, 1);
    if(!sucesso){
      return 0;
    }
  }

  long newFirst = (D->first - 1 + D->cap) % D->cap;

  D->data[newFirst] = x;
  D->size++;
  D->first = newFirst;
  return 1;
}

/**
   Remove a float from the beginning of D and return it.

   If the deque has capacity/(factor^2) elements, this function tries to reduce
   the array size to capacity/factor.  If capacity/factor is smaller than the
   minimum capacity, the minimum capacity is used instead.

   If it is not possible to resize, then the array size remains unchanged.

   It returns the float removed from D.
   What happens if D is empty before the call?
**/
float df_eject(dequef* D) {
  // Caso D seja vazio, retorna-se 0.0
  if (D->size == 0){
    return 0.0;
  }

  double factorSquared = pow(D->factor, 2);
  if (D->size == (D->cap/factorSquared)){ // Array precisa diminuir
    int sucesso = redimensionaDeque(D, 0);
    if(!sucesso){
      return 0;
    }
  }

  long newFirst = (D->first + 1 + D->cap) % D->cap; // Primeiro Elemento

  float valorRetornado = D->data[D->first];

  D->first = newFirst;

  D->size--;

  return valorRetornado;
}



/**
   Return D[i].

   If i is not in [0,|D|-1]] what happens then?
**/
float df_get(dequef* D, long i) { // get
  long iPhysical = (i + D->first) % D->cap;

  return D->data[iPhysical];
}



/**
   Set D[i] to x.

   If i is not in [0,|D|-1]] what happens then?
**/
void df_set(dequef* D, long i, float x) { // set
  long iPhysical = (i + D->first) % D->cap;

  D->data[iPhysical] = x;
}



/**
   Print the elements of D in a single line.
**/
void df_print(dequef* D) { // print
  printf("deque (%ld): ", D->size);

  if (D->size > 0){
    long i;
    for (long k = 0; k < D->size; k++){
      i = (k + D->first)% D->cap;
      printf("%.1f ", D->data[i]);
    }
  }

  printf("\n");
}
