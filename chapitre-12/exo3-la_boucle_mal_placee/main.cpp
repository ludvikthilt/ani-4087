#include <iostream>
#include <string>

int main() {
  long long speed = 0;
  long long dt = 0;
  long long frameCount = 0;
  std::cin >> speed >> dt >> frameCount;
  int loopCount = 0;
  std::cin >> loopCount;
  const long long expected = frameCount * speed * dt;
  std::cout << "ATTENDUE " << expected << '\n';
  int falseCount = 0;
  for (int i = 1; i <= loopCount; ++i) {
    int eyes = 0;
    std::string location;
    long long divisor = 0;
    std::cin >> eyes >> location >> divisor;
    const long long updates = location == "DEHORS" ? 1 : eyes;
    const long long position = (frameCount * updates * speed * dt) / divisor;
    std::string verdict = updates == divisor
                              ? "JUSTE"
                              : (updates > divisor ? "TROP_VITE" : "TROP_LENT");
    if (verdict != "JUSTE") {
      ++falseCount;
    }
    std::cout << i << " MAJ " << updates << " POSITION " << position << ' '
              << verdict << '\n';
  }
  std::cout << "FAUSSES " << falseCount << '\n';
}
