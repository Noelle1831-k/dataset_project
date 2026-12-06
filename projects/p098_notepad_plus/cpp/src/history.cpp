#include "app.hpp"

using namespace std;

void record(Workspace &workspace, History &history, int doc_id) {
    HistoryEntry entry;
    entry.doc_id = doc_id;
    const Doc *doc = find_doc(workspace, doc_id);
    entry.existed = doc != nullptr;
    if (doc != nullptr) {
        entry.snapshot = clone_doc(*doc);
    }
    history.entries.push_back(entry);
}

int undo(Workspace &workspace, History &history, int steps) {
    int undone = 0;
    while (undone < steps && !history.entries.empty()) {
        HistoryEntry entry = history.entries.back();
        history.entries.pop_back();
        remove_doc(workspace, entry.doc_id);
        if (entry.existed) {
            put_doc(workspace, clone_doc(entry.snapshot));
        }
        undone += 1;
    }
    return undone;
}

int history_depth(const History &history) {
    return static_cast<int>(history.entries.size());
}
