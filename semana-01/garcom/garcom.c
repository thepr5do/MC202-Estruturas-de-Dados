#include <stdio.h>


int main(){
  int n; // Recebe número de bandejas que o garçom tentou entregar
  scanf("%d", &n);

  int coposQuebrados = 0;

  for (int i = 0; i < n; i++){
    int latas;
    int copos;

    scanf("%d %d", &latas, &copos);

    if (latas > copos){
      coposQuebrados += copos;
    }
  }

  printf("%d\n", coposQuebrados);


  return 0;
}

