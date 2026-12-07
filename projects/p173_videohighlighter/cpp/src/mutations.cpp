#include "app.hpp"

using namespace std;

static string err_line(const string &code) {
    return "ERR " + code;
}

vector<string> cmd_config(Store &store, History &hist, const vector<string> &tokens) {
    vector<string> out;
    if (tokens.size() != 4) {
        out.push_back(err_line("ARGS"));
        return out;
    }
    Parsed target = classify_int(tokens[1], 1, MAX_MS);
    if (target.code != "OK") {
        out.push_back(err_line(target.code));
        return out;
    }
    Parsed maxc = classify_int(tokens[2], 1, MAX_CLIPS_LIMIT);
    if (maxc.code != "OK") {
        out.push_back(err_line(maxc.code));
        return out;
    }
    Parsed mins = classify_int(tokens[3], 0, MAX_SCORE);
    if (mins.code != "OK") {
        out.push_back(err_line(mins.code));
        return out;
    }
    push_history(store, hist);
    set_config(store, static_cast<int>(target.value), static_cast<int>(maxc.value), static_cast<int>(mins.value));
    out.push_back("OK CONFIG " + to_string(target.value) + " " + to_string(maxc.value) + " " + to_string(mins.value));
    return out;
}

vector<string> cmd_add(Store &store, History &hist, const vector<string> &tokens) {
    vector<string> out;
    if (tokens.size() != 5) {
        out.push_back(err_line("ARGS"));
        return out;
    }
    string cid = tokens[1];
    if (!valid_id(cid)) {
        out.push_back(err_line("ID"));
        return out;
    }
    Parsed start = classify_int(tokens[2], 0, MAX_MS);
    if (start.code != "OK") {
        out.push_back(err_line(start.code));
        return out;
    }
    Parsed end = classify_int(tokens[3], 1, MAX_MS);
    if (end.code != "OK") {
        out.push_back(err_line(end.code));
        return out;
    }
    if (end.value <= start.value) {
        out.push_back(err_line("RANGE"));
        return out;
    }
    Parsed score = classify_int(tokens[4], 0, MAX_SCORE);
    if (score.code != "OK") {
        out.push_back(err_line(score.code));
        return out;
    }
    if (has_clip(store, cid)) {
        out.push_back(err_line("DUPLICATE"));
        return out;
    }
    if (clip_count(store) >= STORE_CAPACITY) {
        out.push_back(err_line("CAP"));
        return out;
    }
    push_history(store, hist);
    Clip clip;
    clip.id = cid;
    clip.start = static_cast<int>(start.value);
    clip.end = static_cast<int>(end.value);
    clip.score = static_cast<int>(score.value);
    put_clip(store, clip);
    out.push_back("OK ADD " + cid + " " + to_string(clip_count(store)));
    return out;
}

vector<string> cmd_update(Store &store, History &hist, const vector<string> &tokens) {
    vector<string> out;
    if (tokens.size() != 3) {
        out.push_back(err_line("ARGS"));
        return out;
    }
    string cid = tokens[1];
    if (!valid_id(cid)) {
        out.push_back(err_line("ID"));
        return out;
    }
    Parsed score = classify_int(tokens[2], 0, MAX_SCORE);
    if (score.code != "OK") {
        out.push_back(err_line(score.code));
        return out;
    }
    Clip *clip = find_clip_mut(store, cid);
    if (clip == NULL) {
        out.push_back(err_line("NOTFOUND"));
        return out;
    }
    push_history(store, hist);
    clip->score = static_cast<int>(score.value);
    out.push_back("OK UPDATE " + cid + " " + to_string(score.value) + " " + to_string(clip_count(store)));
    return out;
}

vector<string> cmd_del(Store &store, History &hist, const vector<string> &tokens) {
    vector<string> out;
    if (tokens.size() != 2) {
        out.push_back(err_line("ARGS"));
        return out;
    }
    string cid = tokens[1];
    if (!valid_id(cid)) {
        out.push_back(err_line("ID"));
        return out;
    }
    if (!has_clip(store, cid)) {
        out.push_back(err_line("NOTFOUND"));
        return out;
    }
    push_history(store, hist);
    drop_clip(store, cid);
    out.push_back("OK DEL " + cid + " " + to_string(clip_count(store)));
    return out;
}
