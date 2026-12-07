#include "app.hpp"

using namespace std;

namespace cse {

bool matches(const Entry &entry, const string &lang, const string &kind) {
    if (lang != "*" && entry.lang != lang) {
        return false;
    }
    if (kind != "*" && entry.kind != kind) {
        return false;
    }
    return true;
}

vector<Entry> filter_entries(const Store &store, const string &lang, const string &kind) {
    vector<Entry> result;
    for (const Entry &entry : store.all_entries()) {
        if (matches(entry, lang, kind)) {
            result.push_back(entry);
        }
    }
    return result;
}

vector<string> list_ids(const Store &store, const string &lang, const string &kind) {
    vector<string> ids;
    for (const Entry &entry : filter_entries(store, lang, kind)) {
        ids.push_back(entry.id);
    }
    return ids;
}

map<string, int> count_matches(const vector<Entry> &entries) {
    map<string, int> seen;
    for (const Entry &entry : entries) {
        string key = entry.lang + ":" + entry.kind;
        seen[key] = seen[key] + 1;
    }
    return seen;
}

}  // namespace cse
