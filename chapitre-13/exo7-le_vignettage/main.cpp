#include <algorithm>
#include <iostream>

int main() {
  long long vmax = 0, f = 0, gain = 0, loss = 0, hz = 0;
  int n = 0;
  std::cin >> vmax >> f >> gain >> loss >> hz >> n;
  long long closure = 0, maxClosure = 0;
  int darkened = 0;
  for (int i = 1; i <= n; ++i) {
    long long speed = 0;
    std::cin >> speed;
    speed = std::min(speed, vmax);
    const long long target = f * speed / vmax;
    if (target > closure) {
      closure = std::min(closure + gain, target);
    } else if (target < closure) {
      closure = std::max(closure - loss, target);
    }
    maxClosure = std::max(maxClosure, closure);
    if (closure > 0) {
      ++darkened;
    }
    std::cout << i << ' ' << target << ' ' << closure << '\n';
  }
  const long long closeImages = (f + gain - 1) / gain;
  const long long openImages = (f + loss - 1) / loss;
  std::cout << "FERMETURE " << closeImages << " IMAGES "
            << closeImages * 1000 / hz << " MS\n";
  std::cout << "OUVERTURE " << openImages << " IMAGES "
            << openImages * 1000 / hz << " MS\n";
  std::cout << "MAX " << maxClosure << " IMAGES_ASSOMBRIES " << darkened
            << '\n';
}
