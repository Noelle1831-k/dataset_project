#include "app.hpp"

using namespace std;

static string ok_line(const string &verb, const vector<int> &pattern) {
    return "OK " + verb + " " + to_string(static_cast<int>(pattern.size())) + " " + to_string(pattern[pattern.size() - 1]);
}

string cmd_define(Store &store, History &history, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return "ERR ARG";
    }
    const string &scale_id = tokens[1];
    if (!valid_id(scale_id)) {
        return "ERR ID";
    }
    long long root = 0;
    if (!parse_int(tokens[2], root)) {
        return "ERR ARG";
    }
    if (root < kRootMin || root > kRootMax) {
        return "ERR ARG";
    }
    vector<int> pattern;
    if (!parse_pattern(tokens[3], pattern)) {
        return "ERR PATTERN";
    }
    if (store.has(scale_id)) {
        return "ERR DUP";
    }
    Scale scale;
    scale.scale_id = scale_id;
    scale.root = static_cast<int>(root);
    scale.pattern = pattern;
    store.put(scale);
    history.record_create(scale_id);
    return ok_line("DEFINE " + scale_id, pattern);
}

string cmd_update(Store &store, History &history, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return "ERR ARG";
    }
    const string &scale_id = tokens[1];
    if (!valid_id(scale_id)) {
        return "ERR ID";
    }
    long long root = 0;
    if (!parse_int(tokens[2], root)) {
        return "ERR ARG";
    }
    if (root < kRootMin || root > kRootMax) {
        return "ERR ARG";
    }
    vector<int> pattern;
    if (!parse_pattern(tokens[3], pattern)) {
        return "ERR PATTERN";
    }
    Scale *scale = store.find(scale_id);
    if (scale == NULL) {
        return "ERR NOENT";
    }
    history.record_update(scale_id, scale->root, scale->pattern);
    scale->root = static_cast<int>(root);
    scale->pattern = pattern;
    return ok_line("UPDATE " + scale_id, pattern);
}

string cmd_delete(Store &store, History &history, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR ARG";
    }
    const string &scale_id = tokens[1];
    if (!valid_id(scale_id)) {
        return "ERR ID";
    }
    Scale *scale = store.find(scale_id);
    if (scale == NULL) {
        return "ERR NOENT";
    }
    history.record_delete(scale_id, scale->root, scale->pattern);
    store.remove(scale_id);
    return "OK DELETE " + scale_id;
}
