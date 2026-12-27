#include "engine.hpp"
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <set>
#include <stdexcept>

using namespace quiz;
namespace fs = std::filesystem;
constexpr auto E = Level::Easy, M = Level::Medium, H = Level::Hard;

#define CHECK(test) do { if (!(test)) throw std::runtime_error(#test); } while (false)

template<class F>
void expectError(F action) {
    try { action(); }
    catch (const std::runtime_error&) { return; }
    throw std::runtime_error("Expected an error");
}

void adaptive() {
    Session s;
    CHECK(s.next() == E);
    for (int i = 0; i < 6; ++i) s.record(E, false);
    CHECK(s.next() == E);
    s.record(E, true);
    CHECK(s.next() == E);
    s.record(E, true);
    CHECK(s.next() == M);
    s.record(M, false);
    s.record(M, true);
    CHECK(s.next() == M);
    s.record(M, true);
    CHECK(s.next() == H);
    for (int i = 0; i < 6; ++i) s.record(H, true);
    CHECK(s.next() == H);
    s.record(H, false);
    CHECK(s.next() == H);
    s.record(H, false);
    CHECK(s.next() == M);
    s.record(M, false);
    s.record(M, false);
    CHECK(s.next() == E);
}

void selection() {
    std::mt19937 rng(42);
    auto bank = loadBank("questions.txt");
    Deck deck(bank, rng);
    std::set<std::string> seen;
    for (int i = 0; i < 120; ++i) {
        auto q = deck.draw(M);
        CHECK(q && seen.insert(q->prompt).second);
        CHECK(q->level == (i < 40 ? M : i < 80 ? E : H));
    }
    CHECK(!deck.draw(E));
    Deck sparse({bank.back()}, rng);
    CHECK(sparse.draw(E).value().level == H);
    CHECK(!sparse.draw(H));
}

void scoring() {
    Session s;
    CHECK(s.accuracy() == 0);
    s.record(H, true);
    s.record(H, true);
    s.record(M, false);
    CHECK(s.score() == 2 && s.bestStreak() == 2 && s.currentStreak() == 0);
    CHECK(std::abs(s.accuracy() - 200.0/3) < 0.001);
    CHECK(s.progression() == std::vector<Level>({H,H,M}));
}

void parsing() {
    std::string path = "test-bank.txt";
    std::string good = "Easy|Capital?|Paris|Rome|Berlin|Madrid|a\r\n";
    std::vector<std::string> bad = {"", "  \n", "Easy|short", "Low|Q|a|b|c|d|A",
        "Easy|Q|a|b|c|d|Z", "Easy|Q|a|b|c|d|A|", "Easy|Q|a|A|c|d|B",
        "Easy|Q||b|c|d|A", good + good, good + "broken"};
    expectError([] { loadBank("missing/bank.txt"); });
    for (const auto& row : bad) {
        std::ofstream(path) << row;
        expectError([&] { loadBank(path); });
    }
    std::ofstream(path) << "\n" << good;
    auto bank = loadBank(path);
    CHECK(bank.size() == 1 && bank[0].key == 'A');
}

void input() {
    CHECK(answer(" b ") == 'B' && answer("D") == 'D');
    CHECK(!answer("") && !answer("AB") && !answer("1") && !answer("e"));
    CHECK(validName("Ada Lovelace") && !validName("  ") && !validName("x\ty"));
    CHECK(!validName(std::string(25, 'a')));
}

void leaderboard() {
    std::string path = "test-scores.tsv";
    std::ofstream(path) << "broken\nX\t11\t10\nY\t1x\t2";
    Leaderboard board(path);
    CHECK(board.ranked().empty());
    board.save({"Ada L", 3, 10});
    board.save({"Bo", 5, 10});
    board.save({"Cy", 3, 5});
    auto rows = Leaderboard(path).ranked();
    CHECK(rows.size() == 3 && rows[0].name == "Bo" && rows[1].name == "Cy");
    CHECK(rows[2].name == "Ada L" && rows[2].score == 3);
    Leaderboard missing("missing/scores.tsv");
    CHECK(missing.ranked().empty());
    expectError([&] { missing.save({"Ada", 1, 1}); });
}

void bank() {
    std::array<int, 3> counts{};
    std::set<std::string> prompts;
    for (const auto& q : loadBank("questions.txt")) {
        ++counts[index(q.level)];
        CHECK(prompts.insert(q.prompt).second);
    }
    CHECK(prompts.size() == 120);
    for (int count : counts) CHECK(count == 40);
}

int main(int argc, char** argv) {
    if (argc != 2) return 1;
    std::string group = argv[1];
    try {
        if (group == "adaptive") adaptive();
        else if (group == "selection") selection();
        else if (group == "scoring") scoring();
        else if (group == "parsing") parsing();
        else if (group == "input") input();
        else if (group == "leaderboard") leaderboard();
        else if (group == "bank") bank();
        else return 1;
    } catch (const std::exception& e) {
        std::cerr << group << " failed: " << e.what() << '\n';
        return 1;
    }
}
