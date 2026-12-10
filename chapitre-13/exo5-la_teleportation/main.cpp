#include <iostream>

int main() {
  long long l = 0, px = 0, pz = 0;
  int n = 0;
  std::cin >> l >> px >> pz >> n;
  bool held = false;
  bool aimValid = false;
  long long aimX = 0, aimZ = 0;
  int jumps = 0;
  for (int i = 1; i <= n; ++i) {
    long long g = 0, ox = 0, oy = 0, oz = 0, dx = 0, dy = 0, dz = 0;
    std::cin >> g >> ox >> oy >> oz >> dx >> dy >> dz;
    if (g == 1) {
      aimValid = false;
      if (dy < 0) {
        aimX = ox + dx * oy / (-dy);
        aimZ = oz + dz * oy / (-dy);
        aimValid = -l <= aimX && aimX <= l && -l <= aimZ && aimZ <= l;
      }
      if (aimValid) {
        std::cout << i << " VISE " << aimX << ' ' << aimZ << '\n';
      } else {
        std::cout << i << " VISE HORS\n";
      }
      held = true;
    } else {
      if (held) {
        if (aimValid) {
          px = aimX;
          pz = aimZ;
          ++jumps;
          std::cout << i << " SAUT " << px << ' ' << pz << '\n';
        } else {
          std::cout << i << " ANNULE\n";
        }
      }
      held = false;
    }
  }
  std::cout << "POSITION " << px << ' ' << pz << '\n';
  std::cout << "SAUTS " << jumps << '\n';
}
