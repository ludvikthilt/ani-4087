#include <iostream>
#include <string>

void printInteger(std::ostream &out, __int128 value) {
  if (value == 0) {
    out << '0';
    return;
  }
  if (value < 0) {
    out << '-';
    value = -value;
  }
  std::string digits;
  while (value > 0) {
    digits.push_back(static_cast<char>('0' + value % 10));
    value /= 10;
  }
  for (std::size_t i = digits.size(); i > 0; --i) {
    out << digits[i - 1];
  }
}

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
    __int128 scaledWidth128 =
        static_cast<__int128>(recommendedWidth) * scale / 100;
    __int128 scaledHeight128 =
        static_cast<__int128>(recommendedHeight) * scale / 100;
    long long scaledWidth =
        scaledWidth128 < 64 ? 64 : static_cast<long long>(scaledWidth128);
    long long scaledHeight =
        scaledHeight128 < 64 ? 64 : static_cast<long long>(scaledHeight128);
    const __int128 pixels128 =
        static_cast<__int128>(scaledWidth) * scaledHeight;
    const long long pixels = static_cast<long long>(pixels128);
    const __int128 gpu128 =
        static_cast<__int128>(fixed) +
        static_cast<__int128>(coefficient) * pixels128 / 1000000;
    const long long gpu = static_cast<long long>(gpu128);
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
