#include <iostream>
#include <string>
#include <vector>

int main() {
  int n = 0;
  std::cin >> n;
  long long ox = 0, oz = 0;
  for (int i = 0; i < n; ++i) {
    long long dx = 0, dz = 0;
    std::cin >> dx >> dz;
    ox += dx;
    oz += dz;
  }
  long long tx = 0, ty = 0, tz = 0;
  int m = 0;
  std::cin >> tx >> ty >> tz >> m;
  std::cout << "DECALAGE " << ox << ' ' << oz << '\n';
  if (m <= 0) {
    std::cout << "AUCUN OBJET\n";
    return 0;
  }
  const long long cx = tx + ox, cy = ty, cz = tz + oz;
  std::vector<std::string> detached;
  for (int i = 0; i < m; ++i) {
    std::string name, type;
    long long x = 0, y = 0, z = 0;
    std::cin >> name >> type >> x >> y >> z;
    long long jx = x, jz = z;
    if (type == "S") {
      jx += ox;
      jz += oz;
    }
    std::cout << name << " JUSTE " << jx - cx << ' ' << y - cy << ' '
              << jz - cz << " MOITIE " << x - cx << ' ' << y - cy << ' '
              << z - cz << '\n';
    if (jx != x || jz != z) {
      detached.push_back(name);
    }
  }
  std::cout << "DECROCHES";
  if (detached.empty()) {
    std::cout << " AUCUN";
  }
  for (const std::string &name : detached) {
    std::cout << ' ' << name;
  }
  std::cout << '\n';
}
