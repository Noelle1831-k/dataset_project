#include "app.hpp"

bool same_cell(const Coord &a, const Coord &b) {
    return a.r == b.r && a.c == b.c;
}

bool duplicate_cell(const std::vector<Coord> &coords) {
    for (std::size_t i = 0; i < coords.size(); i += 1) {
        for (std::size_t j = 0; j < i; j += 1) {
            if (same_cell(coords[i], coords[j])) {
                return true;
            }
        }
    }
    return false;
}

bool gap_cell(const std::vector<Coord> &coords) {
    for (std::size_t i = 1; i < coords.size(); i += 1) {
        int dr = coords[i - 1].r - coords[i].r;
        if (dr < 0) {
            dr = -dr;
        }
        int dc = coords[i - 1].c - coords[i].c;
        if (dc < 0) {
            dc = -dc;
        }
        if (dr + dc != 1) {
            return true;
        }
    }
    return false;
}

std::vector<std::string> apply_node(Store &store, long long color,
                                    long long r, long long c) {
    std::vector<std::string> out;
    if (!color_ok(color)) {
        out.push_back("ERR COLOR");
        return out;
    }
    if (!cell_ok(store.rows, store.cols, r, c)) {
        out.push_back("ERR RANGE");
        return out;
    }
    int row = static_cast<int>(r);
    int col = static_cast<int>(c);
    if (store.get(row, col) != 0) {
        out.push_back("ERR OCCUPIED");
        return out;
    }
    int hue = static_cast<int>(color);
    if (store.anchor_count(hue) >= 2) {
        out.push_back("ERR LIMIT");
        return out;
    }
    if (!store.add_anchor(hue, row, col)) {
        out.push_back("ERR LIMIT");
        return out;
    }
    store.put(row, col, hue);
    push_node(store, hue, row, col);
    int count = store.anchor_count(hue);
    std::string line = "OK NODE " + std::to_string(hue) + " " +
                       std::to_string(row) + " " + std::to_string(col) +
                       " " + std::to_string(count);
    out.push_back(line);
    return out;
}

std::vector<std::string> apply_link(Store &store, long long color,
                                    const std::vector<Coord> &coords) {
    std::vector<std::string> out;
    if (!color_ok(color)) {
        out.push_back("ERR COLOR");
        return out;
    }
    int count = static_cast<int>(coords.size());
    if (count < 2 || count > MAX_PATH) {
        out.push_back("ERR RANGE");
        return out;
    }
    for (std::size_t i = 0; i < coords.size(); i += 1) {
        if (!cell_ok(store.rows, store.cols, coords[i].r, coords[i].c)) {
            out.push_back("ERR RANGE");
            return out;
        }
    }
    int hue = static_cast<int>(color);
    if (store.anchor_count(hue) != 2) {
        out.push_back("ERR ANCHOR");
        return out;
    }
    if (store.has_link(hue)) {
        out.push_back("ERR EXISTS");
        return out;
    }
    if (duplicate_cell(coords)) {
        out.push_back("ERR DUPCOORD");
        return out;
    }
    if (gap_cell(coords)) {
        out.push_back("ERR GAP");
        return out;
    }
    std::vector<Coord> ends = store.anchors_of(hue);
    const Coord &head = coords[0];
    const Coord &tail = coords[count - 1];
    bool forward = same_cell(head, ends[0]) && same_cell(tail, ends[1]);
    bool backward = same_cell(head, ends[1]) && same_cell(tail, ends[0]);
    if (!forward && !backward) {
        out.push_back("ERR ENDPOINT");
        return out;
    }
    for (std::size_t i = 0; i < coords.size(); i += 1) {
        int current = store.get(coords[i].r, coords[i].c);
        if (current != 0 && current != hue) {
            out.push_back("ERR BLOCKED");
            return out;
        }
    }
    std::vector<int> prev;
    for (std::size_t i = 0; i < coords.size(); i += 1) {
        prev.push_back(store.get(coords[i].r, coords[i].c));
    }
    for (std::size_t i = 0; i < coords.size(); i += 1) {
        store.put(coords[i].r, coords[i].c, hue);
    }
    store.set_link(hue, coords);
    push_link(store, hue, coords, prev);
    int added = 100 + 10 * (count - 2);
    std::string line = "OK LINK " + std::to_string(hue) + " " +
                       std::to_string(count) + " " + std::to_string(added);
    out.push_back(line);
    return out;
}
