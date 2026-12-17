#include <cmath>
#include <iostream>

int main() {
  long long cx = 0, cy = 0, zp = 0, w = 0, h = 0, px = 0, py = 0;
  int r = 0;
  std::cin >> cx >> cy >> zp >> w >> h >> px >> py >> r;
  int hits = 0;
  for (int i = 1; i <= r; ++i) {
    long long ox = 0, oy = 0, oz = 0, dx = 0, dy = 0, dz = 0;
    std::cin >> ox >> oy >> oz >> dx >> dy >> dz;
    std::cout << i << ' ';
    if (oz <= zp) {
      std::cout << "DOS\n";
      continue;
    }
    if (dz == 0) {
      std::cout << "PARALLELE\n";
      continue;
    }
    if (dz > 0) {
      std::cout << "OPPOSE\n";
      continue;
    }
    const double t = static_cast<double>(zp - oz) / static_cast<double>(dz);
    const double x = ox + t * dx;
    const double y = oy + t * dy;
    const double u = (x - (cx - w / 2.0)) / w;
    const double v = ((cy + h / 2.0) - y) / h;
    if (u < 0.0 || u >= 1.0 || v < 0.0 || v >= 1.0) {
      std::cout << "HORS\n";
      continue;
    }
    ++hits;
    std::cout << "PIXEL " << static_cast<long long>(std::floor(u * px)) << ' '
              << static_cast<long long>(std::floor(v * py)) << '\n';
  }
  std::cout << "TOUCHES " << hits << " SUR " << (r < 0 ? 0 : r) << '\n';
}
