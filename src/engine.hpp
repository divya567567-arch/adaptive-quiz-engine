#pragma once
#include <array>
#include <optional>
#include <random>
#include <string>
#include <vector>

namespace quiz {
enum class Level { Easy, Medium, Hard };
inline constexpr std::array<const char*, 3> labels{"Easy", "Medium", "Hard"};
constexpr int index(Level level) { return static_cast<int>(level); }

struct Question {
    Level level;
    std::string prompt;
    std::array<std::string, 4> choices;
    char key;
};

class Deck {
    std::array<std::vector<Question>, 3> piles;
public:
    Deck(const std::vector<Question>& bank, std::mt19937& random);
    std::optional<Question> draw(Level target);
};

class Session {
    Level target = Level::Easy;
    int trend = 0;
    int hits = 0, streak = 0, best = 0;
    std::vector<Level> history;
public:
    void record(Level played, bool correct);
    Level next() const { return target; }
    int score() const { return hits; }
    int currentStreak() const { return streak; }
    int bestStreak() const { return best; }
    const std::vector<Level>& progression() const { return history; }
    double accuracy() const;
};

struct Result {
    std::string name;
    int score, total;
};
std::string trim(const std::string& line);
bool validName(const std::string& name);
std::optional<char> answer(const std::string& line);
std::vector<Question> loadBank(const std::string& path);

class Leaderboard {
    std::string path;
public:
    explicit Leaderboard(const std::string& file) : path(file) {}
    void save(const Result& result) const;
    std::vector<Result> ranked() const;
};
}
