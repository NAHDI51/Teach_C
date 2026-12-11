template <class T>
int sgn(T x) {
  return (x > 0) - (x < 0);
  // return (x > EPS) - (x < -EPS); // for float
}
template <class T>
struct Point {
  typedef Point P;
  T x, y;
  explicit Point(T x = 0, T y = 0) : x(x), y(y) {}
  bool operator<(P p) const { return tie(x, y) < tie(p.x, p.y); }
  bool operator==(P p) const { return tie(x, y) == tie(p.x, p.y); } // Use feq for float
  P operator+(P p) const { return P(x + p.x, y + p.y); }
  P operator-(P p) const { return P(x - p.x, y - p.y); }
  P operator*(T d) const { return P(x * d, y * d); }
  P operator/(T d) const { return P(x / d, y / d); }
  T dot(P p) const { return x * p.x + y * p.y; }
  T cross(P p) const { return x * p.y - y * p.x; }
  T cross(P a, P b) const { return (a - *this).cross(b - *this); }
  T dist2() const { return x * x + y * y; }
  T dist2(P p) const { return (*this - p).dist2(); }
  long double dist() const { return sqrt((long double)dist2()); }
  long double dist(P p) const { return (*this - p).dist(); }
  // angle to x-axis in interval [-pi, pi]
  long double angle() const { return atan2(y, x); }
  // Directed angle from vector 'this' to vector 'p' in interval [-pi, pi]
  long double angle(P p) const {
    return atan2((long double)this->cross(p), (long double)this->dot(p));
  }
  P unit() const { return *this / dist(); }  // makes dist()=1
  P perp() const { return P(-y, x); }        // rotates +90 degrees
  P normal() const { return perp().unit(); }
  // returns point rotated 'a' radians ccw around the origin
  P rotate(long double a) const {
    return P(x * cos(a) - y * sin(a), x * sin(a) + y * cos(a));
  }
  // Project point 'p' onto the line formed by vector 'this' originating from origin
  P project(P p) const { return *this * ((long double)this->dot(p) / dist2()); }
  // Returns the signed length of the projection of vector 'p' onto vector 'this'
  long double scalar_project(P p) const { return (long double)this->dot(p) / dist(); }
  // Reflect point 'p' across the line formed by vector 'this' originating from origin
  P reflect(P p) const { return project(p) * 2 - p; }
  friend ostream& operator<<(ostream& os, P p) {
    return os << "(" << p.x << "," << p.y << ")";
  }
};
 
using PT = Point<ll>;
 
struct ImplicitTreap {
  struct Node {
    int l = -1, r = -1, sz = 1, priority;
    PT pt;
    long long cross_sum = 0;
    PT first_pt, last_pt;
  };
 
  vector<Node> tree;
  vector<int> avail; // Free-list for recycling pruned nodes
  mt19937 rnd{1337};
 
  int getSize(int t) const { return t == -1 ? 0 : tree[t].sz; }
 
  void pull(int t) {
    if (t == -1) return;
    auto& n = tree[t];
    n.sz = 1 + getSize(n.l) + getSize(n.r);
    n.first_pt = (n.l != -1) ? tree[n.l].first_pt : n.pt;
    n.last_pt  = (n.r != -1) ? tree[n.r].last_pt  : n.pt;
    n.cross_sum = (n.l != -1 ? tree[n.l].cross_sum + tree[n.l].last_pt.cross(n.pt) : 0) +
                  (n.r != -1 ? tree[n.r].cross_sum + n.pt.cross(tree[n.r].first_pt) : 0);
  }
 
  int newNode(PT p) {
    int id;
    if (!avail.empty()) {
      id = avail.back(); avail.pop_back();
      tree[id] = {-1, -1, 1, (int)rnd(), p, 0, p, p};
    } else {
      id = tree.size();
      tree.push_back({-1, -1, 1, (int)rnd(), p, 0, p, p});
    }
    return id;
  }
 
  // Deletes pruned subtrees and reclaims their memory
  void clear(int t) {
    if (t == -1) return;
    clear(tree[t].l);
    clear(tree[t].r);
    avail.push_back(t);
  }
 
  pair<int, int> split(int t, int k) {
    if (t == -1) return {-1, -1};
    if (getSize(tree[t].l) >= k) {
      auto r = split(tree[t].l, k);
      tree[t].l = r.second; pull(t);
      return {r.first, t};
    }
    auto r = split(tree[t].r, k - getSize(tree[t].l) - 1);
    tree[t].r = r.first; pull(t);
    return {t, r.second};
  }
 
  int merge(int a, int b) {
    if (a == -1 || b == -1) return a == -1 ? b : a;
    if (tree[a].priority > tree[b].priority) {
      tree[a].r = merge(tree[a].r, b); pull(a);
      return a;
    }
    tree[b].l = merge(a, tree[b].l); pull(b);
    return b;
  }
};
 
struct UpperHull {
  ImplicitTreap T;
  int rt = -1;
 
  PT kth(int t, int k) const {
    while (t != -1) {
      int lsz = T.getSize(T.tree[t].l);
      if (k < lsz) t = T.tree[t].l;
      else if (k == lsz) return T.tree[t].pt;
      else { k -= lsz + 1; t = T.tree[t].r; }
    }
    return {};
  }
 
  int pos(int t, long long x) const {
    int l = 0, r = T.getSize(t) - 1, ans = r + 1;
    while (l <= r) {
      int m = (l + r) / 2;
      if (kth(t, m).x >= x) { ans = m; r = m - 1; }
      else l = m + 1;
    }
    return ans;
  }
 
  void ins(PT p) {
    if (rt == -1) { rt = T.newNode(p); return; }
    auto [L, R] = T.split(rt, pos(rt, p.x));
 
    // 1. Same-x check
    if (T.getSize(R) && kth(R, 0).x == p.x) {
      if (p.y <= kth(R, 0).y) { rt = T.merge(L, R); return; }
      auto [rem, rest] = T.split(R, 1);
      T.clear(rem);
      R = rest;
    }
 
    // 2. Redundancy check
    if (T.getSize(L) && T.getSize(R) && kth(L, T.getSize(L) - 1).cross(p, kth(R, 0)) >= 0) {
      rt = T.merge(L, R); return;
    }
 
    // 3. Right Pruning
    if (T.getSize(R)) {
      int l = 0, r = T.getSize(R) - 1, kt = r;
      while (l <= r) {
        int m = (l + r) / 2;
        if (m == T.getSize(R) - 1 || p.cross(kth(R, m), kth(R, m + 1)) <= 0) { kt = m; r = m - 1; }
        else l = m + 1;
      }
      auto [discard, keep] = T.split(R, kt);
      T.clear(discard);
      R = keep;
    }
 
    // 4. Left Pruning
    if (T.getSize(L)) {
      int l = 0, r = T.getSize(L) - 1, kt = 0;
      while (l <= r) {
        int m = (l + r) / 2;
        if (m == 0 || kth(L, m - 1).cross(kth(L, m), p) <= 0) { kt = m; l = m + 1; }
        else r = m - 1;
      }
      auto [keep, discard] = T.split(L, kt + 1);
      T.clear(discard);
      L = keep;
    }
 
    rt = T.merge(T.merge(L, T.newNode(p)), R);
  }
};
 
struct DynamicHull {
  UpperHull uhull, lhull;
 
  void insert(PT p) {
    uhull.ins(p);
    lhull.ins(PT(-p.x, -p.y)); 
  }
 
  long long area() const {
    int u = uhull.T.getSize(uhull.rt), l = lhull.T.getSize(lhull.rt);
    if (u == 0 || l == 0) return 0;
    PT ur = uhull.kth(uhull.rt, u - 1), ul = uhull.kth(uhull.rt, 0);
    PT lf = lhull.kth(lhull.rt, 0), ll = lhull.kth(lhull.rt, l - 1);
    PT lr(-lf.x, -lf.y), ll_orig(-ll.x, -ll.y);
 
    return abs(uhull.T.tree[uhull.rt].cross_sum + lhull.T.tree[lhull.rt].cross_sum + ur.cross(lr) + ll_orig.cross(ul));
  }
};