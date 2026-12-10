#include <cstdint>
#include <iostream>

struct Run {
  std::int64_t distance = 0;
  std::int64_t jump = 0;
  int image = 0;
};

static void record(Run &run, std::int64_t move, int image) {
  run.distance += move;
  const std::int64_t magnitude = move < 0 ? -move : move;
  if (magnitude > run.jump) {
    run.jump = magnitude;
    run.image = image;
  }
}

static void print(const char *label, const Run &run) {
  std::cout << label << " DISTANCE " << run.distance << " SAUT " << run.jump
            << " IMAGE ";
  if (run.jump == 0) {
    std::cout << "AUCUNE\n";
  } else {
    std::cout << run.image << '\n';
  }
}

int main() {
  std::int64_t v = 0, bound = 0, fallback = 0, previous = 0;
  int n = 0;
  if (!(std::cin >> v >> bound >> fallback >> previous >> n) || n <= 0) {
    std::cout << "AUCUNE IMAGE\n";
    return 0;
  }
  Run raw, bounded;
  int replaced = 0;
  for (int i = 1; i <= n; ++i) {
    std::int64_t t = 0, p = 0;
    std::cin >> t >> p;
    const std::int64_t step = t - previous;
    previous = t;
    std::int64_t safeStep = step;
    if (step < 0 || step > bound) {
      safeStep = fallback;
      ++replaced;
    }
    record(raw, v * step * p, i);
    record(bounded, v * safeStep * p, i);
  }
  print("SANS_BORNE", raw);
  print("AVEC_BORNE", bounded);
  std::cout << "REMPLACES " << replaced << '\n';
}
