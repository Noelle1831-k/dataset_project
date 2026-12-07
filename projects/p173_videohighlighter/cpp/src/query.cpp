#include "app.hpp"

using namespace std;

bool id_less(const string &a, const string &b) {
    return a < b;
}

vector<string> sorted_ids(const Store &store) {
    vector<string> ids = clip_ids(store);
    size_t i = 1;
    while (i < ids.size()) {
        string key = ids[i];
        size_t j = i;
        while (j > 0 && id_less(key, ids[j - 1])) {
            ids[j] = ids[j - 1];
            j -= 1;
        }
        ids[j] = key;
        i += 1;
    }
    return ids;
}

string clip_line(const Clip &clip) {
    return "C " + clip.id + " " + to_string(clip.start) + " " + to_string(clip.end) + " " + to_string(clip.score);
}

vector<string> cmd_list(const Store &store, const vector<string> &tokens) {
    vector<string> out;
    long long lo = 0;
    long long hi = MAX_SCORE;
    if (tokens.size() == 3) {
        Parsed bound_lo = classify_int(tokens[1], 0, MAX_SCORE);
        if (bound_lo.code != "OK") {
            out.push_back("ERR " + bound_lo.code);
            return out;
        }
        Parsed bound_hi = classify_int(tokens[2], 0, MAX_SCORE);
        if (bound_hi.code != "OK") {
            out.push_back("ERR " + bound_hi.code);
            return out;
        }
        if (bound_lo.value > bound_hi.value) {
            out.push_back("ERR RANGE");
            return out;
        }
        lo = bound_lo.value;
        hi = bound_hi.value;
    } else if (tokens.size() != 1) {
        out.push_back("ERR ARGS");
        return out;
    }
    vector<string> rows;
    vector<string> ids = sorted_ids(store);
    for (size_t i = 0; i < ids.size(); i += 1) {
        const Clip *clip = find_clip(store, ids[i]);
        if (clip == NULL) {
            continue;
        }
        if (clip->score < lo || clip->score > hi) {
            continue;
        }
        rows.push_back(clip_line(*clip));
    }
    out.push_back("LIST " + to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); i += 1) {
        out.push_back(rows[i]);
    }
    return out;
}
