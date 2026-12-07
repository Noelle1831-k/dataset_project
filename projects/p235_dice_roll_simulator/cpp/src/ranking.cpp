#include "app.hpp"

static void appendLine(string &out, const string &line) {
    if (!out.empty()) {
        out += "\n";
    }
    out += line;
}

vector<int> sortedFaces(const vector<int> &dice) {
    vector<int> arr = dice;
    for (int i = 1; i < static_cast<int>(arr.size()); i += 1) {
        int cur = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > cur) {
            arr[j + 1] = arr[j];
            j -= 1;
        }
        arr[j + 1] = cur;
    }
    return arr;
}

bool isStraight(const vector<int> &arr) {
    int i = 1;
    while (i < static_cast<int>(arr.size())) {
        if (arr[i] != arr[i - 1] + 1) {
            return false;
        }
        i += 1;
    }
    return true;
}

void scoreRoll(const vector<int> &dice, int total, int sides, int &score, string &kind) {
    vector<int> arr = sortedFaces(dice);
    int n = static_cast<int>(arr.size());
    if (n >= 2 && arr[0] == arr[n - 1]) {
        score = total * 10 + n * sides * 5;
        kind = "UNIFORM";
    } else if (n >= 3 && isStraight(arr)) {
        score = total * 10 + 25 + n * 3;
        kind = "STRAIGHT";
    } else if (total * 5 >= 4 * n * sides) {
        score = total * 10 + 15;
        kind = "HIGH";
    } else {
        score = total * 10;
        kind = "PLAIN";
    }
}

bool better(const Roll &a, const Roll &b) {
    if (a.score != b.score) {
        return a.score > b.score;
    }
    if (a.total != b.total) {
        return a.total > b.total;
    }
    return a.id < b.id;
}

vector<Roll> rankRolls(const vector<Roll> &rolls, int k) {
    vector<Roll> arr = rolls;
    int n = static_cast<int>(arr.size());
    for (int i = 0; i < n; i += 1) {
        int pick = i;
        for (int j = i + 1; j < n; j += 1) {
            if (better(arr[j], arr[pick])) {
                pick = j;
            }
        }
        if (pick != i) {
            Roll tmp = arr[i];
            arr[i] = arr[pick];
            arr[pick] = tmp;
        }
    }
    vector<Roll> chosen;
    for (int i = 0; i < n && i < k; i += 1) {
        chosen.push_back(arr[i]);
    }
    return chosen;
}

string runRank(State &st, const vector<string> &toks) {
    if (!st.ready) {
        return fail("E_STATE");
    }
    if (toks.size() != 2) {
        return fail("E_ARGS");
    }
    int k = 0;
    if (!parseInt(toks[1], k)) {
        return fail("E_ARGS");
    }
    if (k < 1 || k > MAX_ROLLS) {
        return fail("E_RANGE");
    }
    vector<Roll> chosen = rankRolls(st.rolls, k);
    string out;
    for (int pos = 0; pos < static_cast<int>(chosen.size()); pos += 1) {
        const Roll &rec = chosen[pos];
        appendLine(out, "RANK " + to_string(pos + 1) + " " + to_string(rec.id) + " " +
                        to_string(rec.score) + " " + to_string(rec.total) +
                        " KIND=" + rec.kind);
    }
    appendLine(out, "OK RANK k=" + to_string(chosen.size()));
    return out;
}
