#include <iostream>
#include <vector>

struct Point {
  long long x;
  long long z;
};

Point rotate(Point point, int yaw) {
  if (yaw == 1)
    return {point.z, -point.x};
  if (yaw == 2)
    return {-point.x, -point.z};
  if (yaw == 3)
    return {-point.z, point.x};
  return point;
}

bool eliminated(long long cx, long long cz, int yaw, long long far,
                long long bx, long long bz, long long hx, long long hz) {
  const Point corners[] = {{bx - hx, bz - hz},
                           {bx + hx, bz - hz},
                           {bx + hx, bz + hz},
                           {bx - hx, bz + hz}};
  bool right = true;
  bool left = true;
  bool back = true;
  for (Point corner : corners) {
    corner.x -= cx;
    corner.z -= cz;
    corner = rotate(corner, yaw);
    right = right && (corner.x + corner.z > 0);
    left = left && (corner.z - corner.x > 0);
    back = back && (corner.z < -far);
  }
  return right || left || back;
}

int main() {
  long long far = 0;
  int viewCount = 0;
  if (!(std::cin >> far >> viewCount)) {
    return 0;
  }
  if (viewCount == 0) {
    std::cout << "AUCUNE VUE\n";
    return 0;
  }
  struct View {
    long long cx;
    long long cz;
    int yaw;
  };
  std::vector<View> views(static_cast<std::size_t>(viewCount));
  for (View &view : views) {
    std::cin >> view.cx >> view.cz >> view.yaw;
  }
  int objectCount = 0;
  std::cin >> objectCount;
  struct Object {
    long long x;
    long long z;
    long long hx;
    long long hz;
  };
  std::vector<Object> objects(static_cast<std::size_t>(objectCount));
  for (int i = 0; i < objectCount; ++i) {
    std::cin >> objects[i].x >> objects[i].z >> objects[i].hx >> objects[i].hz;
  }
  for (int v = 0; v < viewCount; ++v) {
    int justEliminated = 0;
    int justDrawn = 0;
    int forgottenEliminated = 0;
    int forgottenDrawn = 0;
    const View &view = views[static_cast<std::size_t>(v)];
    for (int i = 0; i < objectCount; ++i) {
      if (eliminated(view.cx, view.cz, view.yaw, far, objects[i].x,
                     objects[i].z, objects[i].hx, objects[i].hz)) {
        ++justEliminated;
      } else {
        ++justDrawn;
      }
      if (eliminated(view.cx, view.cz, view.yaw, far, 0, 0, objects[i].hx,
                     objects[i].hz)) {
        ++forgottenEliminated;
      } else {
        ++forgottenDrawn;
      }
    }
    std::cout << "VUE " << v + 1 << " JUSTE ELIMINES " << justEliminated
              << " DESSINES " << justDrawn << '\n';
    std::cout << "VUE " << v + 1 << " OUBLI ELIMINES " << forgottenEliminated
              << " DESSINES " << forgottenDrawn << '\n';
  }
}
