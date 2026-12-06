#include "app.hpp"

void History::clear() {
    snapshots.clear();
}

void History::record(const Board &board) {
    snapshots.push_back(board.snapshot());
}

std::size_t History::depth() const {
    return snapshots.size();
}

std::string History::undo(Board &board,
                          const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARG";
    }
    ll count = 0;
    if (!bounded_int(args[0], 0, 1000000, count)) {
        return "ERR ARG";
    }
    if (count > static_cast<ll>(snapshots.size())) {
        return "ERR RANGE";
    }
    ll steps = 0;
    while (steps < count) {
        Snapshot snap = snapshots.back();
        snapshots.pop_back();
        board.restore(snap);
        steps += 1;
    }
    return "OK UNDO " + std::to_string(count);
}
