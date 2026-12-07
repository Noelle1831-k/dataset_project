#include "app.hpp"

using namespace std;

static bool matches(const Plane &plane, const string &field, const string &op, int value) {
    bool result = false;
    apply_op(plane.field_value(field), op, value, result);
    return result;
}

static vector<string> filter_ids(Squadron &sq, const string &field, const string &op, int value) {
    vector<string> result;
    vector<string> ids = sq.sorted_ids();
    for (size_t i = 0; i < ids.size(); i += 1) {
        Plane *plane = sq.find(ids[i]);
        if (plane == nullptr) {
            continue;
        }
        if (matches(*plane, field, op, value)) {
            result.push_back(ids[i]);
        }
    }
    return result;
}

string cmd_query(Squadron &sq, const vector<string> &args) {
    if (!sq.active) {
        return "ERR NO_INIT";
    }
    if (args.size() != 4) {
        return "ERR ARG";
    }
    int value = 0;
    if (!valid_query_field(args[1]) || !valid_op(args[2])) {
        return "ERR ARG";
    }
    if (!parse_int(args[3], -100000, 100000, value)) {
        return "ERR ARG";
    }
    vector<string> matched = filter_ids(sq, args[1], args[2], value);
    string out = "OK QUERY " + to_string(matched.size());
    for (size_t i = 0; i < matched.size(); i += 1) {
        out += "\n" + matched[i];
    }
    return out;
}
