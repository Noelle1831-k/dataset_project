#include "app.hpp"

static void appendLine(string &out, const string &line) {
    if (!out.empty()) {
        out += "\n";
    }
    out += line;
}

string describeRoll(const Roll &rec) {
    string body;
    for (int i = 0; i < static_cast<int>(rec.dice.size()); i += 1) {
        if (i > 0) {
            body += ",";
        }
        body += to_string(rec.dice[i]);
    }
    return "QUERY " + to_string(rec.id) + " DICE=" + body +
           " TOTAL=" + to_string(rec.total) + " SCORE=" + to_string(rec.score) +
           " KIND=" + rec.kind;
}

string runLog(const State &st, int wanted) {
    int total = static_cast<int>(st.actions.size());
    int start = total - wanted;
    if (start < 0) {
        start = 0;
    }
    string out;
    int idx = start;
    while (idx < total) {
        const Action &item = st.actions[idx];
        appendLine(out, "LOG " + to_string(item.seq) + " " + item.label + " " +
                        item.detail);
        idx += 1;
    }
    appendLine(out, "OK LOG n=" + to_string(total - start));
    return out;
}

string runQuery(State &st, const vector<string> &toks) {
    if (!st.ready) {
        return fail("E_STATE");
    }
    if (toks.size() < 2 || toks.size() > 3) {
        return fail("E_ARGS");
    }
    if (toks.size() == 3) {
        if (toks[1] != "LOG") {
            return fail("E_ARGS");
        }
        int wanted = 0;
        if (!parseInt(toks[2], wanted)) {
            return fail("E_ARGS");
        }
        if (wanted < 1 || wanted > 64) {
            return fail("E_RANGE");
        }
        return runLog(st, wanted);
    }
    int rid = 0;
    if (!parseInt(toks[1], rid)) {
        return fail("E_ARGS");
    }
    if (rid < 1) {
        return fail("E_RANGE");
    }
    int idx = findRoll(st, rid);
    if (idx < 0) {
        return fail("E_NOTFOUND");
    }
    return describeRoll(st.rolls[idx]);
}
