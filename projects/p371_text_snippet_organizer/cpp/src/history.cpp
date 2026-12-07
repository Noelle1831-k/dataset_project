#include "app.hpp"

using namespace std;

void hist_record(History &hist, const string &op, const string &sid, const Item *before) {
    HistEntry entry;
    entry.op = op;
    entry.id = sid;
    entry.has_before = before != nullptr;
    if (before != nullptr) {
        entry.before = *before;
    }
    if (static_cast<int>(hist.size()) >= MAX_HISTORY) {
        for (size_t i = 1; i < hist.size(); i++) {
            hist[i - 1] = hist[i];
        }
        hist.pop_back();
    }
    hist.push_back(entry);
}

Rows op_undo(Store &st, History &hist) {
    if (hist.empty()) {
        return Rows{"ERR NOHIST"};
    }
    HistEntry entry = hist.back();
    hist.pop_back();
    if (entry.op == "ADD") {
        drop_item(st, entry.id);
        return Rows{"OK UNDO ADD " + to_string(snippet_count(st))};
    }
    if (!entry.has_before) {
        return Rows{"ERR NOHIST"};
    }
    put_item(st, entry.before);
    if (entry.op == "DEL") {
        return Rows{"OK UNDO DEL " + entry.before.id + " " + to_string(snippet_count(st))};
    }
    return Rows{"OK UNDO " + entry.op + " " + entry.before.id};
}
