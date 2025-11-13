#include <iostream>
#include <iomanip>

bool isPointInIntersection(double x, double y, double x1, double y1, double r1, double x2, double y2, double r2, double x3, double y3, double r3) {
  double d1 = (x - x1) * (x - x1) + (y - y1) * (y - y1);
  double d2 = (x - x2) * (x - x2) + (y - y2) * (y - y2);
  double d3 = (x - x3) * (x - x3) + (y - y3) * (y - y3);

  return d1 <= r1 * r1 && d2 <= r2 * r2 && d3 <= r3 * r3;
}

int main() {
  double x1;
  double y1;
  double r1;
  double x2;
  double y2;
  double r2;
  double x3;
  double y3;
  double r3;

  std::cin >> x1 >> y1 >> r1;
  std::cin >> x2 >> y2 >> r2;
  std::cin >> x3 >> y3 >> r3;

  double x_min = std::min(std::min(x1 - r1, x2 - r2), x3 - r3);
  double y_min = std::min(std::min(y1 - r1, y2 - r2), y3 - r3);
  double x_max = std::max(std::max(x1 + r1, x2 + r2), x3 + r3);
  double y_max = std::max(std::max(y1 + r1, y2 + r2), y3 + r3);

  if (x_min >= x_max || y_min >= y_max) {
    std::cout << std::fixed << std::setprecision(20);
    std::cout << 0.0;
    return 0;
  }

  int points_count = 1000000;
  int counter_points_inside = 0;

  for (int i = 0; i < points_count; i++) {
    double x = x_min + (x_max - x_min) * (rand() / (RAND_MAX + 1.0));
    double y = y_min + (y_max - y_min) * (rand() / (RAND_MAX + 1.0));

    if (isPointInIntersection(x, y, x1, y1, r1, x2, y2, r2, x3, y3, r3)) {
      counter_points_inside++;
    }
  }

  double rectangles_area = (x_max - x_min) * (y_max - y_min);
  double estimated_area = static_cast<double>(counter_points_inside) / points_count * rectangles_area;

  std::cout << std::fixed << std::setprecision(20);
  std::cout << estimated_area;

  return 0;
}