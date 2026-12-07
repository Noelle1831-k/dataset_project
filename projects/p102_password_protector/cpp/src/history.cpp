#include "app.hpp"

using namespace std;

void History::record(int ident, const Entry *before) {
    HistoryRecord record;
    record.id = ident;
    record.hadBefore = before != NULL;
    if (before != NULL) {
        record.before = before->copy();
    }
    records.push_back(record);
}

int History::size() const {
    return static_cast<int>(records.size());
}

bool History::pop(HistoryRecord &out) {
    if (records.empty()) {
        return false;
    }
    out = records.back();
    records.pop_back();
    return true;
}

string rollback(Vault &vault, History &history, const vector<string> &tokens) {
    if (tokens.size() > 2) {
        return "ERR SYNTAX";
    }
    int requested = 1;
    if (tokens.size() == 2) {
        if (!parseIntToken(tokens[1], 1, 1000000, requested)) {
            return "ERR ARG";
        }
    }
    int applied = 0;
    while (applied < requested) {
        HistoryRecord record;
        if (!history.pop(record)) {
            break;
        }
        if (record.hadBefore) {
            vault.put(record.before.copy());
        } else {
            vault.remove(record.id);
        }
        applied += 1;
    }
    if (applied == 0) {
        return "ERR NO_HISTORY";
    }
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "OK UNDO %d", applied);
    return string(buffer);
}
