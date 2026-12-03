#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Post {
  std::string name;
  long long cost;
  int order;
};

int main() {
  long long total = 0;
  int count = 0;
  std::cin >> total >> count;
  std::vector<Post> posts;
  for (int i = 0; i < count; ++i) {
    std::string name;
    long long measured = 0;
    std::cin >> name >> measured;
    posts.push_back({name, total - measured, i});
  }
  std::sort(posts.begin(), posts.end(),
            [](const Post &left, const Post &right) {
              if (left.cost != right.cost)
                return left.cost > right.cost;
              return left.order < right.order;
            });
  long long costs = 0;
  for (int i = 0; i < count; ++i) {
    std::cout << i + 1 << ' ' << posts[i].name << ' ' << posts[i].cost << '\n';
    costs += posts[i].cost;
  }
  std::cout << "TOTAL " << costs << '\n';
  std::cout << "RESTE " << (total - costs) << '\n';
}
