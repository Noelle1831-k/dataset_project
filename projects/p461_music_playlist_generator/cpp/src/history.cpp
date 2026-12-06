#include "app.hpp"

void hist_record(Store &store, const HistoryEntry &entry) {
    store.history.push_back(entry);
    while ((int)store.history.size() > MAX_HISTORY) {
        store.history.erase(store.history.begin());
    }
}

size_t hist_depth(const Store &store) {
    return store.history.size();
}

std::string cmd_undo(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    if (store.history.empty()) {
        return "ERR EMPTY";
    }
    HistoryEntry entry = store.history.back();
    store.history.pop_back();
    if (entry.op == "ADD") {
        store.songs.erase(entry.id);
    } else if (entry.op == "UPD") {
        Song *song = get_song(store, entry.id);
        if (song != NULL) {
            if (entry.numeric) {
                set_num_field(*song, entry.field, entry.old_num);
            } else {
                set_word_field(*song, entry.field, entry.old_word);
            }
        }
    } else if (entry.op == "DEL") {
        restore_song(store, entry.song, entry.placements);
    } else if (entry.op == "GEN") {
        remove_playlist(store, entry.pid);
    }
    return "OK UNDO " + entry.op;
}
