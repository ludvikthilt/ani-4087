#include <iostream>

struct Point {
  long long x = 0;
  long long z = 0;
};

static int quarter(long long k) { return static_cast<int>(((k % 4) + 4) % 4); }

static Point rotate(Point local, int k) {
  switch (k) {
  case 1:
    return {local.z, -local.x};
  case 2:
    return {-local.x, -local.z};
  case 3:
    return {-local.z, local.x};
  default:
    return local;
  }
}

static bool seen(Point head, int k, Point panel) {
  const Point forwards[4] = {{0, -1}, {-1, 0}, {0, 1}, {1, 0}};
  const Point rights[4] = {{1, 0}, {0, -1}, {-1, 0}, {0, 1}};
  const long long vx = panel.x - head.x, vz = panel.z - head.z;
  const long long f = vx * forwards[k].x + vz * forwards[k].z;
  const long long g = vx * rights[k].x + vz * rights[k].z;
  return f > 0 && (g < 0 ? -g : g) <= f;
}

int main() {
  Point world, body, headOffset, handOffset;
  std::cin >> world.x >> world.z >> body.x >> body.z >> headOffset.x >>
      headOffset.z >> handOffset.x >> handOffset.z;
  int n = 0;
  std::cin >> n;
  const char *names[4] = {"MONDE", "CORPS", "MAIN", "TETE"};
  int counts[4] = {0, 0, 0, 0};
  for (int t = 1; t <= n; ++t) {
    Point head, hand;
    long long headYaw = 0, handYaw = 0;
    std::cin >> head.x >> head.z >> headYaw >> hand.x >> hand.z >> handYaw;
    const int hk = quarter(headYaw);
    const int pk = quarter(handYaw);
    const Point handTurned = rotate(handOffset, pk);
    const Point headTurned = rotate(headOffset, hk);
    const Point panels[4] = {
        world,
        {head.x + body.x, head.z + body.z},
        {hand.x + handTurned.x, hand.z + handTurned.z},
        {head.x + headTurned.x, head.z + headTurned.z}};
    for (int a = 0; a < 4; ++a) {
      const bool visible = seen(head, hk, panels[a]);
      if (visible) {
        ++counts[a];
      }
      std::cout << t << ' ' << names[a] << ' ' << panels[a].x << ' '
                << panels[a].z << (visible ? " VU" : " HORS") << '\n';
    }
  }
  std::cout << "VU MONDE " << counts[0] << " CORPS " << counts[1] << " MAIN "
            << counts[2] << " TETE " << counts[3] << '\n';
}
