#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct package {
  double weight, profit;
  int id;
};

int main() {
  int n; 
  cout << "Enter the number of elements: ";
  cin >> n;
  vector<package> vp(n);
  for(int i = 1; i <= n; i++) {
    cout << "Enter element " << i << ": ";
    cin >> vp[i-1].profit >> vp[i-1].weight;
    vp[i-1].id = i;
  }
  auto compare = [&](package& a, package& b) -> bool {
    return (a.profit/a.weight) > (b.profit/b.weight);
  };
  sort(vp.begin(), vp.end(), compare);
  // sort(vp.begin(), vp.end(), [&](package& a, package& b) {
  //   return (a.profit/a.weight) > (b.profit/b.weight); 
  // });
  cout << "Enter total weight: ";
  int W; cin >> W;

  double total = 0;
  for(int i = 0; i < n; i++) {
    if(vp[i].weight <= W) {
      total += vp[i].profit;
      W -= vp[i].weight;

      cout << "Taken item no " << vp[i].id << ' ' << 
              "With weight " << vp[i].weight << ' ' <<
              "With profit " << vp[i].profit << '\n';
    } else {
      double takenWeight = (double) W/vp[i].weight;
      double takenProfit = takenWeight * vp[i].profit;
      total += takenProfit;
      W = 0;

      cout << "Taken item no " << vp[i].id << ' ' << 
              "With weight " << takenWeight << ' ' <<
              "With profit " << takenProfit << '\n';
    }
    if(W == 0) break;
  }
  cout << "Total profit: " << total << '\n';

}