#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Config {
  std::string model;
  double min = 0.0;
  double max = 0.0;
  double rolloff = 0.0;
};

static double clamp01(double value) { return std::min(1.0, std::max(0.0, value)); }

static double gainOf(const Config &config, double dist) {
  if (config.model == "INVERSE") {
    if (dist < config.min) {
      return 1.0;
    }
    if (dist > config.max) {
      return 0.0;
    }
    return config.min /
           (config.min + config.rolloff * (dist - config.min));
  }
  if (config.model == "LINEAIRE") {
    return clamp01(1.0 - config.rolloff * (dist - config.min) /
                             (config.max - config.min));
  }
  if (config.model == "EXPONENTIEL") {
    if (dist < config.min) {
      return 1.0;
    }
    return clamp01(std::pow(dist / config.min, -config.rolloff));
  }
  return 1.0;
}

int main() {
  int k = 0;
  std::cin >> k;
  std::vector<Config> configs(k > 0 ? k : 0);
  for (Config &config : configs) {
    long long min = 0, max = 0, r = 0;
    std::cin >> config.model >> min >> max >> r;
    config.min = static_cast<double>(min);
    config.max = static_cast<double>(max);
    config.rolloff = r / 100.0;
  }
  int n = 0;
  std::cin >> n;
  std::vector<long long> distances(n > 0 ? n : 0);
  for (long long &dist : distances) {
    std::cin >> dist;
  }
  for (std::size_t i = 0; i < configs.size(); ++i) {
    long long highest = 0, lowest = 0;
    for (std::size_t j = 0; j < distances.size(); ++j) {
      const long long gain =
          std::llround(gainOf(configs[i], static_cast<double>(distances[j])) *
                       1000.0);
      if (j == 0 || gain > highest) {
        highest = gain;
      }
      if (j == 0 || gain < lowest) {
        lowest = gain;
      }
      std::printf("%zu %lld %lld.%03lld\n", i + 1, distances[j], gain / 1000,
                  gain % 1000);
    }
    const long long gap = highest - lowest;
    std::printf("%zu ECART %lld.%03lld\n", i + 1, gap / 1000, gap % 1000);
  }
}
