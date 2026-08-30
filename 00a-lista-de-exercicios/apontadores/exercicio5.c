#include <stdio.h>

int* f(){
  int a;
  return &a;
}

int main(){
  f();
  return 0;
}
