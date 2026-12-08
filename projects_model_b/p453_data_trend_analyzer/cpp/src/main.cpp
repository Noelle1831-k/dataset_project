#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

namespace {

const i64 PERIOD_MIN = 1;
const i64 PERIOD_MAX = 1000000000;
const i64 VALUE_MIN = -1000000000;
const i64 VALUE_MAX = 1000000000;
const i64 WINDOW_MAX = 64;
const i64 TOPK_MIN = 1;
const i64 TOPK_MAX = 20;

string lowerText(string text) {
    for (char &ch : text) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return text;
}

bool knownMetric(const string &metric) {
    return metric == "growth" || metric == "volatility" || metric == "mean";
}

string dispatch(OperationEngine &engine, const vector<string> &words) {
    const string &command = words[0];
    if (command == "REGISTER") {
        return engine.registerSeries(words[1], words[2]);
    }
    if (command == "APPEND") {
        i64 period = 0;
        i64 value = 0;
        if (!parseI64(words[2], PERIOD_MIN, PERIOD_MAX, period)
            || !parseI64(words[3], VALUE_MIN, VALUE_MAX, value)) {
            return "ERR BADINT";
        }
        return engine.append(words[1], period, value);
    }
    if (command == "REMOVE") {
        if (words.size() == 2) { return engine.remove(words[1], false, 0); }
        i64 period = 0;
        if (!parseI64(words[2], PERIOD_MIN, PERIOD_MAX, period)) {
            return "ERR BADINT";
        }
        return engine.remove(words[1], true, period);
    }
    if (command == "TREND") {
        i64 window = 0;
        if (words.size() == 3) {
            if (!parseI64(words[2], 2, WINDOW_MAX, window)) {
                return "ERR BADINT";
            }
        }
        return engine.trend(words[1], window);
    }
    if (command == "RANK") {
        string metric = lowerText(words[1]);
        if (!knownMetric(metric)) { return "ERR ARG"; }
        i64 topk = 5;
        if (words.size() == 3) {
            if (!parseI64(words[2], TOPK_MIN, TOPK_MAX, topk)) {
                return "ERR BADINT";
            }
        }
        vector<Ranked> ranked = rankSeries(engine.registry().series(), metric, topk);
        vector<string> lines = renderRank(ranked, metric);
        string result;
        for (const string &line : lines) {
            if (!result.empty()) { result += "\n"; }
            result += line;
        }
        return result;
    }
    if (command == "REPORT") {
        Series *series = engine.registry().get(words[1]);
        if (series == nullptr) { return "ERR NOTFOUND"; }
        return renderReport(*series);
    }
    if (command == "ROLLBACK") {
        i64 steps = 0;
        if (!parseI64(words[1], 0, 1000000, steps)) { return "ERR BADINT"; }
        return engine.rollback(steps);
    }
    return "ERR CMD";
}

}  // namespace

int main() {
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        Tokens tokens = splitLine(line);
        if (!tokens.valid) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        if (tokens.empty) { continue; }
        string error = shapeError(tokens.words);
        if (!error.empty()) {
            cout << error << "\n";
            continue;
        }
        if (tokens.words[0] == "EXIT" || tokens.words[0] == "QUIT") { break; }
        cout << dispatch(engine, tokens.words) << "\n";
    }
    return 0;
}
