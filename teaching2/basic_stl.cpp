#include <iostream> // cin/cout
#include <vector>   
#include <utility>  // for pair<int,int>
#include <string>  
#include <queue>    // For priority queue
#include <algorithm>  // For algorithms like sort, shuffle, reverse
#include <set>  
using namespace std;

struct edge {
  int u, v, w;  // from, to, weight
};

int main() {
  pair<int,int> p;
  p.first = 10, p.second = 15;
  cout << p.first << ' ' << p.second << '\n';
  
  // vector<int> a(10);
  vector<int> a;
  for(int i = 0; i < a.size(); i++) {
    // cin >> a[i];
    int c; cin >> c;
    a.push_back(c);
  }
  // ascending
  // descending
  sort(a.begin(), a.end(), greater<int>{});

  // vector<pair<int,int>> ap(5);
  // for(int i = 0; i < 5; i++) {
  //   cin >> ap[i].first >> ap[i].second;
  // }
  // for(int i = 0; i < 5; i++) {
  //   cout << ap[i].first << ' ' << ap[i].second << '\n';
  // }
  // sort(ap.begin(), ap.end());

  // vector<edge> edges(5);
  // for(int i = 0; i < 5; i++) {
  //   int u, v, w; cin >> u >> v >> w;
  //   edges[i].u = u, edges[i].v = v, edges[i].w = w;
  // }
  // auto compare = [&] (edge e1, edge e2) -> bool {
  //   // Sort by ascending
  //   return e1.w < e2.w;
  //   // sort by increasing
  //   // return e1.w > e2.w;
  // };
  // sort(edges.begin(), edges.end(), compare);
  // for(auto e : edges) {
  //   cout << e.u << ' ' << e.v << ' ' << e.w << '\n';
  // }
  set<int, greater<int>> st;
  // st.insert(5); st.insert(3), st.insert(8);
  // for(auto x : st) {
  //   cout << x << ' ';
  // }
  // cout << '\n';

  // priority_queue<int, vector<int>, greater<int>> pq;
  // dijkstra & prim
  priority_queue< pair<int,int>, 
                  vector< pair<int,int> >, 
                  greater< pair<int,int> > > pq;

}