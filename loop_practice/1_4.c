#include <stdio.h>

/*
  @brief checks if the number if a prime of not
  @returns
  0 if not-prime
  1 if prime
*/
int isPrime(int number) {

}
/*
  Prime factorization methods
  1. Brute force-method => current approach => 1 sec => 10^5
  2. Square-Root prime factorization (***) // FASTER // => 10^9
  3. Pollard-Rho Integer factorization (*****) // FASTEST //  => 10^38
*/

/*
  Is Prime
  1. Brute Force Method => current approach => 1 sec => 10^9
  2. Square-Root method => 1 sec => 10^18
  3. Miller-Rabin Primality Test => 1 sec => (2^1000000000)
*/

int main() {
  // gcd(a,b)

  // Eucledian's algorithm: Number theory
   gcd(a,b) = gcd(b, a%b);

   // prime factorization
   // Prime -> p is said to be prime if it's not divisible by any number
   // except for 1 and p.
   12 = (3*4) => (2*2)*3;

   6 => 6/6 = 1, 6/1 = 6
   // hint: loop
   7 => 7/7 = 1, 7/1 = 7
  //  7/2.3.4.5.6 => [2..6] => not divible 
  int prime = 1;
  for(int i = 2; i <= 6; i++) {
    if(number%i == 0) {
      // non-prime number
      prime = 0;
    }
  }
  if(prime == 1) // print prime
  else // print non-prime

  
}