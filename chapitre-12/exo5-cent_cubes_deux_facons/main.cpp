#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

int main() {
  long long eyes = 0;
  long long maxInstances = 0;
  long long costPerOrder = 0;
  std::cin >> eyes >> maxInstances >> costPerOrder;
  int objectCount = 0;
  std::cin >> objectCount;
  if (objectCount == 0) {
    std::cout << "AUCUN GROUPE\n";
    std::cout << "UN_PAR_UN 0 CPU 0\n";
    std::cout << "INSTANCIE 0 CPU 0\n";
    std::cout << "GAIN 0\n";
    return 0;
  }
  std::vector<std::string> order;
  std::unordered_map<std::string, long long> counts;
  for (int i = 0; i < objectCount; ++i) {
    std::string mesh;
    std::string material;
    std::cin >> mesh >> material;
    const std::string key = mesh + '\x1f' + material;
    if (counts.count(key) == 0) {
      order.push_back(key);
    }
    ++counts[key];
  }
  long long groupedPackages = 0;
  for (const std::string &key : order) {
    const long long count = counts[key];
    const std::size_t separator = key.find('\x1f');
    const std::string mesh = key.substr(0, separator);
    const std::string material = key.substr(separator + 1);
    const long long packages = (count + maxInstances - 1) / maxInstances;
    std::cout << "GROUPE " << mesh << ' ' << material << ' ' << count
              << " ORDRES " << packages << '\n';
    groupedPackages += packages;
  }
  const long long oneByOneOrders = eyes * objectCount;
  const long long instanceOrders = eyes * groupedPackages;
  const long long oneByOneCpu = oneByOneOrders * costPerOrder;
  const long long instanceCpu = instanceOrders * costPerOrder;
  std::cout << "UN_PAR_UN " << oneByOneOrders << " CPU " << oneByOneCpu << '\n';
  std::cout << "INSTANCIE " << instanceOrders << " CPU " << instanceCpu << '\n';
  std::cout << "GAIN " << (oneByOneCpu - instanceCpu) << '\n';
}
