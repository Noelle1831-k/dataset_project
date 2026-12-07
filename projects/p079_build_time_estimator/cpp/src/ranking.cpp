#include "app.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

string cmd_rank(const RankRow *rows, int count, ll limit) {
    vector<RankRow> ordered;
    for (int i = 0; i < count; ++i) {
        ordered.push_back(rows[i]);
    }
    sort(ordered.begin(), ordered.end(), [](const RankRow &left, const RankRow &right) {
        if (left.elapsed != right.elapsed) {
            return left.elapsed < right.elapsed;
        }
        return left.id < right.id;
    });
    if (static_cast<size_t>(limit) < ordered.size()) {
        ordered.resize(static_cast<size_t>(limit));
    }
    if (ordered.empty()) {
        return "OK RANK 0";
    }
    string output = "OK RANK " + to_string(ordered.size());
    for (size_t i = 0; i < ordered.size(); ++i) {
        output += " " + ordered[i].id + ":" + to_string(ordered[i].elapsed);
    }
    return output;
}
