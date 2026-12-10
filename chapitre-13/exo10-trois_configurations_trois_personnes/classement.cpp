#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
  int p = 0, c = 0;
  if (!(std::cin >> p >> c) || p <= 0) {
    std::cout << "AUCUNE PERSONNE\n";
    return 0;
  }
  std::vector<std::string> configs(c);
  for (std::string &config : configs) {
    std::cin >> config;
  }
  auto indexOf = [&configs](const std::string &name) {
    for (std::size_t i = 0; i < configs.size(); ++i) {
      if (configs[i] == name) {
        return static_cast<int>(i);
      }
    }
    return -1;
  };
  std::vector<std::string> people(p);
  std::vector<std::vector<int>> rankings(p);
  std::vector<long long> sums(c, 0), passageSums(c, 0);
  for (int person = 0; person < p; ++person) {
    std::cin >> people[person];
    std::vector<int> notes(c, 0);
    for (int k = 0; k < c; ++k) {
      std::string name;
      int note = 0;
      std::cin >> name >> note;
      const int index = indexOf(name);
      if (index >= 0) {
        notes[index] = note;
        sums[index] += note;
      }
      passageSums[k] += note;
    }
    std::vector<int> order(c);
    for (int i = 0; i < c; ++i) {
      order[i] = i;
    }
    std::stable_sort(order.begin(), order.end(),
                     [&notes](int a, int b) { return notes[a] > notes[b]; });
    rankings[person] = order;
  }
  bool identical = true;
  for (int person = 0; person < p; ++person) {
    std::cout << people[person];
    for (int index : rankings[person]) {
      std::cout << ' ' << configs[index];
    }
    std::cout << '\n';
    if (rankings[person] != rankings[0]) {
      identical = false;
    }
  }
  std::cout << "IDENTIQUES " << (identical ? "OUI" : "NON") << '\n';
  for (int i = 0; i < c; ++i) {
    std::cout << "MOYENNE " << configs[i] << ' ' << sums[i] * 10 / p << '\n';
  }
  for (int k = 0; k < c; ++k) {
    std::cout << "PASSAGE " << k + 1 << ' ' << passageSums[k] * 10 / p
              << '\n';
  }
  const char *labels[] = {"PREMIER_PARTOUT", "SECOND_PARTOUT"};
  for (int rank = 0; rank < 2; ++rank) {
    std::string everywhere = "AUCUNE";
    if (rank < c) {
      const int candidate = rankings[0][rank];
      bool same = true;
      for (int person = 0; person < p; ++person) {
        if (rankings[person][rank] != candidate) {
          same = false;
        }
      }
      if (same) {
        everywhere = configs[candidate];
      }
    }
    std::cout << labels[rank] << ' ' << everywhere << '\n';
  }
}
