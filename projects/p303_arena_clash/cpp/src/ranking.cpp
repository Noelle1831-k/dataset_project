#include "app.hpp"

using namespace std;

static bool byRank(const Fighter &left, const Fighter &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    if (left.elims != right.elims) {
        return left.elims > right.elims;
    }
    return left.id < right.id;
}

vector<string> doRank(Store &st, const vector<string> &toks) {
    if (toks.size() != 2) {
        return vector<string>{err("ARGS")};
    }
    ParseResult limit = parseInteger(toks[1], 1, 64);
    if (!limit.ok) {
        return vector<string>{err("RANGE")};
    }
    vector<Fighter> ranked;
    for (size_t i = 0; i < st.fighters.size(); i += 1) {
        if (st.fighters[i].score > 0) {
            ranked.push_back(st.fighters[i]);
        }
    }
    sort(ranked.begin(), ranked.end(), byRank);
    int shown = (int)ranked.size();
    if (shown > limit.value) {
        shown = limit.value;
    }
    vector<string> lines;
    lines.push_back("RANK " + to_string(shown));
    for (int pos = 0; pos < shown; pos += 1) {
        Fighter &unit = ranked[pos];
        lines.push_back("R " + to_string(pos + 1) + " " + to_string(unit.id) + " " + unit.team
            + " " + to_string(unit.score) + " " + to_string(unit.elims));
    }
    return lines;
}
