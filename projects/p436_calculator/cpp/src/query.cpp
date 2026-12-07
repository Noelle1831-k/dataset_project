#include "app.hpp"

using namespace std;

string classify(const string &tok) {
    long long value = 0;
    if (parse_integer(tok, value)) {
        return "NUM";
    }
    if (is_name(tok)) {
        return "NAME";
    }
    return "OTHER";
}

bool resolve_operand(Store &store, const string &tok, long long &value, string &status) {
    string kind = classify(tok);
    if (kind == "NUM") {
        parse_integer(tok, value);
        status = "OK";
        return true;
    }
    if (kind == "NAME") {
        if (!store.has(tok)) {
            status = "NOENT";
            return false;
        }
        store.get(tok, value);
        status = "OK";
        return true;
    }
    status = "BADARG";
    return false;
}

vector<Entry> history_window(const History &hist, int limit) {
    return hist.tail(limit);
}

string entry_line(const Entry &entry) {
    string line = "#" + to_string(entry.seq) + " " + entry.text;
    return line;
}

vector<string> describe(const vector<Entry> &entries) {
    vector<string> lines;
    for (size_t i = 0; i < entries.size(); i += 1) {
        const Entry &entry = entries[i];
        if (entry.text.empty()) {
            continue;
        }
        lines.push_back(entry_line(entry));
    }
    return lines;
}
