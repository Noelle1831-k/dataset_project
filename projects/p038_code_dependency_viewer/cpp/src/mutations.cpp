#include "app.hpp"

using namespace std;

string do_add(Store &st, const vector<string> &toks) {
    if (toks.size() != 5) {
        return "ERR BAD_ARGS";
    }
    const string &mid = toks[1];
    const string &name = toks[2];
    const string &kind = toks[3];
    if (!ident_ok(mid) || !ident_ok(name)) {
        return "ERR BAD_ARGS";
    }
    if (!is_kind(kind)) {
        return "ERR BAD_KIND";
    }
    long long lines = 0;
    if (!parse_int(toks[4], 0, 1000000, lines)) {
        return "ERR BAD_LINES";
    }
    if (has_module(st, mid)) {
        return "ERR DUP_ID";
    }
    add_module(st, mid, name, kind, lines);
    return "OK ADD " + mid;
}

string do_dep(Store &st, const vector<string> &toks) {
    if (toks.size() != 3) {
        return "ERR BAD_ARGS";
    }
    const string &a = toks[1];
    const string &b = toks[2];
    if (!ident_ok(a) || !ident_ok(b)) {
        return "ERR BAD_ARGS";
    }
    if (!has_module(st, a)) {
        return "ERR NO_SUCH " + a;
    }
    if (!has_module(st, b)) {
        return "ERR NO_SUCH " + b;
    }
    if (a == b) {
        return "ERR SELF_DEP";
    }
    if (edge_index(st, a, b) >= 0) {
        return "ERR DUP_EDGE";
    }
    add_edge(st, a, b);
    return "OK DEP " + a + " > " + b;
}

string do_del(Store &st, const vector<string> &toks) {
    if (toks.size() != 2) {
        return "ERR BAD_ARGS";
    }
    const string &mid = toks[1];
    if (!ident_ok(mid)) {
        return "ERR BAD_ARGS";
    }
    if (!has_module(st, mid)) {
        return "ERR NO_SUCH " + mid;
    }
    int removed = drop_incident(st, mid);
    del_module(st, mid);
    return "OK DEL " + mid + " " + to_string(removed);
}

bool is_mutator(const string &verb) {
    return verb == "ADD" || verb == "DEP" || verb == "DEL";
}

string apply_mutation(Store &st, const vector<string> &toks) {
    if (toks[0] == "ADD") {
        return do_add(st, toks);
    }
    if (toks[0] == "DEP") {
        return do_dep(st, toks);
    }
    if (toks[0] == "DEL") {
        return do_del(st, toks);
    }
    return "ERR BAD_VERB";
}
