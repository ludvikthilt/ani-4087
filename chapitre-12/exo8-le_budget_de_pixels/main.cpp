#include <iostream>
#include <string>
#include <vector>

int main() {
  int n = 0;
  std::cin >> n;
  if (n == 0) {
    std::cout << "AUCUNE CONFIGURATION\n";
    return 0;
  }
  std::vector<std::string> names;
  std::vector<long long> debits;
  long long first = 0;
  long long maximum = 0;
  int maximumIndex = 0;
  for (int i = 0; i < n; ++i) {
    std::string name;
    long long width = 0, height = 0, eyes = 0, frequency = 0;
    std::cin >> name >> width >> height >> eyes >> frequency;
    const long long debit = width * height * eyes * frequency;
    names.push_back(name);
    debits.push_back(debit);
    if (i == 0)
      first = debit;
    if (i == 0 || debit > maximum) {
      maximum = debit;
      maximumIndex = i;
    }
  }
  for (int i = 0; i < n; ++i)
    std::cout << names[i] << " DEBIT " << debits[i] << '\n';
  for (int i = 0; i < n; ++i) {
    const long long rapport = i == 0 ? 100 : debits[i] * 100 / first;
    std::cout << "RAPPORT " << names[i] << ' ' << rapport << '\n';
  }
  std::cout << "PLUS_GOURMAND " << names[maximumIndex] << '\n';
}
