#include "app.hpp"

std::string undo(Store &store, int steps) {
    int applied = 0;
    int limit = steps < MAX_HISTORY ? steps : MAX_HISTORY;
    while (applied < limit && store_history_size(store) > 0) {
        Snapshot entry = store.history.back();
        store.history.pop_back();
        store_restore(store, entry.lid, entry);
        applied += 1;
    }
    return "UNDO " + std::to_string(applied) + " " + std::to_string(store_history_size(store));
}

std::string handle_undo(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    std::string code;
    int steps = 0;
    if (!parse_in_range(args[0], 1, 1000, steps, code)) {
        return "ERR " + code;
    }
    return undo(store, steps);
}
