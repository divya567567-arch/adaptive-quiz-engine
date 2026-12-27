#include "engine.hpp"
#include <algorithm>
#include <cctype>
#include <utility>

namespace quiz {
Deck::Deck(const std::vector<Question>& bank, std::mt19937& random) {
    for (const auto& q : bank) piles[index(q.level)].push_back(q);
    for (auto& pile : piles) std::shuffle(pile.begin(), pile.end(), random);
}

std::optional<Question> Deck::draw(Level target) {
    // Try the closest available level, preferring the easier one on ties.
    for (int distance = 0; distance <= 2; ++distance) {
        for (int i : {index(target) - distance, index(target) + distance}) {
            if (i < 0 || i > 2 || piles[i].empty()) continue;
            Question q = std::move(piles[i].back());
            piles[i].pop_back();
            return q;
        }
    }
    return std::nullopt;
}

void Session::record(Level played, bool correct) {
    history.push_back(played);
    if (correct) {
        ++hits;
        best = std::max(best, ++streak);
        trend = std::max(0, trend) + 1;
    } else {
        streak = 0;
        trend = std::min(0, trend) - 1;
    }
    if (trend == 2 || trend == -2) {
        int step = trend > 0 ? 1 : -1;
        target = static_cast<Level>(std::clamp(index(target) + step, 0, 2));
        trend = 0;
    }
}

double Session::accuracy() const {
    return history.empty() ? 0.0 : 100.0 * hits / history.size();
}

std::string trim(const std::string& line) {
    auto start = line.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return {};
    return line.substr(start, line.find_last_not_of(" \t\r\n") - start + 1);
}

bool validName(const std::string& name) {
    return !trim(name).empty() && name.size() <= 24 &&
        std::all_of(name.begin(), name.end(), [](unsigned char c) {
            return c >= 32 && c <= 126;
        });
}

std::optional<char> answer(const std::string& line) {
    auto token = trim(line);
    if (token.size() != 1) return std::nullopt;
    char letter = std::toupper(static_cast<unsigned char>(token.front()));
    if (letter < 'A' || letter > 'D') return std::nullopt;
    return letter;
}
}
