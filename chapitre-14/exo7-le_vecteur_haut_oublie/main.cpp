#include <iostream>

struct Vec {
  long long x = 0;
  long long y = 0;
  long long z = 0;
};

static long long dot(const Vec &a, const Vec &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}

static bool isZero(const Vec &v) { return v.x == 0 && v.y == 0 && v.z == 0; }

static const char *sign(long long value, const char *positive,
                        const char *negative, const char *zero) {
  if (value > 0) {
    return positive;
  }
  return value < 0 ? negative : zero;
}

int main() {
  int n = 0;
  std::cin >> n;
  int incomplete = 0;
  for (int i = 1; i <= n; ++i) {
    Vec f, u, s;
    std::cin >> f.x >> f.y >> f.z >> u.x >> u.y >> u.z >> s.x >> s.y >> s.z;
    const Vec r{f.y * u.z - f.z * u.y, f.z * u.x - f.x * u.z,
                f.x * u.y - f.y * u.x};
    const char *side = isZero(r)
                           ? "SANS_DROITE"
                           : sign(dot(s, r), "DROITE", "GAUCHE", "MILIEU");
    const char *up = isZero(u)
                         ? "INCONNU"
                         : sign(dot(s, u), "DESSUS", "DESSOUS", "NIVEAU");
    const char *ahead = sign(dot(s, f), "DEVANT", "DERRIERE", "TRAVERS");
    if (isZero(r) || isZero(u)) {
      ++incomplete;
    }
    std::cout << i << ' ' << side << ' ' << up << ' ' << ahead << '\n';
  }
  std::cout << "INCOMPLETS " << incomplete << " SUR " << (n < 0 ? 0 : n)
            << '\n';
}
