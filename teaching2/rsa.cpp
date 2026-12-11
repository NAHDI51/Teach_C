#include <iostream>
#include <vector>
#include <stdlib.h>
#include <time.h>
using namespace std;

#define MAX_RANGE 10000

using ll = long long;

int extended_gcd(int a, int b, int& x, int& y) {
  if (b == 0) {
    x = 1; y = 0;
    return a;
  }
  int x1, y1;
  int g = extended_gcd(b, a % b, x1, y1);
  x = y1;
  y = x1 - (a / b) * y1;
  return g;
}

ll binary_exp(ll n, ll k, ll mod) {
  ll ans = 1;
  n %= mod;
  while(k) {
    if(k&1) ans = (ans*n) % mod;
    n = (n*n) % mod;
    k >>= 1;
  }
  return ans;
}

vector<int> sieve(int range) {
  vector<int> primes;
  vector<bool> isprime(range, true);
  for(int i = 2; i < range; i++) {
    if(isprime[i]) {
      primes.push_back(i);
      for(ll j = i*i; j < range; j += i) {
        isprime[j] = false;
      }
    }
  }
  return primes;
}

int encrypt(int msg, int e, int n) {
  return binary_exp(msg, e, n);
}

int decrypt(int enc, int d, int n) {
  return binary_exp(enc, d, n);
}

int main() {
  vector<int> primes = sieve(MAX_RANGE);
  srand(time(NULL));
  int p = primes[rand()%primes.size()];
  int q = primes[rand()%primes.size()];

  int n = (p)*(q);
  int phi = (p-1)*(q-1);
  
  int e;
  for(int i = 2; i < phi; i++) {
    int p, q; 
    if(extended_gcd(i, phi, p, q) == 1) {
      e = i;
      break;
    }
  }
  cout << "Reached here.\n";
  int d, k;
  extended_gcd(e, phi, d, k);
  d = (d+n) % n;

  // cout << e << ' ' << d << ' ' << p << ' ' << q << ' ' << n << '\n';

  int message = 1505;
  int enc = encrypt(message, e, n);
  int dec = decrypt(enc, d, n);

  cout << "Message: " << message << '\n';
  cout << "Encruption: " << enc << '\n';
  cout << "Decryption: " << dec << '\n';
}