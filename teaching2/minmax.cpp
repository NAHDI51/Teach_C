#include <iostream>
#include <vector>
using namespace std;

pair<int,int> minmax(vector<int>& a, int l, int r) {
  if(l == r) return {a[l], a[l]};
  int mid = l + (r-l) / 2;
  auto left = minmax(a, l, mid), right = minmax(a, mid+1, r);
  return {min(left.first, right.first), max(left.second, right.second)};
}

int main() {
  int n; cin >> n;
  vector<int> a(n);
  for(int i = 0; i < n; i++) cin >> a[i];
  auto ans = minmax(a, 0, a.size()-1);
  cout << ans.first << ' ' << ans.second << '\n';
}