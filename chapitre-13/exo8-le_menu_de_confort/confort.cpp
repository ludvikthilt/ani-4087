#include <iostream>
#include <string>
#include <vector>

struct Setting {
  std::string key;
  std::string value;
  bool chosen = false;
};

static bool isNumber(const std::string &text) {
  if (text.empty()) {
    return false;
  }
  for (char ch : text) {
    if (ch < '0' || ch > '9') {
      return false;
    }
  }
  return true;
}

// Ramene un entier ecrit en chiffres a sa forme courte, ou rend "" s'il sort
// de [low, high].
static std::string inRange(const std::string &text, long long low,
                           long long high) {
  if (!isNumber(text)) {
    return "";
  }
  std::size_t start = text.find_first_not_of('0');
  if (start == std::string::npos) {
    start = text.size() - 1;
  }
  const std::string digits = text.substr(start);
  if (digits.size() > 9) {
    return "";
  }
  const long long number = std::stoll(digits);
  if (number < low || number > high) {
    return "";
  }
  return digits;
}

static std::string allowed(const std::string &key, const std::string &value) {
  if (key == "deplacement") {
    return value == "teleportation" || value == "continu" ? value : "";
  }
  if (key == "rotation") {
    return value == "crans" || value == "continue" ? value : "";
  }
  if (key == "angle") {
    return inRange(value, 15, 90);
  }
  if (key == "vignettage") {
    return value == "aucun" || value == "leger" || value == "modere" ||
                   value == "fort"
               ? value
               : "";
  }
  return inRange(value, 1000, 3000);
}

int main() {
  std::vector<Setting> settings = {{"deplacement", "teleportation"},
                                   {"rotation", "crans"},
                                   {"angle", "30"},
                                   {"vignettage", "modere"},
                                   {"vitesse", "2500"}};
  std::vector<std::string> refused, unknown;
  int n = 0;
  std::cin >> n;
  for (int i = 0; i < n; ++i) {
    std::string key, value;
    if (!(std::cin >> key >> value)) {
      break;
    }
    Setting *found = nullptr;
    for (Setting &setting : settings) {
      if (setting.key == key) {
        found = &setting;
      }
    }
    if (found == nullptr) {
      unknown.push_back(key);
      continue;
    }
    const std::string accepted = allowed(key, value);
    if (accepted.empty()) {
      refused.push_back(key);
    } else {
      found->value = accepted;
      found->chosen = true;
    }
  }
  for (const Setting &setting : settings) {
    std::cout << setting.key << ' ' << setting.value
              << (setting.chosen ? " CHOISI" : " DEFAUT") << '\n';
  }
  std::cout << "acceleration aucune FIXE\n";
  std::cout << "vertical jamais FIXE\n";
  std::cout << "REFUSES";
  if (refused.empty()) {
    std::cout << " AUCUN";
  }
  for (const std::string &key : refused) {
    std::cout << ' ' << key;
  }
  std::cout << "\nINCONNUES";
  if (unknown.empty()) {
    std::cout << " AUCUNE";
  }
  for (const std::string &key : unknown) {
    std::cout << ' ' << key;
  }
  std::cout << '\n';
}
