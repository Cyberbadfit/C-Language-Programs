#include "Calculator.hpp"
#include <cmath>
#include <iostream>
int main() {
  neon::Calculator calculator;
  calculator.add({"Mathematics", 4, 9});
  calculator.add({"Physics", 3, 8});
  if (std::abs(calculator.cgpa() - (60.0 / 7.0)) > 0.00001) return 1;
  if (calculator.total_credits() != 7) return 2;
  if (neon::standing_for(9.2) != "Outstanding") return 3;
  if (!neon::grade_points_for("A+") || *neon::grade_points_for("A+") != 10) return 4;
  if (!neon::grade_points_for("b") || *neon::grade_points_for("b") != 7) return 5;
  if (neon::grade_points_for("invalid")) return 6;
  std::cout << "All calculator tests passed.\n";
}
