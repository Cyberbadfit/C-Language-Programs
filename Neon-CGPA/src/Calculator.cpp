#include "Calculator.hpp"

#include <algorithm>
#include <cctype>
#include <utility>

namespace neon {

void Calculator::add(Course course) { courses_.push_back(std::move(course)); }

double Calculator::total_credits() const {
  double total = 0.0;
  for (const auto& course : courses_) total += course.credits;
  return total;
}

double Calculator::cgpa() const {
  double weighted_points = 0.0;
  for (const auto& course : courses_) weighted_points += course.credits * course.grade_points;
  const double credits = total_credits();
  return credits == 0.0 ? 0.0 : weighted_points / credits;
}

const std::vector<Course>& Calculator::courses() const { return courses_; }

std::string standing_for(double cgpa) {
  if (cgpa >= 9.0) return "Outstanding";
  if (cgpa >= 8.0) return "Excellent";
  if (cgpa >= 7.0) return "Very Good";
  if (cgpa >= 6.0) return "Good";
  if (cgpa >= 5.0) return "Developing";
  return "Needs improvement";
}

std::optional<double> grade_points_for(std::string grade) {
  grade.erase(std::remove_if(grade.begin(), grade.end(), [](unsigned char c) { return std::isspace(c); }), grade.end());
  std::transform(grade.begin(), grade.end(), grade.begin(), [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
  if (grade == "O" || grade == "A+") return 10.0;
  if (grade == "A") return 9.0;
  if (grade == "B+") return 8.0;
  if (grade == "B") return 7.0;
  if (grade == "C+") return 6.0;
  if (grade == "C") return 5.0;
  if (grade == "D") return 4.0;
  if (grade == "F") return 0.0;
  return std::nullopt;
}

}  // namespace neon
