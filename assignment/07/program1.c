#include <stdio.h>

/*
  @brief: Returns the number of steps required to reach
  1 in Collatz Conjecture.

  @parameter: int number: the number on which we will do the operation

  @return: int: The number of steps required
*/
int collatzConjecture(int number) {
    int stepCount = 0;

    while(number > 1) {
      // The number is odd
      if(number%2 == 1) number = (number*3) + 1;
      // The number is even
      else number = number / 2;

      stepCount++;
    }
    return stepCount;
}

int main(int argc, char** argv) {

} 