#include "app.hpp"

using namespace std;

static string text_value(const Record &record, const string &field) {
    if (field == "name") {
        return record.name;
    }
    return record.city;
}

bool score_match(int score, const string &op, const string &raw) {
    bool missing = score < 0;
    if (raw == "_") {
        if (op == "=") {
            return missing;
        }
        if (op == "!=") {
            return !missing;
        }
        return false;
    }
    long long target = 0;
    if (!parse_integer(raw, target) || missing) {
        return false;
    }
    if (op == "=") {
        return score == target;
    }
    if (op == "!=") {
        return score != target;
    }
    if (op == "<") {
        return score < target;
    }
    if (op == "<=") {
        return score <= target;
    }
    if (op == ">") {
        return score > target;
    }
    if (op == ">=") {
        return score >= target;
    }
    return false;
}

bool text_match(const string &value, const string &op, const string &target) {
    bool missing = value == "_";
    if (target == "_") {
        if (op == "=") {
            return missing;
        }
        if (op == "!=") {
            return !missing;
        }
        return false;
    }
    if (missing) {
        return false;
    }
    if (op == "=") {
        return value == target;
    }
    if (op == "!=") {
        return value != target;
    }
    if (op == "~") {
        return value.find(target) != string::npos;
    }
    return false;
}

vector<Record> run_query(const Store &store, const string &field,
    const string &op, const string &target) {
    vector<Record> result;
    vector<Record> rows = store.all();
    for (size_t i = 0; i < rows.size(); i += 1) {
        if (field == "score") {
            if (score_match(rows[i].score, op, target)) {
                result.push_back(rows[i]);
            }
        } else if (text_match(text_value(rows[i], field), op, target)) {
            result.push_back(rows[i]);
        }
    }
    return result;
}
