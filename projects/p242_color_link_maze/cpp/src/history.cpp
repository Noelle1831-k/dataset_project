#include "app.hpp"

const int NODE_KIND = 0;
const int LINK_KIND = 1;

void push_node(Store &store, int color, int r, int c) {
    HistoryEntry entry;
    entry.kind = NODE_KIND;
    entry.color = color;
    Coord cell;
    cell.r = r;
    cell.c = c;
    entry.cells.push_back(cell);
    entry.prev.push_back(0);
    store.push_history(entry);
}

void push_link(Store &store, int color, const std::vector<Coord> &cells,
               const std::vector<int> &prev) {
    HistoryEntry entry;
    entry.kind = LINK_KIND;
    entry.color = color;
    entry.cells = cells;
    entry.prev = prev;
    store.push_history(entry);
}

int depth(const Store &store) {
    return static_cast<int>(store.history.size());
}

bool undo(Store &store, std::string &line) {
    HistoryEntry entry;
    if (!store.pop_history(entry)) {
        return false;
    }
    if (entry.kind == NODE_KIND) {
        int r = entry.cells[0].r;
        int c = entry.cells[0].c;
        store.put(r, c, 0);
        store.remove_anchor(entry.color, r, c);
        line = "OK UNDO NODE " + std::to_string(entry.color) + " " +
               std::to_string(r) + " " + std::to_string(c);
        return true;
    }
    for (std::size_t i = 0; i < entry.cells.size(); i += 1) {
        store.put(entry.cells[i].r, entry.cells[i].c, entry.prev[i]);
    }
    store.clear_link(entry.color);
    line = "OK UNDO LINK " + std::to_string(entry.color) + " " +
           std::to_string(static_cast<int>(entry.cells.size()));
    return true;
}
