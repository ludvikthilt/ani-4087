#include <iostream>
#include <string>
#include <vector>

int main() {
  int n = 0;
  std::cin >> n;
  long long mono = 0;
  long long stereo = 0;
  std::vector<std::string> doubling;
  for (int i = 0; i < n; ++i) {
    std::string name;
    char costType = '\0';
    long long cost = 0;
    std::cin >> name >> cost >> costType;
    mono += cost;
    if (costType == 'V') {
      stereo += 2 * cost;
      doubling.push_back(name);
    } else {
      stereo += cost;
    }
  }
  const long long naive = 2 * mono;
  std::cout << "MONO " << mono << '\n';
  std::cout << "STEREO " << stereo << '\n';
  if (mono == 0) {
    std::cout << "RAPPORT AUCUN\n";
  } else {
    std::cout << "RAPPORT " << (stereo * 100) / mono << '\n';
  }
  std::cout << "NAIF " << naive << '\n';
  std::cout << "ECONOMIE " << (naive - stereo) << '\n';
  if (doubling.empty()) {
    std::cout << "DOUBLENT AUCUN\n";
  } else {
    std::cout << "DOUBLENT";
    for (const std::string &name : doubling) {
      std::cout << ' ' << name;
    }
    std::cout << '\n';
  }
}
