# Advent of Optimization — December 2026

Implement the core algorithms of Nocedal & Wright, *Numerical Optimization*, one per day, in **C++20**.
I write all the code myself. Claude helps with planning, CMake and tooling, explaining C++ details, and reviewing code. Claude does not write the solutions.

- **Book:** 1st edition (the PDF I have). Algorithm numbers below come from that copy. If I switch to the 2nd edition (2006), remap the numbers; see "Edition notes" at the bottom.
- **Stack:** C++20, CMake ≥ 3.20, Eigen (Homebrew ships 5.x; `brew install eigen`), clang++ (Apple). No other dependencies at first. A tiny hand-rolled test macro is fine; Catch2/doctest are optional later.
- **Fallback language:** Julia, only if C++ becomes the bottleneck.

## Repo layout (target)

```
AdventOfOptimization/
├── PLAN.md                 # this file: plan + progress log (recovery point)
├── CMakeLists.txt          # top-level: project settings, Eigen, add_subdirectory(...)
├── common/                 # shared library "aoo_common"
│   ├── CMakeLists.txt
│   ├── include/aoo/problem.hpp       # Problem interface: f, grad, hess (+ constraints later)
│   ├── include/aoo/test_problems.hpp # Rosenbrock, quadratics, Hilbert, ...
│   ├── include/aoo/fd_check.hpp      # finite-difference gradient/Hessian checker
│   └── src/*.cpp
├── day03/ … day25/         # one executable (+ test) per day
│   ├── CMakeLists.txt
│   └── main.cpp
└── build/                  # out-of-source build dir (gitignored)
```

## Shared conventions
- `using Vec = Eigen::VectorXd; using Mat = Eigen::MatrixXd;`
- Each solver returns a result struct: `x`, `f`, `‖∇f‖`, number of iterations, number of f/g evaluations, a converged flag, and a per-iteration history.
- Write the history to `out/dayNN_*.csv` and plot it with any tool (log ‖∇f‖ vs. iteration shows convergence rates).
- Default stopping test: ‖∇f‖∞ ≤ 1e-8 or max iterations.
- Standard test set: Rosenbrock (x0 = (-1.2, 1)), extended Rosenbrock (n = 100, 1000), convex quadratics with a chosen condition number, Hilbert systems (n = 5, 8, 12, 20), plus the book's exercises.
- **Check each day against:** the known minimizer, and the expected convergence rate (linear, superlinear or quadratic).

## Calendar

| Day | Algorithm (1st ed. numbering) | C++ focus | Done |
|---|---|---|---|
| 3 | Setup: CMake skeleton, `Problem` interface, test problems, finite-difference gradient/Hessian checker (Ch 7.1) | CMake, Eigen, lambdas, `std::function` | [ ] |
| 4 | Steepest descent + backtracking (Proc 3.1) | header/source split, structs | [ ] |
| 5 | Strong Wolfe line search + zoom, cubic interpolation (Alg 3.2, 3.3) | tests, reusable components | [ ] |
| 6 | Newton with Hessian modification (Alg 6.2) + Cholesky with added identity (Alg 6.3) | write your own Cholesky | [ ] |
| 7 | Linear CG + preconditioned CG (Alg 5.2, 5.3), Hilbert matrices (Ex 5.1) | matrix-free operators | [ ] |
| 8 | Nonlinear CG: FR, PR+, restarts (Alg 5.4) | strategy pattern / templates | [ ] |
| 9 | BFGS (Alg 8.1) | Eigen rank-2 updates, aliasing | [ ] |
| 10 | Trust-region framework, Cauchy point, dogleg (Alg 4.1, 4.2) | class design | [ ] |
| 11 | CG–Steihaug (Alg 4.3); optional Newton–CG line search (Alg 6.1) | reuse Day 7 CG | [ ] |
| 12 | Exact trust region, Moré–Sorensen (Alg 4.4) | the hard case, numerical care | [ ] |
| 13 | SR1 trust region (Alg 8.2) | — | [ ] |
| 14 | L-BFGS two-loop (Alg 9.1, 9.2), n ≥ 1000 | ring buffer / `std::deque`, profiling, `-O2` vs `-O0` | [ ] |
| 15 | Forward-mode automatic differentiation with dual numbers (Ch 7.2), connected to earlier solvers | **templates + operator overloading** | [ ] |
| 16 | Gauss–Newton + Levenberg–Marquardt, curve fitting (Ch 10) | — | [ ] |
| 17 | Nonlinear equations: Newton, Broyden, line-search Newton (Alg 11.1, 11.3, 11.4) | — | [ ] |
| 18 | Revised simplex with Phase I (Proc 13.1) | index-set bookkeeping | [ ] |
| 19 | Mehrotra predictor–corrector LP (Alg 14.3); compare with Day 18 | — | [ ] |
| 20 | Equality-constrained QP: KKT, null-space, Schur complement (Ch 16.1–16.2) | — | [ ] |
| 21 | Active-set convex QP (Alg 16.1) | — | [ ] |
| 22 | Gradient projection for bound-constrained QP (Alg 16.2) | — | [ ] |
| 23 | Quadratic penalty + log-barrier (Framework 17.1, 17.2) | — | [ ] |
| 24 | Augmented Lagrangian / LANCELOT (Alg 17.4), using the Day 22 solver | composing your own modules | [ ] |
| 25 | **Final:** line-search SQP with damped BFGS (Alg 18.3 + Proc 18.2) | — | [ ] |

**Bonus (Dec 26–31):** generalized Cauchy point (Alg 4.5), trust-region method for nonlinear equations (Alg 11.5 + Proc 11.6), long-step path-following (Alg 14.2), modified Cholesky (Alg 6.5), trust-region SQP (Alg 18.6), second-order correction / watchdog (Alg 18.7, 18.8), reverse-mode AD.

## CMake primer (what I'll be typing)

The mental model: CMake **generates** a build system (Makefiles or Ninja) from `CMakeLists.txt` files. Things you build are **targets**: `add_library`, `add_executable`. Properties such as include paths and link dependencies attach to targets and pass on to other targets through `target_link_libraries`.
- `PUBLIC`: applies to this target and to anything that links it.
- `PRIVATE`: applies to this target only.
- `INTERFACE`: applies only to targets that link it.

**Build commands** (run from the repo root):
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug   # configure (once, or after editing CMakeLists)
cmake --build build -j                          # compile everything
./build/day04/day04                             # run one day
ctest --test-dir build --output-on-failure      # run tests (if registered with add_test)
```
- Use `-DCMAKE_BUILD_TYPE=Release` for timing runs (Eigen is very slow in Debug).
- Add `-DCMAKE_EXPORT_COMPILE_COMMANDS=ON` so VS Code (clangd/C++ extension) finds the headers.

**Top-level `CMakeLists.txt`, the pieces it needs:**
- `cmake_minimum_required(VERSION 3.20)` and `project(AdventOfOptimization CXX)`
- `set(CMAKE_CXX_STANDARD 20)` and `set(CMAKE_CXX_STANDARD_REQUIRED ON)`
- `find_package(Eigen3 REQUIRED NO_MODULE)` (no version: Homebrew has Eigen 5.x, and asking for 3.4 rejects it) → gives the imported target `Eigen3::Eigen`
- warnings: `add_compile_options(-Wall -Wextra -Wpedantic)`
- `enable_testing()`
- `add_subdirectory(common)`, then one `add_subdirectory(dayNN)` per day

**`common/CMakeLists.txt`:**
- `add_library(aoo_common src/....cpp)` (or `INTERFACE` if it is header-only)
- `target_include_directories(aoo_common PUBLIC include)`
- `target_link_libraries(aoo_common PUBLIC Eigen3::Eigen)`

**`dayNN/CMakeLists.txt`:**
- `add_executable(dayNN main.cpp)`
- `target_link_libraries(dayNN PRIVATE aoo_common)`. Eigen comes along automatically because it is PUBLIC on `aoo_common`.
- optionally `add_test(NAME dayNN COMMAND dayNN)`. ctest treats a non-zero exit code as a failure.

**Common pitfalls:**
- Editing a CMakeLists → just rebuild; `cmake --build` re-runs configure itself.
- Stale or odd state → `rm -rf build` and configure again.
- "Eigen3 not found" → `brew install eigen`; Homebrew's prefix is normally found automatically. If not, add `-DCMAKE_PREFIX_PATH=/opt/homebrew`.
- Header-only code (templates) must live in `.hpp`, not `.cpp`.

## Edition notes
The 2nd edition (2006, Springer Series in Operations Research) is the standard reference and covers more:
- a derivative-free chapter (Nelder–Mead, model-based methods);
- a full nonlinear interior-point chapter (Ch 19);
- reorganized chapters: derivatives become Ch 8, quasi-Newton Ch 6, large-scale Ch 7.

If I get a copy (e.g. through a university library via SpringerLink), add these days:
- Nelder–Mead (2nd ed. Alg 9.5) as a bonus day;
- nonlinear interior point (2nd ed. Alg 19.1/19.2) as the new final boss.

Then ask Claude to remap the numbers in this table from the new PDF.

## Progress log
<!-- One line per session: date, what got done, what's next, open questions. -->
- 2026-12-03: Plan written. Next: Day 3 setup (install Eigen, write CMake skeleton + Problem interface + Rosenbrock + FD checker).
