#include <algorithm>
#include <iostream>
#include <vector>

int main() {
  int n = 0;
  std::cin >> n;
  if (n == 0) {
    std::cout << "AUCUNE_MESURE\n";
    return 0;
  }
  std::vector<long long> gpu(n), cpu(n), orders(n), eliminated(n), lots(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> gpu[i] >> cpu[i] >> orders[i] >> eliminated[i] >> lots[i];
  }
  auto median = [](std::vector<long long> values) {
    std::sort(values.begin(), values.end());
    return values[(values.size() - 1) / 2];
  };
  auto maximum = [](const std::vector<long long> &values) {
    return *std::max_element(values.begin(), values.end());
  };
  const long long gpuMedian = median(gpu);
  const long long cpuMedian = median(cpu);
  std::vector<std::string> columns = {"GPU", "CPU", "ORDRES", "ELIMINES",
                                      "LOTS"};
  std::vector<long long> medians = {gpuMedian, cpuMedian, median(orders),
                                    median(eliminated), median(lots)};
  std::vector<long long> maxima = {maximum(gpu), maximum(cpu), maximum(orders),
                                   maximum(eliminated), maximum(lots)};
  for (int i = 0; i < 5; ++i) {
    std::cout << columns[i] << " MEDIANE " << medians[i] << " MAX " << maxima[i]
              << '\n';
  }
  if (gpuMedian > cpuMedian) {
    std::cout << "LIMITE_CARTE\n";
  } else if (cpuMedian > gpuMedian) {
    std::cout << "LIMITE_PROCESSEUR\n";
  } else {
    std::cout << "LIMITE_EGALITE\n";
  }
}
