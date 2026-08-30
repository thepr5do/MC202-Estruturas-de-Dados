#include <stdio.h>


int main(){
  int n = -1;
  int numeroTestes = 1;

  int j = 0;
  int z = 0;
  int diferenca = 0;


  while (n != 0){
    scanf("%d", &n);

    if (n != 0){
      j = 0;
      z = 0;

      printf("Teste %d\n", numeroTestes);

      for (int i = 0; i < n; i++){
        int _auxj;
        int _auxz;
        scanf("%d %d", &_auxj, &_auxz);

        j += _auxj;
        z += _auxz;
        diferenca = j - z;
        printf("%d\n", diferenca);
      }

      diferenca = 0;

      printf("\n");

      numeroTestes += 1;
    }


  }

  return 0;
}
