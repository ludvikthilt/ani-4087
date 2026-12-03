#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

long long median(std::vector<long long> values) {
  std::sort(values.begin(), values.end());
  return values[(values.size() - 1) / 2];
}

int main() {
  long long budget = 0;
  int seriesCount = 0;
  std::cin >> budget >> seriesCount;
  if (seriesCount == 0) {
    std::cout << "AUCUNE_MESURE\n";
    return 0;
  }
  for (int s = 0; s < seriesCount; ++s) {
    std::string name;
    int count = 0;
    std::cin >> name >> count;
    std::vector<long long> gpu(static_cast<std::size_t>(count));
    std::vector<long long> cpu(static_cast<std::size_t>(count));
    std::vector<long long> interval(static_cast<std::size_t>(count));
    for (int i = 0; i < count; ++i) {
      std::cin >> gpu[i] >> cpu[i] >> interval[i];
    }
    const long long gpuMedian = median(gpu);
    const long long cpuMedian = median(cpu);
    const long long intervalMedian = median(interval);
    const long long cadence =
        intervalMedian == 0 ? 0 : 1000000LL / intervalMedian;
    const bool gpuLarge = 2 * gpuMedian > budget;
    const bool cpuLarge = 2 * cpuMedian > budget;
    std::string verdict;
    if (gpuLarge && cpuLarge)
      verdict = "LES_DEUX";
    else if (gpuLarge)
      verdict = "CARTE";
    else if (cpuLarge)
      verdict = "PROCESSEUR";
    else
      verdict = intervalMedian > budget ? "ATTENTE" : "DANS_LE_BUDGET";
    std::cout << name << " GPU " << gpuMedian << " CPU " << cpuMedian
              << " INTERVALLE " << intervalMedian << " CADENCE " << cadence
              << ' ' << verdict << '\n';
  }
}
