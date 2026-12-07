#include "app.hpp"

using namespace std;

static bool byId(const Fighter *left, const Fighter *right) {
    return left->id < right->id;
}

vector<string> doQuery(Store &st, const vector<string> &toks) {
    if (toks.size() != 3) {
        return vector<string>{err("ARGS")};
    }
    string teamword = upperWord(toks[1]);
    if (teamword != "ALL" && teamword != "RED" && teamword != "BLUE") {
        return vector<string>{err("TEAM")};
    }
    int zone = 0;
    if (upperWord(toks[2]) != "ANY") {
        ParseResult parsed = parseInteger(toks[2], 1, 4);
        if (!parsed.ok) {
            return vector<string>{err("RANGE")};
        }
        zone = parsed.value;
    }
    vector<Fighter *> rows;
    for (size_t i = 0; i < st.fighters.size(); i += 1) {
        Fighter &unit = st.fighters[i];
        if (unit.hp <= 0) {
            continue;
        }
        if (teamword != "ALL" && unit.team != teamword) {
            continue;
        }
        if (zone != 0 && unit.zone != zone) {
            continue;
        }
        rows.push_back(&unit);
    }
    sort(rows.begin(), rows.end(), byId);
    vector<string> lines;
    lines.push_back("LIST " + to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); i += 1) {
        Fighter &unit = *rows[i];
        lines.push_back("F " + to_string(unit.id) + " " + unit.team + " " + to_string(unit.hp)
            + " " + to_string(unit.maxhp) + " " + to_string(unit.atk) + " " + to_string(unit.armor)
            + " " + to_string(unit.speed) + " " + to_string(unit.zone) + " " + to_string(unit.score)
            + " " + to_string(unit.elims));
    }
    return lines;
}

vector<string> doState(Store &st, const vector<string> &toks) {
    if (toks.size() != 1) {
        return vector<string>{err("ARGS")};
    }
    string flagText = st.flag > 0 ? to_string(st.flag) : "-";
    return vector<string>{"STATE " + st.mode + " " + to_string(st.tick) + " " + to_string(st.budget)
        + " " + to_string(st.fighters.size()) + " " + flagText};
}
