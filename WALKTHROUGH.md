# Tracing one round

## 1. Follow a card

A vector is a sequence with a first and a last element. Run this small example in a separate file with a C++17 compiler.

```cpp
#include <iostream>
#include <vector>
int main() {
    std::vector<char> cards{'A', 'B', 'C'};
    std::cout << cards.back() << '\n';
    cards.pop_back();
    std::cout << cards.back() << '\n';
}
```

The output is C, then B. The first call reads C. Removing C leaves A and B. The second call reads B. Calling either operation on an empty vector would be invalid, so Deck checks first.

In the game, Deck copies questions from the bank into piles. It moves the last question into a local variable before removing the element. Keeping a reference to the removed element would leave a dangling reference. An empty std::optional means there is nothing left to draw.

**Exercise** Predict the two outputs if you replace C with D and remove the pop_back line. Run the example to check.

## 2. Trace the state

Session owns the counters. Its record method updates them together. Positive trend values count hits and negative values count misses. A completed pair resets the trend, while the correct streak can continue across promotions.

| Answer | Target before | Trend after | Target after | Correct streak |
| --- | --- | --- | --- | --- |
| Hit | Easy | 1 | Easy | 1 |
| Hit | Easy | 0 | Medium | 2 |
| Miss | Medium | -1 | Medium | 0 |
| Hit | Medium | 1 | Medium | 1 |
| Hit | Medium | 0 | Hard | 2 |

The score is 4/5. Multiplying by 100.0 before dividing uses floating-point arithmetic, giving 80%. Read-only methods such as score() are const, so the compiler prevents them from changing ordinary session fields.

**Exercise** Add two misses to the table. Check your prediction against adaptive() in tests/tests.cpp.

## 3. Follow a file

loadBank builds a temporary vector. A malformed row throws an exception before assignment to the active bank. The menu catches it and reports the line. For leaderboard reads, each row is independent, so a damaged row can be skipped. Appending preserves older results across launches.

**Exercise** Import data/example.txt, then try importing a missing file. Start a round and check which question appears.

## Interview practice

**Why shuffle once?** Grouping and shuffling n questions take linear time and linear extra storage for fixed-size records. Each draw checks a bounded number of piles and removes the last element in constant time. Copying the bank simplifies ownership. For very large banks I would shuffle indices instead.

**Why use two consecutive outcomes?** One mistake cannot demote the player. A short run changes difficulty quickly and is easy to test. Alternating answers can keep the target unchanged indefinitely. I would evaluate a sliding window if that became a problem.

**How do you test random selection?** Inject a seeded random engine and check invariants such as uniqueness, fallback order and exhaustion. Avoid requiring one specific shuffle order across standard libraries.

**What does const std::vector<Question>& mean?** The constructor reads the caller's vector through a reference, avoiding an extra parameter copy. It deliberately copies individual questions into its own piles so the original can be reused.

**How would the leaderboard scale?** Reading and sorting every valid row uses linear memory and typically O(n log n) comparisons. A bounded heap could retain only ten rows. Separate rankings by bank and round length would make comparisons fairer. The current file assumes a single local writer.
