#include <cmath>
#include <iostream>
#include <string>

int main() {
  const double pi = 3.14159265358979323846;
  long long v = 0;
  int n = 0;
  if (!(std::cin >> v >> n) || n <= 0) {
    std::cout << "AUCUNE POSE\n";
    return 0;
  }
  int dives = 0, climbs = 0, slows = 0, rolls = 0, guards = 0;
  for (int i = 1; i <= n; ++i) {
    long long yaw = 0, pitch = 0, roll = 0;
    std::cin >> yaw >> pitch >> roll;
    const double y = yaw * pi / 180.0;
    const double p = pitch * pi / 180.0;
    const double r = roll * pi / 180.0;
    const double fx = -std::cos(p) * std::sin(y);
    const double fy = std::sin(p);
    const double fz = -std::cos(p) * std::cos(y);
    const double ry = std::sin(r) * std::cos(p);
    const double horizontal = std::sqrt(fx * fx + fz * fz);
    const bool guard = horizontal <= 0.0001;
    const long long vy = std::llround(v * fy);
    const long long h = std::llround(v * horizontal);
    const long long ly = std::llround(v * ry);
    std::string symptoms;
    if (vy < 0) {
      symptoms += " PLONGE";
      ++dives;
    }
    if (vy > 0) {
      symptoms += " MONTE";
      ++climbs;
    }
    if (h < v) {
      symptoms += " LENT";
      ++slows;
    }
    if (ly != 0) {
      symptoms += " ROULE";
      ++rolls;
    }
    if (guard) {
      symptoms += " GARDE";
      ++guards;
    }
    if (symptoms.empty()) {
      symptoms = " AUCUNE";
    }
    std::cout << i << ' ' << vy << ' ' << h << ' ' << ly << symptoms << '\n';
  }
  std::cout << "PLONGE " << dives << " MONTE " << climbs << " LENT " << slows
            << " ROULE " << rolls << " GARDE " << guards << '\n';
}
