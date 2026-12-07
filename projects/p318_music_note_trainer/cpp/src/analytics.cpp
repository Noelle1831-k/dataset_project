#include "app.hpp"

#include <string>

using namespace std;

struct Totals {
    int exercises;
    long long attempts;
    long long correct;
    long long difficultySum;
};

static Totals computeTotals(const Store &store) {
    Totals result = {0, 0, 0, 0};
    for (size_t index = 0; index < store.items.size(); ++index) {
        const Exercise &item = store.items[index];
        result.exercises += 1;
        result.attempts += item.attempts;
        result.correct += item.correct;
        result.difficultySum += item.difficulty;
    }
    return result;
}

string formatRankRow(const Exercise &item) {
    return to_string(item.id) + " " + to_string(item.attempts) + " "
        + to_string(item.correct) + " " + to_string(accuracyBp(item)) + " "
        + to_string(item.difficulty);
}

string statsLine(const Store &store) {
    Totals data = computeTotals(store);
    long long accuracy = 0;
    if (data.attempts > 0) {
        accuracy = (data.correct * 10000) / data.attempts;
    }
    long long average = 0;
    if (data.exercises > 0) {
        average = (data.difficultySum * 100) / data.exercises;
    }
    return "STATS exercises=" + to_string(data.exercises)
        + " attempts=" + to_string(data.attempts)
        + " correct=" + to_string(data.correct)
        + " accuracy_bp=" + to_string(accuracy)
        + " avg_diff_cx=" + to_string(average);
}
