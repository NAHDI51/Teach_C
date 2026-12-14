#include <bits/stdc++.h>
using namespace std;

#define MAX 1000000000ll

const long double EPS = 1e-9;
#define PI acos(-1.0)

template <typename T>
class Point {
  typedef Point P;
  private:
    T x, y;
  public:
  Point(T x, T y) : x(x), y(y) {}
  P operator-(P p) { return P(x-p.x, y-p.y); }
  P operator+(P p) { return P(x+p.x, y+p.y); }
  P operator*(T scalar) {
    return P(x*scalar, y*scalar);
  }
  bool operator==(P p) { return tie(x,y) == tie(p.x,p.y); }
  bool operator!=(P p) { return tie(x,y) != tie(p.x,p.y); }
  bool operator<(P p) { return tie(x,y) < tie(p.x, p.y); }
  bool operator>(P p) { return tie(x,y) > tie(p.x,p.y); }


  T dist2() {
    return x*x+y*y;
  }
  T dist2(P p) {
    return (*this-p).dist2();
  }
  // in [0, 2*PI]
  long double angle() {
    long double ans = atan2(y, x);
    if(ans < 1e-9) ans += 2.00*PI;
    return ans;
  }
  T dot(P p) {
    return x*p.x + y*p.y;
  }
  T cross(P p) {
    return x*p.y - y*p.x;
  }
  // -1 = lower, 1 = higher, 0 = collinear
  int orientation(P p) {
    auto c = cross(p); 
    if(c < 0) return -1;
    else if(c == 0) return 0;
    else return 1;
  }
};

template<typename T>
vector<Point<T>> convexHull(vector<Point<T>> pts) {
  Point<T> cur = pts[0];
  for(auto x : pts) {
    if(cur > x) cur = x;
  }

  sort(pts.begin(), pts.end(), [&](Point<T>& a, Point<T>& b) {
    if(abs((a-cur).angle() - (b-cur).angle()) < 1E-9) {
      return (a-cur).dist2() < (b-cur).dist2();
    }
    return (a-cur).angle() < (b-cur).angle();
  }); 

  vector<Point<T>> stk;
  stk.push_back(pts[0]);

  for(int i = 1; i < pts.size(); i++) {
    while(stk.size() >= 2 && (stk[stk.size()-1]-stk[stk.size()-2]).orientation(stk[stk.size()-1]-pts[i]) <= EPS) {
      stk.pop_back();
    }
    stk.push_back(pts[i]);
  }
  return stk;
};

int main() {

}