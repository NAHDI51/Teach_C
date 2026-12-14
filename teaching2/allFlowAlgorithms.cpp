#include <iostream>
#include <vector>
#include <queue>
using namespace std;

#define MAX 100000000ll

class edmondKarp {

  protected:

  struct edge {
    int to, cap, flow, rev;
    edge(int to, int cap, int flow, int rev) 
      : to(to), cap(cap), flow(flow), rev(rev) {}
  };

  vector<vector<edge>> adjList;
  int n;

  public:

  edmondKarp() {}

  edmondKarp(int n) : n(n) {
    adjList.resize(n+1);
  }
  void addEdge(int u, int v, int cap) {
    adjList[u].push_back(edge(v, cap, 0, adjList[v].size()));
    adjList[v].push_back(edge(u, 0, 0, adjList[u].size()-1));
  }
  pair<bool, vector<pair<int,int>>> bfs(int s, int t) {
    queue<int> q;
    q.push(s);
    vector<pair<int,int>> par(n+1, {-1,-1});
    par[s] = {0,0};

    while(!q.empty()) {
      int u = q.front(); q.pop();

      for(int id = 0; id < adjList[u].size(); id++) {
        auto e = adjList[u][id];
        if(par[e.to] == pair<int,int>{-1,-1} && e.cap-e.flow > 0) {

          par[e.to] = {u,id};
          q.push(e.to);

          if(e.to == t) {
            return {true, par};
          }
        }
      }
    }
    if(par[t] == pair<int,int>{-1,-1}) return {false, par};
    else return {true, par};
  }
  int maxFlow(int s, int t) {
    int bestFlow = 0;
    auto curState = bfs(s, t);

    while(curState.first) {
      auto par = curState.second;
      int curNode = t;
      
      int minFlow = MAX;
      while(curNode != s) {
        auto [p,id] = par[curNode];
        minFlow = min(minFlow, adjList[p][id].cap - adjList[p][id].flow);
        curNode = p;
      }

      curNode = t; 
      while(curNode != s) {
        auto [p,id] = par[curNode];
        int revId = adjList[p][id].rev;

        adjList[p][id].flow += minFlow;
        adjList[curNode][revId].flow -= minFlow;
        
        curNode = p;
      }
      
      bestFlow += minFlow;
      curState = bfs(s, t);
    }
    return bestFlow;
  }
};

class minPathCover : public edmondKarp {
  private:
  int superSource, superSink;

  int vin(int v) {
    return v;
  }
  int vout(int v) {
    return v+n;
  }

  public:
  minPathCover(int n) {
    this->n = n+1;
    adjList.resize(2*this->n+10);
    superSource = 2*this->n+3, superSink = 2*this->n+4;

    for(int i = 1; i <= n; i++) {
      addEdge(superSource, vin(i), 1);
      addEdge(vout(i), superSink, 1);
    }
  }

  void addBipartiteEdge(int u, int v) {
    addEdge(vin(u), vout(v), 1);
  }

  int countPath() {
    return n - maxFlow(superSource, superSink);
  }
};

class maximumBipartiteMatching : public minPathCover {
  public:
  maximumBipartiteMatching(int n) : minPathCover(n) {}
  
  int getMatch() {
    return countPath() + n;
  }
};