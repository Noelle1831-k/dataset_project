#include "app.hpp"

using namespace std;

static vector<string> error_line(const string &code) {
    vector<string> lines;
    lines.push_back(code);
    return lines;
}

static void snapshot(History &history, const string &kind, const string &ds_id, Dataset *dataset) {
    if (dataset == nullptr) {
        history.record(kind, ds_id, false, vector<string>());
    } else {
        history.record(kind, ds_id, true, dataset->tokens);
    }
}

vector<string> do_add(Store &store, History &history, const vector<string> &args) {
    if (args.size() < 1) {
        return error_line("ERR SYNTAX");
    }
    string ds_id = args[0];
    vector<string> tokens;
    for (size_t index = 1; index < args.size(); index += 1) {
        tokens.push_back(args[index]);
    }
    if (!is_valid_id(ds_id)) {
        return error_line("ERR ARG");
    }
    if (!tokens.empty() && !valid_tokens(tokens)) {
        return error_line("ERR ARG");
    }
    Dataset *dataset = store.get(ds_id);
    if (dataset == nullptr) {
        if (!store.can_create()) {
            return error_line("ERR CAP");
        }
        snapshot(history, "ADD", ds_id, nullptr);
        dataset = store.create(ds_id);
    } else {
        if (dataset->total() + (int)tokens.size() > MAX_TOKENS) {
            return error_line("ERR CAP");
        }
        snapshot(history, "ADD", ds_id, dataset);
    }
    for (const string &token : tokens) {
        dataset->tokens.push_back(token);
    }
    vector<string> lines;
    lines.push_back("OK " + ds_id + " " + to_string(dataset->total()));
    return lines;
}

vector<string> do_del(Store &store, History &history, const vector<string> &args) {
    if (args.size() != 1) {
        return error_line("ERR SYNTAX");
    }
    string ds_id = args[0];
    if (!is_valid_id(ds_id)) {
        return error_line("ERR ARG");
    }
    Dataset *dataset = store.get(ds_id);
    if (dataset == nullptr) {
        return error_line("ERR NOENT");
    }
    int removed = dataset->total();
    snapshot(history, "DEL", ds_id, dataset);
    store.remove(ds_id);
    vector<string> lines;
    lines.push_back("OK " + ds_id + " " + to_string(removed));
    return lines;
}

vector<string> do_merge(Store &store, History &history, const vector<string> &args) {
    if (args.size() != 2) {
        return error_line("ERR SYNTAX");
    }
    string dst_id = args[0];
    string src_id = args[1];
    if (!is_valid_id(dst_id) || !is_valid_id(src_id)) {
        return error_line("ERR ARG");
    }
    if (dst_id == src_id) {
        return error_line("ERR SAME");
    }
    Dataset *dst = store.get(dst_id);
    Dataset *src = store.get(src_id);
    if (dst == nullptr || src == nullptr) {
        return error_line("ERR NOENT");
    }
    if (dst->total() + src->total() > MAX_TOKENS) {
        return error_line("ERR CAP");
    }
    snapshot(history, "MERGE", dst_id, dst);
    for (const string &token : src->tokens) {
        dst->tokens.push_back(token);
    }
    vector<string> lines;
    lines.push_back("OK " + dst_id + " " + to_string(dst->total()));
    return lines;
}

bool replace_from_history(Store &store, const string &ds_id, bool existed, const vector<string> &tokens) {
    if (!existed) {
        store.remove(ds_id);
        return true;
    }
    Dataset *dataset = store.get(ds_id);
    if (dataset == nullptr) {
        dataset = store.create(ds_id);
        if (dataset == nullptr) {
            return false;
        }
    }
    dataset->tokens = tokens;
    return true;
}
