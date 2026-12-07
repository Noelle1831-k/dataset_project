#include "app.hpp"

using namespace std;

void UndoStack::push(const string &kind, const string &ident) {
    UndoEntry entry;
    entry.kind = kind;
    entry.ident = ident;
    entries.push_back(entry);
}

int UndoStack::depth() {
    return static_cast<int>(entries.size());
}

string UndoStack::undo(Store &store) {
    if (entries.empty()) {
        return "ERR NOHIST";
    }
    UndoEntry entry = entries.back();
    entries.pop_back();
    if (entry.kind == "ASSET") {
        store.dropAsset(entry.ident);
    } else if (entry.kind == "VULN") {
        store.dropVuln(entry.ident);
    } else if (entry.kind == "PATCH") {
        Vuln *vuln = store.vuln(entry.ident);
        if (vuln != NULL) {
            vuln->patched = 0;
        }
    }
    return "OK UNDO " + entry.kind + " " + entry.ident;
}
