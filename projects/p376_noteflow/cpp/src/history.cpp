#include "app.hpp"

void history_record(App &app, const HistoryEntry &entry) {
    app.history.push_back(entry);
    if (static_cast<int>(app.history.size()) > HISTORY_LIMIT) {
        app.history.erase(app.history.begin());
    }
}

void history_clear(App &app) {
    app.history.clear();
}

std::string undo_last(App &app) {
    if (app.history.empty()) {
        return "";
    }
    HistoryEntry entry = app.history.back();
    app.history.pop_back();
    if (entry.act == "ADD") {
        remove_note_raw(app, entry.id);
    } else if (entry.act == "EDIT") {
        app.notes[entry.id] = entry.note;
    } else if (entry.act == "REMOVE") {
        add_note_raw(app, entry.note);
        for (const std::string &other : entry.neighbors) {
            if (has_note(app, other)) {
                set_link_raw(app, entry.id, other, 1);
            }
        }
    } else if (entry.act == "LINK") {
        set_link_raw(app, entry.a, entry.b, entry.prev);
    } else {
        return "UNKNOWN";
    }
    return entry.act;
}
