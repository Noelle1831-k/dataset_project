#include "app.hpp"

#include <algorithm>

int medianOf(vector<int> values) {
    sort(values.begin(), values.end());
    int n = static_cast<int>(values.size());
    if (n == 0) {
        return 0;
    }
    if (n % 2 == 1) {
        return values[n / 2];
    }
    return (values[n / 2 - 1] + values[n / 2]) / 2;
}

const Roll *bestRoll(const vector<Roll> &rolls) {
    if (rolls.empty()) {
        return NULL;
    }
    const Roll *best = &rolls[0];
    for (int i = 1; i < static_cast<int>(rolls.size()); i += 1) {
        if (better(rolls[i], *best)) {
            best = &rolls[i];
        }
    }
    return best;
}

string runStats(State &st, const vector<string> &toks) {
    if (!st.ready) {
        return fail("E_STATE");
    }
    if (toks.size() != 1) {
        return fail("E_ARGS");
    }
    const vector<Roll> &rolls = st.rolls;
    int count = static_cast<int>(rolls.size());
    int diceTotal = 0;
    int sumTotal = 0;
    int sumScore = 0;
    for (int i = 0; i < count; i += 1) {
        diceTotal += static_cast<int>(rolls[i].dice.size());
        sumTotal += rolls[i].total;
        sumScore += rolls[i].score;
    }
    int mean = 0;
    if (count > 0) {
        mean = sumTotal / count;
    }
    vector<int> totals;
    for (int i = 0; i < count; i += 1) {
        totals.push_back(rolls[i].total);
    }
    int med = medianOf(totals);
    const Roll *top = bestRoll(rolls);
    int bestId = 0;
    int maxTotal = 0;
    if (top != NULL) {
        bestId = top->id;
        maxTotal = top->total;
    }
    int minTotal = 0;
    if (count > 0) {
        minTotal = rolls[0].total;
        for (int i = 0; i < count; i += 1) {
            if (rolls[i].total < minTotal) {
                minTotal = rolls[i].total;
            }
        }
    }
    return "STATS rolls=" + to_string(count) + " dice=" + to_string(diceTotal) +
           " sum=" + to_string(sumTotal) + " mean=" + to_string(mean) +
           " median=" + to_string(med) + " max=" + to_string(maxTotal) +
           " min=" + to_string(minTotal) + " score=" + to_string(sumScore) +
           " best=" + to_string(bestId) + " undos=" + to_string(st.undos) +
           " dice_count=" + to_string(st.dice) + " sides=" + to_string(st.sides) +
           " next=" + to_string(st.nextId);
}
