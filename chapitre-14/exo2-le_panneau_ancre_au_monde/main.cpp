#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
  const double pi = 3.14159265358979323846;
  long long l = 0, c = 0, px = 0, pz = 0, nx = 0, nz = 0, h = 0;
  int p = 0;
  std::cin >> l >> c >> px >> pz >> nx >> nz >> h >> p;
  const double density = static_cast<double>(l) / static_cast<double>(c);
  int readable = 0;
  bool counted = false;
  double farthest = 0.0;
  for (int i = 1; i <= p; ++i) {
    long long x = 0, z = 0;
    std::cin >> x >> z;
    const long long vx = x - px, vz = z - pz;
    const long long squared = vx * vx + vz * vz;
    if (vx * nx + vz * nz <= 0) {
      std::printf("%d DOS\n", i);
      continue;
    }
    const double d = std::sqrt(static_cast<double>(squared));
    if (squared < 250000) {
      std::printf("%d %lld TROP_PRES\n", i, std::llround(d));
      continue;
    }
    const double angle = 2.0 * std::atan(h / (2.0 * d)) * 180.0 / pi;
    const double pixels = angle * density;
    const char *verdict = "LISIBLE";
    if (pixels < 12.0) {
      verdict = "ILLISIBLE";
    } else if (pixels < 20.0) {
      verdict = "PENIBLE";
    } else {
      ++readable;
    }
    if (!counted || d > farthest) {
      farthest = d;
      counted = true;
    }
    std::printf("%d %lld %.1f %s\n", i, std::llround(d), pixels, verdict);
  }
  std::printf("LISIBLE %d SUR %d\n", readable, p < 0 ? 0 : p);
  if (counted) {
    const double minAngle = 20.0 / density;
    const double minimum =
        2.0 * farthest * std::tan(minAngle / 2.0 * pi / 180.0);
    std::printf("HAUTEUR_MIN %lld\n",
                static_cast<long long>(std::ceil(minimum)));
  } else {
    std::printf("HAUTEUR_MIN AUCUNE\n");
  }
}
