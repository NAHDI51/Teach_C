#include <iostream>
#include <queue>
#include <vector>
#include <limits.h>
using namespace std;

// pair < dist, par >
pair< vector<int>, vector<int> > dijkstra(int src, int n, vector< vector< pair<int,int> > >& adj) {
  vector<int> dist(n+1, INT_MAX), par(n+1, -1);
  vector<bool> visited(n+1, false);

  // initialize the value of src,
  dist[src] = 0, par[src] = -1;

  priority_queue< pair<int,int>, vector< pair<int,int> >, greater< pair<int,int> >> pq;
  pq.push({dist[src], src});

  while(!pq.empty()) {
    // int u = pq.top().second, w = pq.top().first;
    auto [w,u] = pq.top();
    pq.pop();

    if(visited[u]) continue;
    visited[u] = true;

    for(auto [v,w] : adj[u]) {
      int newDist = dist[u] + w;
      if(newDist < dist[v] && !visited[v])  {
        dist[v] = newDist;
        par[v] = u;
        pq.push({dist[v], v});
      }
    }
  }
  return {dist, par};
}

void prim(int src, int n, vector<vector<pair<int,int>>>& adj) {
  vector<int> key(n+1, INT_MAX), par(n+1, -1);
  vector<bool> visited(n+1, false);

  key[src] = 0;
  priority_queue< pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
  pq.push({key[src], src});

  while(!pq.empty()) {
    auto [w,u] = pq.top();
    pq.pop();

    if(visited[u]) continue;
    visited[u] = true;

    for(auto [v, w] : adj[u]) {
      if(/* key[u] + */ w < key[v] && !visited[v]) {
        key[v] = w;
        par[v] = u;
        pq.push({key[v], v});
      }
    }
  }
  // print the edges
  cout << "Edges in the MST: \n";
  for(int i = 1; i <= n; i++) {
    if(par[i] != -1) {
      cout << par[i] << ' ' << i << ' ' << key[i] << '\n';
    }
  }
  return;
}

int main() {
  // building adjacency list
  // int n = 4, m = 5;
  int n, m;
  cout << "Enter vertex and edge count: ";
  cin >> n >> m;
  vector< vector< pair<int,int> > > adj(n+1);
  // 4 -> 0 1 2 3 (4)!
  for(int i = 0; i < m; i++) {
    int u, v, w; cin >> u >> v >> w;
    // Directed graph
    adj[u].push_back({v, w});
    // Undirected graph
    adj[v].push_back({u, w});
  }
  prim(1, n, adj);
  auto [dist, par] = dijkstra(1,n,adj);
  for(int i = 1; i <= n; i++) {
    cout << i << ' ' << dist[i] << ' ' << par[i] << '\n';
  }
}