#include "app.hpp"

using namespace std;

void History::push(const HistoryEntry &entry) {
    if (entries.size() >= limit) {
        entries.erase(entries.begin());
    }
    entries.push_back(entry);
}

void History::record_create(const string &scale_id) {
    HistoryEntry entry;
    entry.kind = "create";
    entry.scale_id = scale_id;
    push(entry);
}

void History::record_update(const string &scale_id, int root, const vector<int> &pattern) {
    HistoryEntry entry;
    entry.kind = "update";
    entry.scale_id = scale_id;
    entry.root = root;
    entry.pattern = pattern;
    push(entry);
}

void History::record_delete(const string &scale_id, int root, const vector<int> &pattern) {
    HistoryEntry entry;
    entry.kind = "delete";
    entry.scale_id = scale_id;
    entry.root = root;
    entry.pattern = pattern;
    push(entry);
}

int History::undo(int steps, Store &store) {
    int done = 0;
    while (done < steps) {
        if (entries.empty()) {
            break;
        }
        HistoryEntry entry = entries.back();
        entries.pop_back();
        if (entry.kind == "create") {
            store.remove(entry.scale_id);
        } else if (entry.kind == "update") {
            Scale *target = store.find(entry.scale_id);
            if (target != NULL) {
                target->root = entry.root;
                target->pattern = entry.pattern;
            }
        } else {
            Scale scale;
            scale.scale_id = entry.scale_id;
            scale.root = entry.root;
            scale.pattern = entry.pattern;
            store.put(scale);
        }
        done += 1;
    }
    return done;
}
