#include "app.hpp"

History g_history;

void history_clear() {
    g_history.stack.clear();
}

int history_record(const std::string &operation, const std::string &item_id) {
    Snapshot entry;
    entry.op = operation;
    entry.item_id = item_id;
    entry.items = store_clone_items();
    g_history.stack.push_back(entry);
    return history_depth();
}

int history_depth() {
    return static_cast<int>(g_history.stack.size());
}

std::vector<std::string> history_undo() {
    std::vector<std::string> lines;
    if (g_history.stack.empty()) {
        lines.push_back("ERR NOTHING");
        return lines;
    }
    Snapshot entry = g_history.stack.back();
    g_history.stack.pop_back();
    store_replace_all(entry.items);
    lines.push_back("OK UNDO " + entry.op + "|" + entry.item_id);
    return lines;
}
