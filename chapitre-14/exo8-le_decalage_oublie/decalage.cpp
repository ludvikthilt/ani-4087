#include <cmath>
#include <iostream>

struct Heard {
  long long dist = 0;
  const char *side = "AXE";
};

static long long integerSqrt(long long value) {
  long long root = static_cast<long long>(std::sqrt(static_cast<double>(value)));
  while (root > 0 && root * root > value) {
    --root;
  }
  while ((root + 1) * (root + 1) <= value) {
    ++root;
  }
  return root;
}

static Heard listen(long long lx, long long lz, long long sx, long long sz,
                    int k) {
  const long long rights[4][2] = {{1, 0}, {0, -1}, {-1, 0}, {0, 1}};
  const long long vx = sx - lx, vz = sz - lz;
  Heard heard;
  heard.dist = integerSqrt(vx * vx + vz * vz);
  const long long r = vx * rights[k][0] + vz * rights[k][1];
  if (r > 0) {
    heard.side = "DROITE";
  } else if (r < 0) {
    heard.side = "GAUCHE";
  }
  return heard;
}

int main() {
  long long sx = 0, sz = 0;
  int n = 0;
  std::cin >> sx >> sz >> n;
  long long ox = 0, oz = 0, maxGap = 0;
  for (int t = 1; t <= n; ++t) {
    long long hx = 0, hz = 0, yaw = 0, mx = 0, mz = 0;
    std::cin >> hx >> hz >> yaw >> mx >> mz;
    ox += mx;
    oz += mz;
    const int k = static_cast<int>(((yaw % 4) + 4) % 4);
    const Heard with = listen(hx + ox, hz + oz, sx, sz, k);
    const Heard without = listen(hx, hz, sx, sz, k);
    const long long gap = with.dist > without.dist ? with.dist - without.dist
                                                   : without.dist - with.dist;
    if (gap > maxGap) {
      maxGap = gap;
    }
    std::cout << t << " AVEC " << with.dist << ' ' << with.side << " SANS "
              << without.dist << ' ' << without.side << '\n';
  }
  std::cout << "ECART_MAX " << maxGap << '\n';
}
