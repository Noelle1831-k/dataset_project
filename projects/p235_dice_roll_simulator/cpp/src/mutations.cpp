#include "app.hpp"

static void appendLine(string &out, const string &line) {
    if (!out.empty()) {
        out += "\n";
    }
    out += line;
}

string runInit(State &st, const vector<string> &toks) {
    if (toks.size() != 4) {
        return fail("E_ARGS");
    }
    int dice = 0;
    int sides = 0;
    int seed = 0;
    if (!parseInt(toks[1], dice) || !parseInt(toks[2], sides) ||
        !parseInt(toks[3], seed)) {
        return fail("E_ARGS");
    }
    if (dice < 1 || dice > 8 || sides < 2 || sides > 100) {
        return fail("E_RANGE");
    }
    if (seed < 0 || seed > 2147483646) {
        return fail("E_RANGE");
    }
    resetState(st, dice, sides, seed);
    recordAction(st, "INIT", "dice=" + to_string(dice) + " sides=" + to_string(sides));
    return "OK INIT dice=" + to_string(dice) + " sides=" + to_string(sides) +
           " seed=" + to_string(seed);
}

string runRoll(State &st, const vector<string> &toks) {
    if (!st.ready) {
        return fail("E_STATE");
    }
    if (toks.size() != 2) {
        return fail("E_ARGS");
    }
    int count = 0;
    if (!parseInt(toks[1], count)) {
        return fail("E_ARGS");
    }
    if (count < 1 || count > 50) {
        return fail("E_RANGE");
    }
    if (static_cast<int>(st.rolls.size()) + count > MAX_ROLLS) {
        return fail("E_FULL");
    }
    pushSnapshot(st, "ROLL", "count=" + to_string(count));
    string out;
    int batchSum = 0;
    for (int k = 0; k < count; k += 1) {
        Roll rec;
        rec.id = st.nextId;
        rec.total = 0;
        for (int d = 0; d < st.dice; d += 1) {
            int face = nextValue(st);
            rec.dice.push_back(face);
            rec.total += face;
        }
        scoreRoll(rec.dice, rec.total, st.sides, rec.score, rec.kind);
        string body;
        for (int d = 0; d < static_cast<int>(rec.dice.size()); d += 1) {
            if (d > 0) {
                body += " ";
            }
            body += to_string(rec.dice[d]);
        }
        st.nextId += 1;
        batchSum += rec.total;
        appendLine(out, "ROLL " + to_string(rec.id) + " " + body +
                        " TOTAL=" + to_string(rec.total) +
                        " SCORE=" + to_string(rec.score) + " KIND=" + rec.kind);
        st.rolls.push_back(rec);
    }
    recordAction(st, "ROLL", "count=" + to_string(count));
    appendLine(out, "OK ROLL n=" + to_string(count) + " sum=" + to_string(batchSum));
    return out;
}

string runDrop(State &st, const vector<string> &toks) {
    if (!st.ready) {
        return fail("E_STATE");
    }
    if (toks.size() != 2) {
        return fail("E_ARGS");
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
    pushSnapshot(st, "DROP", "id=" + to_string(rid));
    st.rolls.erase(st.rolls.begin() + idx);
    recordAction(st, "DROP", "id=" + to_string(rid));
    return "OK DROP " + to_string(rid);
}
