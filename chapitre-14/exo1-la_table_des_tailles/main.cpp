#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
  const double pi = 3.14159265358979323846;
  long long l = 0, c = 0;
  int n = 0;
  std::cin >> l >> c >> n;
  const double density = static_cast<double>(l) / static_cast<double>(c);
  const double minAngle = 20.0 / density;
  int readable = 0;
  for (int i = 0; i < n; ++i) {
    long long h = 0, d = 0;
    std::cin >> h >> d;
    const double angle =
        2.0 * std::atan(h / (2.0 * d)) * 180.0 / pi;
    const double pixels = angle * density;
    const char *verdict = "LISIBLE";
    if (pixels < 12.0) {
      verdict = "ILLISIBLE";
    } else if (pixels < 20.0) {
      verdict = "PENIBLE";
    } else {
      ++readable;
    }
    const double minimum =
        2.0 * d * std::tan(minAngle / 2.0 * pi / 180.0);
    std::printf("%lld %lld %.1f %s %lld\n", h, d, pixels, verdict,
                static_cast<long long>(std::ceil(minimum)));
  }
  std::printf("LISIBLES %d SUR %d\n", readable, n < 0 ? 0 : n);
}
