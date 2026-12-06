#include "app.hpp"

using namespace std;

void historyRecord(History &hist, int id, bool existed, const Object &before) {
    if ((int)hist.entries.size() >= MAX_HISTORY) {
        hist.entries.erase(hist.entries.begin());
    }
    HistoryEntry entry;
    entry.id = id;
    entry.existed = existed;
    entry.before = before;
    hist.entries.push_back(entry);
}

bool historyUndo(History &hist, Catalog &cat) {
    if (hist.entries.empty()) {
        return false;
    }
    HistoryEntry entry = hist.entries.back();
    hist.entries.pop_back();
    if (!entry.existed) {
        cat.items.erase(entry.id);
        vector<int>::iterator it = cat.order.begin();
        while (it != cat.order.end()) {
            if (*it == entry.id) {
                cat.order.erase(it);
                break;
            }
            it += 1;
        }
        return true;
    }
    Object *current = catalogFind(cat, entry.id);
    if (current == NULL) {
        catalogInsert(cat, entry.before);
    } else {
        current->name = entry.before.name;
        current->kind = entry.before.kind;
        current->ra = entry.before.ra;
        current->dec = entry.before.dec;
        current->mag = entry.before.mag;
        current->cons = entry.before.cons;
    }
    return true;
}

void historyClear(History &hist) {
    hist.entries.clear();
}
