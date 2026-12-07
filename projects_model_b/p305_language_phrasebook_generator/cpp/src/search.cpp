#include "common.hpp"
using namespace std;
using namespace engine;

struct Ranked {
    string id;
    i64 score = 0;
    int phrases = 0;
    int level = 0;
};

vector<string> engine::build_leaderboard(const Registry& registry, int top,
                                         const string& category, int level) {
    vector<Ranked> ranked;
    for (const string& id : registry.ids()) {
        const Book* book = registry.get(id);
        if (book == nullptr) continue;
        if (level != 0 && book->level != level) continue;
        if (!category.empty()) {
            bool match = false;
            for (const Phrase& phrase : book->phrases) {
                if (phrase.category == category) match = true;
            }
            if (!match) continue;
        }
        int attempts = 0;
        int correct = 0;
        for (const Phrase& phrase : book->phrases) {
            attempts += phrase.attempts;
            correct += phrase.correct;
        }
        ranked.push_back({id, mastery_bp(correct, attempts),
                          static_cast<int>(book->phrases.size()), book->level});
    }
    sort(ranked.begin(), ranked.end(), [](const Ranked& left, const Ranked& right) {
        if (left.score != right.score) return left.score > right.score;
        if (left.phrases != right.phrases) return left.phrases > right.phrases;
        if (left.level != right.level) return left.level > right.level;
        return left.id < right.id;
    });
    vector<string> lines;
    int visible = min(top, static_cast<int>(ranked.size()));
    for (int index = 0; index < visible; ++index) {
        const Ranked& row = ranked[index];
        lines.push_back("TOP " + to_string(index + 1) + " " + row.id +
                        " mastery=" + to_string(row.score) +
                        " phrases=" + to_string(row.phrases) +
                        " level=" + to_string(row.level));
    }
    vector<i64> scores;
    for (const Ranked& row : ranked) scores.push_back(row.score);
    lines.push_back(summary_line(scores));
    return lines;
}
