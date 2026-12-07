#include "app.hpp"

Entry::Entry(const std::string &op_text, const std::string &id, bool present, const Image &state) {
    op = op_text;
    image_id = id;
    has_snapshot = present;
    snapshot = state;
}

History::History() {
    limit = 200;
}

void History::push_absent(const std::string &op, const std::string &image_id) {
    entries.push_back(Entry(op, image_id, false, Image()));
    if (static_cast<int>(entries.size()) > limit) {
        entries.erase(entries.begin());
    }
}

void History::push_snapshot(const std::string &op, const std::string &image_id, const Image &state) {
    entries.push_back(Entry(op, image_id, true, state));
    if (static_cast<int>(entries.size()) > limit) {
        entries.erase(entries.begin());
    }
}

int History::depth() const {
    return static_cast<int>(entries.size());
}

std::string History::undo(Store &store) {
    if (entries.empty()) {
        throw Err("EMPTY_UNDO");
    }
    Entry entry = entries.back();
    entries.pop_back();
    if (!entry.has_snapshot) {
        store.discard(entry.image_id);
    } else {
        store.restore(entry.snapshot);
    }
    return entry.op;
}
