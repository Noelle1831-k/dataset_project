#include "app.hpp"

using namespace std;

Entry::Entry(const string &kind_value)
    : kind(kind_value), pid(""), other(""), field(""), old_int(0),
      old_str(""), old_start(0), old_end(0), sid(0) {
}

History::History() : entries() {
}

void History::push(const Entry &entry) {
    if ((int)entries.size() >= HISTORY_LIMIT) {
        entries.erase(entries.begin());
    }
    entries.push_back(entry);
}

string History::undo(Store &store) {
    if (entries.empty()) {
        return "ERR EMPTY_HISTORY";
    }
    Entry entry = entries.back();
    entries.pop_back();
    if (entry.kind == "ADD") {
        store.remove_player(entry.pid);
        return "OK UNDO ADD";
    }
    if (entry.kind == "UPDATE") {
        Player *player = store.find(entry.pid);
        if (player == nullptr) {
            return "ERR NO_ID";
        }
        if (entry.field == "skill") {
            player->skill = entry.old_int;
        } else if (entry.field == "sport") {
            player->sport = entry.old_str;
        } else if (entry.field == "window") {
            player->start = entry.old_start;
            player->end = entry.old_end;
        }
        return "OK UNDO UPDATE";
    }
    if (entry.kind == "DEL") {
        Player *restored = store.add_player(entry.pid, entry.old_str,
                                            entry.old_int, entry.old_start,
                                            entry.old_end);
        if (restored == nullptr) {
            return "ERR CAPACITY";
        }
        return "OK UNDO DEL";
    }
    if (entry.kind == "BOOK") {
        int removed = store.remove_session(entry.sid);
        if (removed == 1) {
            const string owners[2] = {entry.pid, entry.other};
            for (int i = 0; i < 2; i++) {
                Player *holder = store.find(owners[i]);
                if (holder != nullptr && holder->games > 0) {
                    holder->games -= 1;
                }
            }
        }
        return "OK UNDO BOOK";
    }
    return "ERR UNKNOWN_CMD";
}
