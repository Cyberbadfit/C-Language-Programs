<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:071a3d,50:00d9ff,100:7b2cff&height=190&section=header&text=NEON%20CGPA&fontSize=55&fontColor=ffffff&animation=fadeIn&fontAlignY=38&desc=A%20beautiful%20cross-platform%20console%20calculator&descAlignY=60&descSize=18" alt="Neon CGPA banner" width="100%" />

[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=for-the-badge&logo=cplusplus)](https://en.cppreference.com/w/cpp/20)
[![CMake](https://img.shields.io/badge/CMake-3.20%2B-064F8C?style=for-the-badge&logo=cmake)](https://cmake.org/)
[![Platforms](https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS%20%7C%20Termux-00d9ff?style=for-the-badge)](#-target-platform-support)

<img src="https://readme-typing-svg.demolab.com?font=JetBrains+Mono&weight=700&size=20&duration=2500&pause=700&color=00D9FF&center=true&vCenter=true&width=600&lines=Calculate+your+CGPA+with+clarity.;Built+for+every+terminal.;Small%2C+fast%2C+and+beautifully+simple." alt="Animated project introduction" />

</div>

> A focused, modern CGPA calculator for terminals. No account, no database, no internet connection—just accurate weighted calculations and a clean neon interface.

<div align="center"><strong>Developed by CYBERBADFIT</strong></div>

## ✨ Highlights

| Feature | What it means |
| --- | --- |
| **Grade + credit input** | Accepts letter grades (`O`, `A+`, `A`, `B+` … `F`) or numeric points plus course credits. |
| **Weighted CGPA** | Calculates `Σ(credits × grade points) / Σ(credits)` accurately. |
| **Responsive interface** | Adapts course-name width to narrow mobile terminals and wider desktops. |
| **Accessible fallback** | Works without color; set `NO_COLOR=1` or redirect its output safely. |
| **Gentle motion** | Short startup animation in interactive terminals; disable it with one flag. |
| **Clean launch** | Clears an interactive terminal before rendering the calculator. |
| **Portable C++20** | One codebase for Windows, PowerShell, CMD, Linux, macOS, SSH, and Android Termux. |
| **Tested core** | Includes an automated weighted-calculation test. |

## 🚀 Quick start

### Windows (PowerShell or Windows Terminal)

```powershell
cd C:\Users\zaida\Desktop\CGPA
& "C:\Program Files\CMake\bin\cmake.exe" -S . -B build -G "Visual Studio 17 2022" -A x64
& "C:\Program Files\CMake\bin\cmake.exe" --build build --config Release
.\build\Release\neon_cgpa.exe
```

If `cmake` already works from your PATH, use `cmake` in place of `& "C:\Program Files\CMake\bin\cmake.exe"`.

### Linux / macOS

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
./build/neon_cgpa
```

### Android Termux

```sh
pkg update && pkg upgrade
pkg install clang cmake make
git clone YOUR_REPOSITORY_URL Neon-CGPA
cd Neon-CGPA
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j2
./build/neon_cgpa --no-animation
```

## 🧪 Test it

```sh
ctest --test-dir build -C Release --output-on-failure
```

For single-configuration generators such as Ninja or Makefiles, `-C Release` can be omitted.

## 🎮 How to use

1. Start the program.
2. Enter how many courses you want to include.
3. For each course, enter its name, credits, and a letter grade (`O`, `A+`, `A`, `B+`, `B`, `C+`, `C`, `D`, `F`) or grade points from **0.00 to 10.00**.
4. Read your calculated CGPA, total credits, academic standing, and per-course table.

Example input:

```text
Number of courses: 3
Course 1: Mathematics | 4 credits | A
Course 2: Programming | 3 credits | O
Course 3: Physics     | 3 credits | B+
```

Result: `(4×9 + 3×10 + 3×8) / 10 = 9.00`

### Grade conversion

| Grade | Points | Grade | Points |
| :---: | :---: | :---: | :---: |
| `O` / `A+` | 10 | `A` | 9 |
| `B+` | 8 | `B` | 7 |
| `C+` | 6 | `C` | 5 |
| `D` | 4 | `F` | 0 |

Numeric points from `0` to `10` are also accepted when your institution uses a different grade scheme.

## ⚙️ Options

```text
neon_cgpa --no-animation   Disable startup motion (ideal for Termux/CI)
neon_cgpa --help           Show help
```

To force plain text, set `NO_COLOR=1` before running the app:

```powershell
$env:NO_COLOR = "1"; .\build\Release\neon_cgpa.exe
```

```sh
NO_COLOR=1 ./build/neon_cgpa
```

## 🧩 Project layout

```text
Neon-CGPA/
├── include/Calculator.hpp     # Small, reusable calculation API
├── src/Calculator.cpp         # Weighted CGPA and standing logic
├── src/main.cpp               # Responsive terminal experience
├── tests/calculator_tests.cpp # Automated core checks
├── CMakeLists.txt             # Portable build configuration
└── README.md                  # You are here
```

<details>
<summary><strong>🔐 Privacy and reliability notes</strong></summary>

Neon CGPA does not save or upload academic information. Inputs only live while the program is open. Calculations validate course count, credits, and grade-point ranges before continuing.

</details>

<details>
<summary><strong>🛠️ Troubleshooting</strong></summary>

- **`cmake` not recognized on Windows:** use the full executable path in the Windows quick-start commands, or add `C:\Program Files\CMake\bin` to PATH.
- **Colors look strange:** run with `NO_COLOR=1`.
- **The terminal is narrow:** the table shortens long course names automatically; landscape mode helps on phones.
- **Termux is slow:** add `--no-animation`.
- **Need your old terminal text:** the app clears interactive terminals by design. Redirect its output to a file if you need to preserve a session log.

</details>

## 🌍 Target platform support

| Environment | Build target | Notes |
| --- | :---: | --- |
| Windows 10 / 11, PowerShell, CMD, Windows Terminal | C++20 / CMake | Enables UTF-8 and ANSI color where available. |
| Ubuntu, Debian, Fedora, Arch, Mint, Kali, SSH | C++20 / CMake | Standard CMake + C++20 build. |
| macOS Intel / Apple Silicon | C++20 / CMake | Standard CMake + Apple Clang build. |
| Termux on Android | C++20 / CMake | No root, GUI, mouse, or desktop dependency required. |

---

<div align="center">
  <strong>Made for focused study sessions and every terminal you carry. ✦</strong><br />
  <strong>Developed by CYBERBADFIT</strong><br />
  <sub>GitHub supports the animated banner and typing SVG above; no JavaScript is required.</sub>
</div>
