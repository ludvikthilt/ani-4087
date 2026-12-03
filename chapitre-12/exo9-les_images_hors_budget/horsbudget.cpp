#include <algorithm>
#include <iostream>
#include <vector>

int main() {
  long long budget = 0;
  long long classWidth = 0;
  int count = 0;
  std::cin >> budget >> classWidth >> count;
  if (count == 0) {
    std::cout << "AUCUNE_IMAGE\n";
    return 0;
  }
  std::vector<long long> values(static_cast<std::size_t>(count));
  long long sum = 0;
  for (long long &value : values) {
    std::cin >> value;
    sum += value;
  }
  std::vector<long long> sorted = values;
  std::sort(sorted.begin(), sorted.end());
  const long long median = sorted[(count - 1) / 2];
  const long long maximum = sorted.back();
  int overBudget = 0;
  for (long long value : values) {
    if (value > budget)
      ++overBudget;
  }
  std::cout << "MOYENNE " << sum / count << '\n';
  std::cout << "MEDIANE " << median << '\n';
  std::cout << "MAX " << maximum << '\n';
  std::cout << "HORS_BUDGET " << overBudget << '\n';
  std::cout << "POUR_MILLE " << (overBudget * 1000) / count << '\n';

  const long long maxClass = maximum / classWidth;
  std::vector<long long> histogram(static_cast<std::size_t>(maxClass + 1));
  for (long long value : values)
    ++histogram[static_cast<std::size_t>(value / classWidth)];
  for (long long classIndex = 0; classIndex <= maxClass; ++classIndex) {
    std::cout << "HISTO " << classIndex << ' '
              << histogram[static_cast<std::size_t>(classIndex)] << '\n';
  }

  int bestLength = 0;
  int bestStart = 0;
  int currentLength = 0;
  int currentStart = 0;
  for (int i = 0; i < count; ++i) {
    if (values[i] > budget) {
      if (currentLength == 0)
        currentStart = i + 1;
      ++currentLength;
      if (currentLength > bestLength) {
        bestLength = currentLength;
        bestStart = currentStart;
      }
    } else {
      currentLength = 0;
    }
  }
  if (bestLength == 0) {
    std::cout << "SERIE 0\n";
  } else {
    std::cout << "SERIE " << bestLength << " DEBUT " << bestStart << '\n';
  }
}
