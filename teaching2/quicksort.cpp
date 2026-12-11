#include <iostream>
#include <vector>
using namespace std;

int partition(vector<int>& a, int l, int r, int pivotIndex) {
  int pivot = a[pivotIndex];
  swap(a[r], a[pivotIndex]);

  int j = l-1;
  for(int i = l; i <= r; i++) {
    if(a[i] < pivot) 
      swap(a[i], a[++j]);
  }
  swap(a[r], a[j+1]);
  return j+1;
}

void quicksort(vector<int>& a, int l, int r) {
  if(l < r) {
    int pivotIndex = l + (r-l) / 2;
    int ind = partition(a, l, r, pivotIndex);
    quicksort(a, l, ind-1), quicksort(a, ind+1, r);
  }
}

int main() {
  vector<int> a = {2,7,5,11,9,6,4,12};
  quicksort(a, 0, a.size()-1);
  for(auto x : a) cout << x << ' ';
  cout << '\n';
}