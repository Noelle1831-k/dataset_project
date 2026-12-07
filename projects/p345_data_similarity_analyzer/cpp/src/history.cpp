#include "app.hpp"

using namespace std;

UndoRecord::UndoRecord(const string &record_kind, const string &id, bool had, const vector<string> &saved) {
    kind = record_kind;
    ds_id = id;
    existed = had;
    tokens = saved;
}

History::History() {
}

void History::record(const string &kind, const string &ds_id, bool existed, const vector<string> &tokens) {
    records.push_back(UndoRecord(kind, ds_id, existed, tokens));
    if ((int)records.size() > MAX_HISTORY) {
        records.erase(records.begin());
    }
}

int History::size() const {
    return (int)records.size();
}

vector<string> History::undo(Store &store) {
    if (records.empty()) {
        vector<string> lines;
        lines.push_back("ERR NOTHING");
        return lines;
    }
    UndoRecord record = records.back();
    records.pop_back();
    if (!replace_from_history(store, record.ds_id, record.existed, record.tokens)) {
        vector<string> failed;
        failed.push_back("ERR CAP");
        return failed;
    }
    vector<string> lines;
    lines.push_back("UNDO " + record.kind);
    return lines;
}
