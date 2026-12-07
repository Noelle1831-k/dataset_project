#include "app.hpp"

using namespace std;

namespace cse {

string apply_add(Store &store, const vector<string> &parts) {
    AddArgs args;
    string err = parse_add(parts, args);
    if (!err.empty()) {
        return err;
    }
    if (store.has(args.id)) {
        return "DUP_ID";
    }
    if (store.size() >= MAX_FILES) {
        return "CAP";
    }
    Entry entry = make_entry(args.id, args.lang, args.kind,
                             args.loc, args.blank, args.comment, args.cplx);
    store.put(entry);
    return "";
}

string apply_set(Store &store, const vector<string> &parts) {
    SetArgs args;
    string err = parse_set(parts, args);
    if (!err.empty()) {
        return err;
    }
    Entry updated;
    if (!store.get(args.id, updated)) {
        return "NO_ID";
    }
    if (args.field == "lang") {
        updated.lang = args.text;
    } else if (args.field == "kind") {
        updated.kind = args.text;
    } else if (args.field == "loc") {
        updated.loc = args.number;
    } else if (args.field == "blank") {
        updated.blank = args.number;
    } else if (args.field == "comment") {
        updated.comment = args.number;
    } else {
        updated.cplx = args.number;
    }
    if (!valid_entry(updated)) {
        return "RANGE";
    }
    store.put(updated);
    return "";
}

string apply_del(Store &store, const vector<string> &parts) {
    if (parts.size() != 2) {
        return "ARGS";
    }
    if (!token_ok(parts[1])) {
        return "ID";
    }
    if (!store.remove(parts[1])) {
        return "NO_ID";
    }
    return "";
}

}  // namespace cse
