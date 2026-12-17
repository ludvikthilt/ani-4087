#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <vector>

struct Point {
  long long x = 0;
  long long z = 0;
};

struct Wall {
  Point a;
  Point b;
};

static long long orientation(Point p, Point q, Point r) {
  const long long cross = (q.x - p.x) * (r.z - p.z) - (q.z - p.z) * (r.x - p.x);
  return cross > 0 ? 1 : (cross < 0 ? -1 : 0);
}

static bool onSegment(Point p, Point q, Point r) {
  return std::min(p.x, r.x) <= q.x && q.x <= std::max(p.x, r.x) &&
         std::min(p.z, r.z) <= q.z && q.z <= std::max(p.z, r.z);
}

// Vrai si les segments [p1 p2] et [q1 q2] se coupent ou se touchent.
static bool intersects(Point p1, Point p2, Point q1, Point q2) {
  const long long o1 = orientation(p1, p2, q1);
  const long long o2 = orientation(p1, p2, q2);
  const long long o3 = orientation(q1, q2, p1);
  const long long o4 = orientation(q1, q2, p2);
  if (o1 != o2 && o3 != o4) {
    return true;
  }
  return (o1 == 0 && onSegment(p1, q1, p2)) ||
         (o2 == 0 && onSegment(p1, q2, p2)) ||
         (o3 == 0 && onSegment(q1, p1, q2)) ||
         (o4 == 0 && onSegment(q1, p2, q2));
}

static bool blocked(Point listener, Point target, const std::vector<Wall> &walls) {
  for (const Wall &wall : walls) {
    if (intersects(listener, target, wall.a, wall.b)) {
      return true;
    }
  }
  return false;
}

int main() {
  long long e = 0;
  Point source;
  int w = 0;
  std::cin >> e >> source.x >> source.z >> w;
  std::vector<Wall> walls(w > 0 ? w : 0);
  for (Wall &wall : walls) {
    std::cin >> wall.a.x >> wall.a.z >> wall.b.x >> wall.b.z;
  }
  const Point targets[3] = {source,
                            {source.x + e, source.z},
                            {source.x, source.z + e}};
  int n = 0;
  std::cin >> n;
  long long previousOne = 0, previousThree = 0, jumpOne = 0, jumpThree = 0;
  for (int i = 1; i <= n; ++i) {
    Point listener;
    std::cin >> listener.x >> listener.z;
    const long long b1 = blocked(listener, targets[0], walls) ? 1 : 0;
    long long b3 = b1;
    for (int ray = 1; ray < 3; ++ray) {
      if (blocked(listener, targets[ray], walls)) {
        ++b3;
      }
    }
    const long long v1 = 1000 - 700 * b1;
    const long long c1 = 1000 - 900 * b1;
    const long long v3 = std::llround(1000.0 - 700.0 * b3 / 3.0);
    const long long c3 = 1000 - 300 * b3;
    if (i > 1) {
      jumpOne = std::max(jumpOne, std::llabs(v1 - previousOne));
      jumpThree = std::max(jumpThree, std::llabs(v3 - previousThree));
    }
    previousOne = v1;
    previousThree = v3;
    std::cout << i << " UN " << b1 << ' ' << v1 << ' ' << c1 << " TROIS " << b3
              << ' ' << v3 << ' ' << c3 << '\n';
  }
  std::cout << "SAUT_MAX UN " << jumpOne << " TROIS " << jumpThree << '\n';
}
