#include "Calculator.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <thread>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <io.h>
#include <windows.h>
#else
#include <sys/ioctl.h>
#include <unistd.h>
#endif

namespace {
struct Terminal {
  bool color{false};
  int width{80};
};

bool output_is_terminal() {
#ifdef _WIN32
  return _isatty(_fileno(stdout)) != 0;
#else
  return isatty(fileno(stdout)) != 0;
#endif
}

Terminal terminal() {
  Terminal result;
  result.color = output_is_terminal() && std::getenv("NO_COLOR") == nullptr;
#ifdef _WIN32
  HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
  DWORD mode = 0;
  if (handle != INVALID_HANDLE_VALUE && GetConsoleMode(handle, &mode)) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleMode(handle, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
  }
#else
  winsize size{};
  if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &size) == 0 && size.ws_col > 0) result.width = size.ws_col;
#endif
  if (const char* columns = std::getenv("COLUMNS")) {
    try { result.width = std::max(30, std::stoi(columns)); } catch (...) {}
  }
  return result;
}

std::string paint(const Terminal& term, const char* ansi, const std::string& text) {
  return term.color ? std::string(ansi) + text + "\033[0m" : text;
}

void clear_terminal(bool interactive) {
  if (!interactive) return;
#ifdef _WIN32
  const HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
  CONSOLE_SCREEN_BUFFER_INFO info{};
  DWORD written = 0;
  if (handle != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(handle, &info)) {
    const DWORD cells = static_cast<DWORD>(info.dwSize.X) * static_cast<DWORD>(info.dwSize.Y);
    const COORD home{0, 0};
    FillConsoleOutputCharacter(handle, ' ', cells, home, &written);
    FillConsoleOutputAttribute(handle, info.wAttributes, cells, home, &written);
    SetConsoleCursorPosition(handle, home);
    return;
  }
#endif
  std::cout << "\033[2J\033[H" << std::flush;
}

void line(const Terminal& term, char glyph = '=') {
  std::cout << paint(term, "\033[38;5;51m", std::string(std::max(30, std::min(term.width, 72)), glyph)) << '\n';
}

std::string trim(std::string value) {
  const auto first = value.find_first_not_of(" \t\r\n");
  if (first == std::string::npos) return "";
  const auto last = value.find_last_not_of(" \t\r\n");
  return value.substr(first, last - first + 1);
}

std::string read_text(const std::string& prompt) {
  std::string value;
  do { std::cout << prompt; std::getline(std::cin, value); value = trim(value); } while (value.empty() && std::cout << "  Please enter a value.\n");
  return value;
}

double read_number(const std::string& prompt, double low, double high) {
  for (;;) {
    const std::string raw = read_text(prompt);
    try {
      size_t used = 0; const double value = std::stod(raw, &used);
      if (used == raw.size() && std::isfinite(value) && value >= low && value <= high) return value;
    } catch (...) {}
    std::cout << "  Enter a number from " << low << " to " << high << ".\n";
  }
}

double read_grade_points() {
  for (;;) {
    const std::string raw = read_text("  Grade (O, A+, A, B+, B, C+, C, D, F; or 0-10): ");
    if (const auto points = neon::grade_points_for(raw)) return *points;
    try {
      size_t used = 0; const double value = std::stod(raw, &used);
      if (used == raw.size() && std::isfinite(value) && value >= 0 && value <= 10) return value;
    } catch (...) {}
    std::cout << "  Use a valid grade letter or a number from 0 to 10.\n";
  }
}

void animate(const Terminal& term, bool enabled) {
  if (!enabled) return;
  std::cout << paint(term, "\033[38;5;51m", "  booting academic engine ");
  for (int i = 0; i < 3; ++i) { std::cout << '.' << std::flush; std::this_thread::sleep_for(std::chrono::milliseconds(120)); }
  std::cout << " ready\n";
}

void dashboard(const neon::Calculator& calculator, const Terminal& term) {
  const double value = calculator.cgpa();
  const int filled = static_cast<int>(std::round(value * 3));
  line(term);
  std::cout << paint(term, "\033[1;38;5;51m", "  YOUR CGPA DASHBOARD") << "\n";
  std::cout << "  CGPA       : " << std::fixed << std::setprecision(2) << value << " / 10.00\n";
  std::cout << "  Credits    : " << calculator.total_credits() << "\n";
  std::cout << "  Standing   : " << paint(term, "\033[38;5;82m", neon::standing_for(value)) << "\n";
  std::cout << "  Progress   : [" << paint(term, "\033[38;5;51m", std::string(filled, '#')) << std::string(30 - filled, '.') << "]\n";
  line(term, '-');
  std::cout << "  COURSE" << std::string(std::max(2, term.width > 54 ? 24 : 8), ' ') << "CREDITS  POINTS\n";
  for (const auto& course : calculator.courses()) {
    std::string name = course.name;
    const size_t limit = term.width > 54 ? 28 : 12;
    if (name.size() > limit) name = name.substr(0, limit - 1) + "~";
    std::cout << "  " << std::left << std::setw(static_cast<int>(limit + 2)) << name << std::right
              << std::setw(7) << course.credits << std::setw(8) << course.grade_points << '\n';
  }
  line(term);
}
}  // namespace

int main(int argc, char** argv) {
  bool animations = true;
  for (int i = 1; i < argc; ++i) {
    const std::string option = argv[i];
    if (option == "--no-animation") animations = false;
    else if (option == "--help") { std::cout << "Usage: neon_cgpa [--no-animation]\n"; return 0; }
    else { std::cerr << "Unknown option: " << option << '\n'; return 2; }
  }
  const Terminal term = terminal();
  clear_terminal(output_is_terminal());
  line(term);
  std::cout << paint(term, "\033[1;38;5;51m", "        NEON CGPA") << '\n';
  std::cout << "     Console Academic Calculator\n";
  std::cout << "       Developed by CYBERBADFIT\n";
  line(term);
  animate(term, animations && output_is_terminal() && std::getenv("TERMUX_VERSION") == nullptr);
  std::cout << "  Add each course below. Enter a letter grade or points from 0.00–10.00.\n\n";
  neon::Calculator calculator;
  const int count = static_cast<int>(read_number("  Number of courses (1-50): ", 1, 50));
  for (int i = 1; i <= count; ++i) {
    std::cout << paint(term, "\033[38;5;45m", "\n  Course " + std::to_string(i)) << '\n';
    calculator.add({read_text("  Name: "), read_number("  Credits (0.5-30): ", 0.5, 30), read_grade_points()});
  }
  dashboard(calculator, term);
  std::cout << paint(term, "\033[38;5;82m", "  Calculation complete. Keep learning.\n");
  std::cout << "  Developed by CYBERBADFIT\n";
  return 0;
}
