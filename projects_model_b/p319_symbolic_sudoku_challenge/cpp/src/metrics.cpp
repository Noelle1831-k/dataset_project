#include "common.hpp"
using namespace std;
using namespace engine;

static int difficulty_bonus(const string &difficulty) {
    if (difficulty == "HARD") return 800;
    if (difficulty == "MEDIUM") return 500;
    return 300;
}

int engine::progress_percent(int filled) { return (filled * 100) / 81; }

int engine::calculate_score(int filled, const string &difficulty, int moves,
                            int hints, int undos, bool solved) {
    int raw = filled * 10 + difficulty_bonus(difficulty);
    if (solved) raw += 1000;
    raw -= moves * 2 + hints * 15 + undos * 5;
    return max(0, raw);
}

string engine::format_check(const char *status, int filled, int errors, int candidates, int score) {
    return "CHECK status=" + string(status) + " filled=" + to_string(filled) +
           " errors=" + to_string(errors) + " candidates=" + to_string(candidates) +
           " score=" + to_string(score);
}

string engine::format_stats(const string &difficulty, int filled, int errors, int candidates,
                            int moves, int hints, int undos, int score, bool solved) {
    string label = difficulty;
    transform(label.begin(), label.end(), label.begin(), [](char ch) { return static_cast<char>(tolower(static_cast<unsigned char>(ch))); });
    return "STATS difficulty=" + label + " filled=" + to_string(filled) +
           " empty=" + to_string(81 - filled) + " errors=" + to_string(errors) +
           " candidates=" + to_string(candidates) + " moves=" + to_string(moves) +
           " hints=" + to_string(hints) + " undos=" + to_string(undos) +
           " progress=" + to_string(progress_percent(filled)) + " score=" + to_string(score) +
           " solved=" + to_string(solved ? 1 : 0);
}
