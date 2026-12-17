#include <cmath>
#include <cstdio>
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

int main() {
  const double pi = 3.14159265358979323846;
  long long hx = 0, hy = 0, hz = 0, sx = 0, sy = 0, sz = 0;
  std::string mode;
  int n = 0;
  std::cin >> hx >> hy >> hz >> sx >> sy >> sz >> mode >> n;
  std::vector<long long> yaws(n > 0 ? n : 0);
  for (long long &yaw : yaws) {
    std::cin >> yaw;
  }
  const double vx = (sx - hx) / 100.0;
  const double vy = (sy - hy) / 100.0;
  const double vz = (sz - hz) / 100.0;
  const double dist = std::sqrt(vx * vx + vy * vy + vz * vz);
  const bool same = sx == hx && sy == hy && sz == hz;
  const double att = dist > 1.0 ? 1.0 / dist : 1.0;
  std::set<std::pair<long long, long long>> pairs;
  for (std::size_t i = 0; i < yaws.size(); ++i) {
    const long long listenerYaw = mode == "FIGEE" ? yaws[0] : yaws[i];
    const double angle = listenerYaw * pi / 180.0;
    double left = 1.0, right = 1.0;
    if (!same) {
      const double c = (vx * std::cos(angle) - vz * std::sin(angle)) / dist;
      left = att * (1.0 - c) / 2.0;
      right = att * (1.0 + c) / 2.0;
    }
    const char *side = "INCERTAIN";
    if (right > 1.3 * left) {
      side = "DROITE";
    } else if (left > 1.3 * right) {
      side = "GAUCHE";
    }
    const long long g = std::llround(left * 1000.0);
    const long long d = std::llround(right * 1000.0);
    pairs.insert({g, d});
    std::printf("%lld %lld.%03lld %lld.%03lld %s\n", yaws[i], g / 1000,
                g % 1000, d / 1000, d % 1000, side);
  }
  std::printf("DIFFERENTES %zu\n", pairs.size());
}
