#include <stdio.h>

int main() {
  int a = 1, b = 1;

  // short citcuit: checking the first argument BEING FALSE is enough.
  if(a == 2 && b == 1) {  

  }
  // short circuit: checking the first argument BEING TRUE is enough.
  if(a == 1 || b == 1) {

  }

  //scope, block

  for(int i = 1; i < 10; i++) {
    int c = 5;  // scope of c: this block
    printf("%d\n", c);

    for(int j = 1; j < 10; j++) {
      printf("%d\n", c);
    }
  }
  // printf("%d\n", c); // block er baire
}