#include "app.hpp"

using namespace std;

namespace cse {

int metric_value(const Entry &entry, const string &metric) {
    int code = code_lines(entry);
    if (metric == "loc") {
        return entry.loc;
    }
    if (metric == "code") {
        return code;
    }
    if (metric == "blank") {
        return entry.blank;
    }
    if (metric == "comment") {
        return entry.comment;
    }
    if (metric == "cplx") {
        return entry.cplx;
    }
    if (metric == "density") {
        return (code * 10000) / entry.loc;
    }
    return (entry.cplx * 100) / entry.loc;
}

vector<Entry> rank_entries(const Store &store, int k, const string &metric) {
    vector<Entry> entries = store.all_entries();
    sort(entries.begin(), entries.end(), [&metric](const Entry &a, const Entry &b) {
        int va = metric_value(a, metric);
        int vb = metric_value(b, metric);
        if (va != vb) {
            return va > vb;
        }
        return a.id < b.id;
    });
    if (static_cast<int>(entries.size()) > k) {
        entries.resize(k);
    }
    return entries;
}

string format_rank(const vector<Entry> &entries, const string &metric) {
    if (entries.empty()) {
        return "OK RANK 0";
    }
    string line = "OK RANK " + to_string(entries.size());
    for (const Entry &entry : entries) {
        line += " " + entry.id + ":" + to_string(metric_value(entry, metric));
    }
    return line;
}

}  // namespace cse
