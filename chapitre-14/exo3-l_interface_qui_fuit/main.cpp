#include <iostream>

static long long stepFrom(long long gap) {
  long long step = gap / 2;
  if (step == 0 && gap != 0) {
    step = gap > 0 ? 1 : -1;
  }
  return step;
}

static long long absolute(long long value) { return value < 0 ? -value : value; }

int main() {
  long long a = 0, t = 0, k = 0;
  std::cin >> a >> t >> k;
  long long yawWorld = 0, yawHead = 0;
  long long gapWorld = a, gapHead = a;
  long long readWorld = -1, readHead = -1;
  for (long long trial = 0; trial <= k; ++trial) {
    if (trial > 0) {
      yawWorld += stepFrom(gapWorld);
      gapWorld = a - yawWorld;
      yawHead += stepFrom(gapHead);
      gapHead = a;
    }
    if (readWorld < 0 && absolute(gapWorld) <= t) {
      readWorld = trial;
    }
    if (readHead < 0 && absolute(gapHead) <= t) {
      readHead = trial;
    }
    std::cout << trial << ' ' << yawWorld << ' ' << gapWorld << ' ' << yawHead
              << ' ' << gapHead << '\n';
  }
  std::cout << "MONDE ";
  if (readWorld < 0) {
    std::cout << "JAMAIS\n";
  } else {
    std::cout << "LU " << readWorld << '\n';
  }
  std::cout << "TETE ";
  if (readHead < 0) {
    std::cout << "JAMAIS\n";
  } else {
    std::cout << "LU " << readHead << '\n';
  }
}
