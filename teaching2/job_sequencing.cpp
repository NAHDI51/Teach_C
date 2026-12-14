#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct task {
  int deadline, profit, id;
};

int main() {
  int n; 
  cout << "Enter the number of tasks: ";
  cin >> n;
  vector<task> tasks(n);
  for(int i = 0; i < n; i++){
    cout << "Enter profit, deadline: ";
    cin >> tasks[i].profit >> tasks[i].deadline;
    tasks[i].id = i+1;
  }
  sort(tasks.begin(), tasks.end(), [&](task& a, task& b) {
    if(a.profit == b.profit) {
      return a.deadline > b.deadline;
    }
    return a.profit > b.profit;
  });
  // auto maxDeadline = *max_element(tasks.begin(), tasks.end(), [&](task& a) {
  //   return a.deadline;
  // });
  int maxDeadline = 0;
  for(int i = 0; i < n; i++) {
    maxDeadline = max(maxDeadline, tasks[i].deadline);
  }
  vector<int> slots(maxDeadline+1, -1);

  int total = 0;
  // Try to place the items
  for(int i = 0; i < n; i++) {
    for(int j = tasks[i].deadline; j >= 1; j--) {
      if(slots[j] == -1) {
        slots[j] = tasks[i].id;
        total += tasks[i].profit;
        break;
      }
    }
  }
  for(int i = 1; i <= maxDeadline; i++) {
    if(slots[i] != -1) {
      int cur = slots[i]-1;
      cout << "Job no " << tasks[cur].id << ' ' << "At position " << i << 
            ' ' << "With profit " << tasks[cur].profit << '\n';
    }
  }
  cout << "Total cost : " << total << '\n';
}