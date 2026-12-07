#include "app.hpp"

using namespace std;

static vector<string> failure(const string &code) {
    vector<string> lines;
    lines.push_back("ERR " + code);
    return lines;
}

vector<string> command_var(Store &store, History &history,
                           const vector<string> &args) {
    if (args.size() != 2) {
        return failure("SYNTAX");
    }
    const string &name = args[0];
    const string &group = args[1];
    if (!is_name(name) || !is_name(group)) {
        return failure("NAME");
    }
    if (store.lookup(name) != nullptr) {
        return failure("EXISTS");
    }
    history.record("VAR", store);
    store.create(name, group);
    vector<string> lines;
    lines.push_back("OK VAR " + name + " " + group);
    return lines;
}

vector<string> command_add(Store &store, History &history,
                           const vector<string> &args) {
    if (args.size() != 3) {
        return failure("SYNTAX");
    }
    int index = 0;
    int value = 0;
    if (!parse_index(args[1], index) || !parse_value(args[2], value)) {
        return failure("RANGE");
    }
    Variable *var = store.lookup(args[0]);
    if (var == nullptr) {
        return failure("NOENT");
    }
    bool replaced = var->find_sample(index) >= 0;
    if (!replaced && var->count() >= SAMPLE_CAP) {
        return failure("CAP");
    }
    history.record("ADD", store);
    if (!var->put_sample(index, value)) {
        return failure("CAP");
    }
    vector<string> lines;
    lines.push_back("OK ADD " + args[0] + " " + to_string(index) + " " +
                    to_string(value) + " n=" + to_string(var->count()));
    return lines;
}

vector<string> command_del(Store &store, History &history,
                           const vector<string> &args) {
    if (args.size() != 2) {
        return failure("SYNTAX");
    }
    int index = 0;
    if (!parse_index(args[1], index)) {
        return failure("RANGE");
    }
    Variable *var = store.lookup(args[0]);
    if (var == nullptr) {
        return failure("NOENT");
    }
    if (var->find_sample(index) < 0) {
        return failure("NOENT");
    }
    history.record("DEL", store);
    var->drop_sample(index);
    vector<string> lines;
    lines.push_back("OK DEL " + args[0] + " " + to_string(index) + " n=" +
                    to_string(var->count()));
    return lines;
}

vector<string> command_undo(Store &store, History &history,
                            const vector<string> &args) {
    if (args.size() != 0) {
        return failure("SYNTAX");
    }
    string undone;
    if (!history.undo(store, undone)) {
        return failure("EMPTY");
    }
    vector<string> lines;
    lines.push_back("UNDO " + undone);
    return lines;
}
