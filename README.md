# Adaptive Quiz Engine

A C++17 terminal quiz with 120 questions split evenly across Easy, Medium and Hard. Topics include C++, algorithms, data structures and general knowledge. Each round draws up to ten distinct questions and shows the correct answer after each attempt.

## Build and run

Install a C++17 compiler with filesystem support, CMake 3.16+ and a native build tool. On macOS with Homebrew, install CMake with `brew install cmake` if needed. From the repository root run

```sh
cmake -S . -B build
cmake --build build
./build/quiz
```

The default bank is `data/questions.txt` from the repository root or `questions.txt` from the build directory. Use A–D in either case. Q abandons a round without saving.

## How adaptation works

Each session starts at Easy. Two consecutive correct answers raise the target one level. Two consecutive misses lower it. A different outcome starts a new run. Each pair resets the counter, including at the limits. For example, four hits in a row give Easy, Easy, Medium, Medium and then Hard for question five.

The engine shuffles a separate vector for each level once per round. It removes each drawn question. If the target pile is empty, it uses the closest available level, choosing the easier one on a tie. The summary records the levels actually played.

Each hit earns one point. The summary reports score, accuracy and longest correct streak. Completed rounds append to `leaderboard.tsv` in the working directory. The top ten rank by correct answers, then fewer attempts, then earlier entry. All banks share this local leaderboard. Malformed score rows are skipped.

## Import a bank

Choose **3** and enter a file path, or start with `./build/quiz data/example.txt`. Use one pipe-separated question per line with no header.

```text
Easy|What is the capital of France?|Paris|London|Rome|Madrid|A
```

Use Easy, Medium or Hard, a unique prompt, four distinct choices in A–D order and a key A–D. Fields cannot contain pipes or embedded control characters. Blank lines are ignored. A short bank produces a shorter round. A successful import replaces the active bank until exit. A failed import leaves it unchanged.

## Example round

With the example file, select 1 and enter Lin.

```text
[1/1] Easy  |  Score 0  |  Streak 0
What is the capital of France?
  A. Paris
  B. London
  C. Rome
  D. Madrid
Answer (A-D, Q to abandon) > a
Correct! A. Paris

ROUND COMPLETE  |  Lin
Score 1/1  |  Accuracy 100.0%  |  Best streak 1
Levels played > Easy
Score saved.
```

## Architecture and tests

The CMake targets use the C++ standard library and CTest, with no external runtime dependencies.

| Path | Responsibility |
| --- | --- |
| src/main.cpp | Menus, round loop and feedback |
| src/engine.hpp | Question and result types, class interfaces |
| src/engine.cpp | Deck, session statistics, adaptation and input checks |
| src/files.cpp | Bank validation and leaderboard I/O |
| data/ | Default bank and one-question example |
| tests/tests.cpp | Seven test groups covering engine behavior, files, input and bank counts |
| main.cpp | Original standalone quiz, excluded from CMake |

After building, run the tests from the repository root.

```sh
(cd build && ctest --output-on-failure)
```

See the [walkthrough and interview exercises](WALKTHROUGH.md).
