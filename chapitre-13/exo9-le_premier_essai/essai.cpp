#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Segment {
  long long start = 0;
  long long end = 0;
  std::string kind;
};

static std::string riskOf(const std::string &kind) {
  if (kind == "TETE" || kind == "MARCHE") {
    return "NUL";
  }
  if (kind == "CONSTANTE") {
    return "FAIBLE";
  }
  if (kind == "ACCELERE" || kind == "VERTICAL") {
    return "FORT";
  }
  return "TRES_FORT";
}

int main() {
  long long total = 0;
  int n = 0;
  std::cin >> total >> n;
  std::vector<Segment> segments;
  bool hasSign = false;
  long long signTime = 0;
  std::string signKind;
  for (int i = 0; i < n; ++i) {
    long long t = 0;
    std::string type, kind;
    std::cin >> t >> type >> kind;
    if (type == "MOUVEMENT") {
      if (!segments.empty()) {
        segments.back().end = t;
      }
      segments.push_back({t, total, kind});
    } else if (type == "SIGNE" && !hasSign) {
      hasSign = true;
      signTime = t;
      signKind = kind;
    }
  }
  if (segments.empty()) {
    std::cout << "SEGMENT AUCUN\n";
  }
  for (const Segment &segment : segments) {
    std::cout << "SEGMENT " << segment.start << ' ' << segment.end << ' '
              << segment.kind << ' ' << riskOf(segment.kind) << '\n';
  }
  const long long stop = hasSign ? signTime : total;
  if (hasSign) {
    std::cout << "PREMIER_SIGNE " << signTime << ' ' << signKind << '\n';
  } else {
    std::cout << "PREMIER_SIGNE AUCUN\n";
  }
  std::cout << "ARRET " << stop << '\n';
  long long conflict = 0;
  for (const Segment &segment : segments) {
    const std::string risk = riskOf(segment.kind);
    if (risk == "FORT" || risk == "TRES_FORT") {
      conflict += std::max(0LL, std::min(segment.end, stop) - segment.start);
    }
  }
  std::cout << "CONFLIT " << conflict << '\n';
  std::cout << "DE_TROP " << total - stop << '\n';
}
