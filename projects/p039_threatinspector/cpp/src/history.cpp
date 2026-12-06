#include "app.hpp"

void push_entry(History &hist, const Entry &entry) {
    if (static_cast<int>(hist.entries.size()) >= HISTORY_LIMIT) {
        hist.entries.erase(hist.entries.begin());
    }
    hist.entries.push_back(entry);
}

bool pop_entry(History &hist, Entry &out) {
    if (hist.entries.empty()) {
        return false;
    }
    out = hist.entries.back();
    hist.entries.pop_back();
    return true;
}

static void restore_snapshot(Store &st, const Entry &entry) {
    Rec *rec = find_record(st, entry.id);
    if (rec == NULL) {
        return;
    }
    rec->name = entry.snap.name;
    rec->score = entry.snap.score;
    rec->size = entry.snap.size;
    rec->cls = entry.snap.cls;
    rec->flags = entry.snap.flags;
    rec->quarantined = entry.snap.quarantined;
}

std::vector<std::string> apply_undo(Store &st, History &hist) {
    Entry entry;
    std::vector<std::string> lines;
    if (!pop_entry(hist, entry)) {
        return error_line("EMPTY_HISTORY");
    }
    if (entry.kind == "ADD") {
        erase_record(st, entry.id);
    } else if (entry.kind == "REMOVE") {
        insert_record(st, entry.snap);
    } else {
        restore_snapshot(st, entry);
    }
    lines.push_back("OK UNDO " + entry.kind + " " + entry.id);
    return lines;
}
