#include <iostream>
#include <string>

int main() {
  std::string mode;
  long long width = 0;
  long long height = 0;
  std::cin >> mode >> width >> height;
  long long recommendedWidth = width;
  long long recommendedHeight = height;
  if (mode == "SIMULATEUR") {
    recommendedWidth = width / 2;
  }
  std::cout << "RECOMMANDE " << recommendedWidth << ' ' << recommendedHeight
            << '\n';

  long long fixed = 0;
  long long coefficient = 0;
  long long budget = 0;
  std::cin >> fixed >> coefficient >> budget;
  int scaleCount = 0;
  std::cin >> scaleCount;
  long long bestScale = -1;
  for (int i = 0; i < scaleCount; ++i) {
    long long scale = 0;
    std::cin >> scale;
    if (scale < 20)
      scale = 20;
    if (scale > 200)
      scale = 200;
    long long scaledWidth = recommendedWidth * scale / 100;
    long long scaledHeight = recommendedHeight * scale / 100;
    if (scaledWidth < 64)
      scaledWidth = 64;
    if (scaledHeight < 64)
      scaledHeight = 64;
    const long long pixels = scaledWidth * scaledHeight;
    const long long gpu = fixed + coefficient * pixels / 1000000;
    const std::string status = gpu <= budget ? "OK" : "TROP";
    std::cout << scale << ' ' << scaledWidth << ' ' << scaledHeight << ' '
              << pixels << ' ' << gpu << ' ' << status << '\n';
    if (status == "OK" && scale > bestScale) {
      bestScale = scale;
    }
  }
  if (bestScale < 0) {
    std::cout << "MEILLEURE AUCUNE\n";
  } else {
    std::cout << "MEILLEURE " << bestScale << '\n';
  }
}
