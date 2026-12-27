#include "engine.hpp"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <set>
#include <sstream>
#include <stdexcept>

namespace quiz {
namespace {
std::string normalized(std::string s) {
    for (char& c : s)
        if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
    return s;
}

std::vector<std::string> split(const std::string& line, char separator) {
    std::vector<std::string> fields;
    std::size_t start = 0;
    while (true) {
        auto end = line.find(separator, start);
        fields.push_back(trim(line.substr(start, end - start)));
        if (end == std::string::npos) return fields;
        start = end + 1;
    }
}

bool valid(const Result& r) {
    return validName(r.name) && r.total > 0 && r.total <= 10 &&
           r.score >= 0 && r.score <= r.total;
}
}

std::vector<Question> loadBank(const std::string& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Cannot open " + path);
    std::vector<Question> bank;
    std::set<std::string> prompts;
    std::string line;
    int number = 0;
    while (std::getline(file, line)) {
        ++number;
        if (trim(line).empty()) continue;
        auto fail = [&](const std::string& reason) {
            throw std::runtime_error(path + " line " + std::to_string(number) + " - " + reason);
        };
        auto f = split(line, '|');
        if (f.size() != 7) fail("expected seven fields");
        for (const auto& field : f) {
            if (field.empty() || std::any_of(field.begin(), field.end(),
                    [](unsigned char c) { return c < 32 || c == 127; }))
                fail("empty field or control character");
        }
        auto level = std::find(labels.begin(), labels.end(), f[0]);
        if (level == labels.end()) fail("unknown difficulty");
        auto key = answer(f[6]);
        if (!key) fail("expected key A-D");
        if (!prompts.insert(normalized(f[1])).second) fail("duplicate prompt");
        std::set<std::string> choices;
        for (int i = 2; i <= 5; ++i)
            if (!choices.insert(normalized(f[i])).second) fail("duplicate choice");
        bank.push_back({static_cast<Level>(level - labels.begin()), f[1],
                        {f[2], f[3], f[4], f[5]}, *key});
    }
    if (file.bad()) throw std::runtime_error("Read failed for " + path);
    if (bank.empty()) throw std::runtime_error("Empty bank - " + path);
    return bank;
}

void Leaderboard::save(const Result& r) const {
    if (!valid(r)) throw std::invalid_argument("Invalid result");
    std::ofstream out(path, std::ios::app);
    // A leading newline also separates a previous interrupted write.
    out << '\n' << r.name << '\t' << r.score << '\t' << r.total << '\n';
    out.close();
    if (!out) throw std::runtime_error("Could not save score to " + path);
}

std::vector<Result> Leaderboard::ranked() const {
    if (!std::filesystem::exists(path)) return {};
    std::ifstream in(path);
    if (!in) throw std::runtime_error("Cannot read " + path);
    std::vector<Result> rows;
    std::string line;
    while (std::getline(in, line)) {
        auto f = split(line, '\t');
        if (f.size() != 3) continue;
        Result r{f[0], 0, 0};
        char extra;
        std::istringstream score(f[1]), total(f[2]);
        if ((score >> r.score) && !(score >> extra) &&
            (total >> r.total) && !(total >> extra) && valid(r))
            rows.push_back(r);
    }
    if (in.bad()) throw std::runtime_error("Read failed for " + path);
    std::stable_sort(rows.begin(), rows.end(), [](const Result& a, const Result& b) {
        if (a.score != b.score) return a.score > b.score;
        return a.total < b.total;
    });
    return rows;
}
}
