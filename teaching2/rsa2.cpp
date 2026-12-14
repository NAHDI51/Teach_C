#include<iostream>
#include<vector>
#include<string>
#include<limits.h>

using namespace std;

int gcd(int a,int b)
{
    while(b!=0)
    {
    int temp=b;
    b=a%b;
    a=temp;
    }
    return a;

}

int power(int base,int exp,int mod)
{
    int result=1;
    for(int i=0;i<exp;i++)
    {
    result=(result*base)%mod;
    }
    return result;
}

vector<int> sieve(int limit) {
  vector<int> primes;
  vector<bool> isprime(limit, true);
  
  for(int i = 2; i < limit; i++) {
    if(isprime[i]) {
      primes.push_back(i);
      for(int j = i*2; j < limit; j += i) {
        isprime[j] = false;
      }
    }
  }
  return primes;
}

int main(){
    vector<int> primes = sieve(100);
    int p=primes[rand() % primes.size()];
    int q=primes[rand() % primes.size()];
    int n=p*q;
    int phi=(p-1)*(q-1);
    int e=2;
    while(e<phi)
    {
        if(gcd(e,phi)==1)
        {
            break;
        }
        e++;
    }
  
    int d=1;
    while((d*e)%phi!=1)
    {
        d++;

    }

    int msg=4;
    int encrypted=power(msg,e,n);
    int decrypted=power(encrypted,d,n);

    cout<<"Original message"<<msg<<endl;
    cout<<"encrypted message"<<encrypted<<endl;
    cout<<"Decrypted message"<<decrypted<<endl;

}