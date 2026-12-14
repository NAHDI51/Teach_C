#include <stdio.h>
#include <stdlib.h>

// WARNING: DO NOT TRY THIS AT HOME
void create_memory() {
  int* c = (int*) malloc(10*sizeof(int)); // 10 sized array
  c[0] = 1;
  printf("current address of c: %p\n", c);
  // if you must try, free the pointer
  free(c);
}

int main() {
  for(int i = 0; i < 10; i++) {
    create_memory();
  }
}