#include "app.hpp"

#include <string>
#include <vector>

using namespace std;

void push_record(Store &store, const HistRecord &record) {
    if (static_cast<int>(store.hist.size()) >= MAX_HISTORY) {
        store.hist.erase(store.hist.begin());
    }
    store.hist.push_back(record);
}

static void restore_field(Game &game, int field, int old_int, const string &old_str) {
    if (field == F_NAME) {
        game.name = old_str;
    } else if (field == F_MINP) {
        game.minp = old_int;
    } else if (field == F_MAXP) {
        game.maxp = old_int;
    } else if (field == F_DUR) {
        game.dur = old_int;
    } else if (field == F_CX) {
        game.cx = old_int;
    } else if (field == F_RATING) {
        game.rating = old_int;
    } else if (field == F_THEME) {
        game.theme = old_str;
    }
}

static bool undo_update(Store &store, const HistRecord &record) {
    Game *game = find_game_mut(store, record.id);
    if (game == 0) {
        return false;
    }
    restore_field(*game, record.field, record.old_int, record.old_str);
    return true;
}

static void undo_pref(Store &store, const HistRecord &record) {
    store.pref_players = record.old_prefs[0];
    store.pref_dur = record.old_prefs[1];
    store.pref_cx = record.old_prefs[2];
    store.pref_theme = record.old_theme;
}

vector<string> cmd_undo(Store &store) {
    vector<string> lines;
    if (store.hist.empty()) {
        lines.push_back("ERR NO_HISTORY");
        return lines;
    }
    HistRecord record = store.hist.back();
    store.hist.pop_back();
    string kind_name = "pref";
    if (record.kind == K_ADD) {
        remove_game(store, record.id);
        kind_name = "add";
    } else if (record.kind == K_DEL) {
        insert_game(store, record.snapshot);
        kind_name = "del";
    } else if (record.kind == K_UPDATE) {
        undo_update(store, record);
        kind_name = "update";
    } else if (record.kind == K_PREF) {
        undo_pref(store, record);
        kind_name = "pref";
    }
    store.undos += 1;
    lines.push_back("OK UNDO " + kind_name);
    return lines;
}
