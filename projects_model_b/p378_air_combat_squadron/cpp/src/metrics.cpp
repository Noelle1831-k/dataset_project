#include "../src/common.hpp"
using namespace std;
namespace engine {

Summary summarize(const vector<i64>& values) {
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    Summary result;
    result.count = static_cast<i64>(ordered.size());
    if (ordered.empty()) return result;
    for (i64 value : ordered) result.total += value;
    result.mean = result.total / result.count;
    if (result.count % 2 == 1) {
        result.median = ordered[static_cast<size_t>(result.count / 2)];
    } else {
        i64 left = ordered[static_cast<size_t>(result.count / 2 - 1)];
        i64 right = ordered[static_cast<size_t>(result.count / 2)];
        result.median = (left + right) / 2;
    }
    size_t p90 = static_cast<size_t>((9 * result.count + 9) / 10 - 1);
    result.p90 = ordered[p90];
    return result;
}

vector<string> reportLines(const Repository& repo) {
    vector<i64> scores;
    i64 sorties = 0;
    string top = "NONE";
    i64 best = -1;
    for (const auto& entry : repo.units) {
        const Unit& unit = entry.second;
        scores.push_back(unit.score);
        sorties += unit.sorties;
        if (unit.score > best || (unit.score == best && (top == "NONE" || unit.ident < top))) {
            best = unit.score;
            top = unit.ident;
        }
    }
    Summary stats = summarize(scores);
    auto counts = repo.counts();
    string line = "REPORT units=" + to_string(stats.count)
        + " active=" + to_string(counts.at("ACTIVE"))
        + " damaged=" + to_string(counts.at("DAMAGED"))
        + " down=" + to_string(counts.at("DOWN"))
        + " total_score=" + to_string(stats.total)
        + " mean=" + to_string(stats.mean) + " median=" + to_string(stats.median)
        + " p90=" + to_string(stats.p90) + " sorties=" + to_string(sorties)
        + " ops=" + to_string(repo.operations) + " top=" + top;
    return {line};
}
}
