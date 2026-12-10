#include <iostream>

int main() {
  long long s = 0, c = 0;
  int n = 0;
  if (!(std::cin >> s >> c >> n) || n <= 0) {
    std::cout << "AUCUNE IMAGE\n";
    return 0;
  }
  bool armed = false;
  long long total = 0;
  int snaps = 0, unarmed = 0;
  for (int i = 1; i <= n; ++i) {
    long long a = 0;
    std::cin >> a;
    const long long magnitude = a < 0 ? -a : a;
    long long pivot = 0;
    if (!armed && magnitude > s) {
      pivot = a > 0 ? c : -c;
      armed = true;
    } else if (armed && 2 * magnitude < s) {
      armed = false;
    }
    if (magnitude > s) {
      ++unarmed;
    }
    if (pivot != 0) {
      ++snaps;
    }
    total += pivot;
    std::cout << i << ' ' << pivot << ' ' << ((total % 360) + 360) % 360
              << '\n';
  }
  std::cout << "CRANS " << snaps << " SANS_ARMEMENT " << unarmed << '\n';
}
