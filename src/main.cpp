#include "engine.hpp"
#include <algorithm>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace {
using namespace quiz;

bool read(const std::string& prompt, std::string& value) {
    std::cout << prompt;
    if (!std::getline(std::cin, value)) return false;
    value = trim(value);
    return true;
}

void play(const std::vector<Question>& bank, const Leaderboard& board) {
    if (bank.empty()) {
        std::cout << "Import a question bank first.\n";
        return;
    }
    std::string input, name;
    do {
        if (!read("Player name (1-24 printable ASCII characters) > ", name)) return;
    } while (!validName(name));

    std::mt19937 random(std::random_device{}());
    Deck deck(bank, random);
    Session session;
    const int total = std::min<std::size_t>(10, bank.size());
    for (int i = 1; i <= total; ++i) {
        auto q = deck.draw(session.next());
        if (!q) throw std::logic_error("No questions remaining");
        std::cout << "\n[" << i << "/" << total << "] " << labels[index(q->level)]
                  << "  |  Score " << session.score() << "  |  Streak "
                  << session.currentStreak() << "\n" << q->prompt << '\n';
        for (int j = 0; j < 4; ++j)
            std::cout << "  " << "ABCD"[j] << ". " << q->choices[j] << '\n';
        std::optional<char> choice;
        while (!choice) {
            if (!read("Answer (A-D, Q to abandon) > ", input)) return;
            if (input == "q" || input == "Q") return;
            choice = answer(input);
            if (!choice) std::cout << "Enter one letter from A to D.\n";
        }
        bool hit = *choice == q->key;
        session.record(q->level, hit);
        std::cout << (hit ? "Correct! " : "Incorrect. Answer: ")
                  << q->key << ". " << q->choices[q->key - 'A'] << '\n';
    }
    std::cout << "\nROUND COMPLETE  |  " << name << "\nScore " << session.score()
              << "/" << total << "  |  Accuracy " << std::fixed << std::setprecision(1)
              << session.accuracy() << "%  |  Best streak " << session.bestStreak()
              << "\nLevels played";
    for (auto level : session.progression()) std::cout << " > " << labels[index(level)];
    std::cout << '\n';
    board.save({name, session.score(), total});
    std::cout << "Score saved.\n";
}

void show(const Leaderboard& board) {
    auto rows = board.ranked();
    std::cout << "\nLEADERBOARD  |  Top 10 by correct answers\n";
    if (rows.empty()) std::cout << "No scores yet.\n";
    int rank = 0;
    for (const auto& r : rows) {
        std::cout << std::setw(2) << ++rank << "  " << std::left << std::setw(26)
                  << r.name << std::right << r.score << "/" << r.total << '\n';
        if (rank == 10) break;
    }
}
}

int main(int argc, char** argv) {
    quiz::Leaderboard board("leaderboard.tsv");
    std::vector<quiz::Question> bank;
    try {
        std::string file = argc > 1 ? argv[1] :
            (std::filesystem::exists("data/questions.txt") ? "data/questions.txt" : "questions.txt");
        bank = quiz::loadBank(file);
    } catch (const std::exception& e) {
        std::cout << e.what() << '\n';
    }
    std::string line;
    while (std::cin) {
        std::cout << "\n=== ADAPTIVE QUIZ ===  " << bank.size() << " questions\n"
                     "1  Play up to 10 questions\n2  Leaderboard\n3  Import bank\n4  Exit\n";
        if (!read("Choose > ", line) || line == "4") break;
        try {
            if (line == "1") play(bank, board);
            else if (line == "2") show(board);
            else if (line == "3") {
                if (read("Bank path (blank to cancel) > ", line) && !line.empty())
                    bank = quiz::loadBank(line);
            } else std::cout << "Choose 1, 2, 3 or 4.\n";
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << '\n';
        }
    }
}
