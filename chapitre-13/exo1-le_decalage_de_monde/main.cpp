#include <cmath>
#include <iostream>

int main() {
  const double pi = 3.14159265358979323846;
  long long v = 0, dz = 0;
  int n = 0;
  if (!(std::cin >> v >> dz >> n) || n <= 0) {
    std::cout << "AUCUNE IMAGE\n";
    return 0;
  }
  double ox = 0.0, oz = 0.0, distance = 0.0;
  for (int i = 1; i <= n; ++i) {
    long long yaw = 0, pitch = 0, sx = 0, sy = 0, dt = 0;
    std::cin >> yaw >> pitch >> sx >> sy >> dt;
    const char *state = "MARCHE";
    if (sx * sx + sy * sy < dz * dz) {
      state = "ZONE_MORTE";
    } else {
      const double y = yaw * pi / 180.0;
      const double p = pitch * pi / 180.0;
      double fx = -std::sin(y) * std::cos(p);
      double fz = -std::cos(y) * std::cos(p);
      const double len = std::sqrt(fx * fx + fz * fz);
      if (len <= 0.0001) {
        state = "VERTICAL";
      } else {
        fx /= len;
        fz /= len;
        const double rx = -fz;
        const double rz = fx;
        const double a =
            std::sqrt(static_cast<double>(sx * sx + sy * sy)) / 1000.0;
        const double m = dz / 1000.0;
        const double u = (a - m) / (1.0 - m);
        const double d = v * u * dt / 1000.0;
        const double nx = sx / (1000.0 * a);
        const double ny = sy / (1000.0 * a);
        const double px = (fx * ny + rx * nx) * d;
        const double pz = (fz * ny + rz * nx) * d;
        ox += px;
        oz += pz;
        distance += std::sqrt(px * px + pz * pz);
      }
    }
    std::cout << i << ' ' << std::llround(ox) << ' ' << std::llround(oz) << ' '
              << state << '\n';
  }
  std::cout << "DISTANCE " << std::llround(distance) << '\n';
}
