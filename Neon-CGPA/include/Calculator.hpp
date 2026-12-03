#pragma once

#include <string>
#include <optional>
#include <vector>

namespace neon {

struct Course {
  std::string name;
  double credits{};
  double grade_points{};
};

class Calculator {
 public:
  void add(Course course);
  [[nodiscard]] double total_credits() const;
  [[nodiscard]] double cgpa() const;
  [[nodiscard]] const std::vector<Course>& courses() const;

 private:
  std::vector<Course> courses_;
};

[[nodiscard]] std::string standing_for(double cgpa);
[[nodiscard]] std::optional<double> grade_points_for(std::string grade);

}  // namespace neon
