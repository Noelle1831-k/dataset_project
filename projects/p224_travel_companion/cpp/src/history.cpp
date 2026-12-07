#include "app.hpp"

static void restore_field(Leg &leg, const Leg &snapshot, const string &field) {
    if (field == "name") {
        leg.name = snapshot.name;
    } else if (field == "mode") {
        leg.mode = snapshot.mode;
    } else if (field == "start") {
        leg.start = snapshot.start;
    } else if (field == "end") {
        leg.end = snapshot.end;
    } else if (field == "dist") {
        leg.dist = snapshot.dist;
    } else {
        leg.cost = snapshot.cost;
    }
}

static string apply_inverse(Store &st, const HistoryEntry &entry) {
    if (entry.kind == "add") {
        store_remove(st, entry.id);
        return entry.kind;
    }
    if (entry.kind == "update") {
        Leg *leg = store_get(st, entry.id);
        if (leg != NULL) {
            restore_field(*leg, entry.snapshot, entry.field);
        }
        return entry.kind;
    }
    store_insert(st, entry.snapshot);
    return entry.kind;
}

vector<string> undo_last(Store &st) {
    if (st.history.empty()) {
        throw AppError("EMPTY");
    }
    HistoryEntry entry = st.history.back();
    st.history.pop_back();
    string kind = apply_inverse(st, entry);
    vector<string> lines;
    lines.push_back("OK UNDO " + kind + " " + entry.id + " " +
                    std::to_string(store_count(st)));
    return lines;
}
