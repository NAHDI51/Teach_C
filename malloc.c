#include <stdio.h>
#include <stdlib.h>

struct st {
  int num, class;
};

// inconvenient
// int add(int a, int b) {
//   return a+b;
// }

// double add(double a, double b) {
//   return a + b;
// }

// float add(float a, float b) {
//   return a + b;
// }

void memory_leak() {
  int* arr = (int*) malloc(100*sizeof(int));
  // !!! NOT FREED
  // free(arr);
  return;
}

int main() {
  // GB OF RAM
  for(int i = 0; i < 10000000000000000; i++) {
    memory_leak();
  }
  // (int) 45.6;
  // sizeof(int) -> 4
  int* arr = (int*) malloc(40); //typecast void* to int*
  // int* arr = (int*) malloc(10 * sizeof(int));
  double* arrDouble = (double*) malloc(40);
  // double* arrDouble = (double*) malloc(10*sizeof(double));
  struct st* arrSt = (struct st*) malloc(40);

  int size;
  scanf("%d", &size);
  // int a[10];  // gets stored in STACK
  int* a = (int*) malloc(size*sizeof(int)); // gets stored in HEAP

  // free the memory
  free(a);
}