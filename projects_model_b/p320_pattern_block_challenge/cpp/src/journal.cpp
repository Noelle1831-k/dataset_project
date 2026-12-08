#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

void Journal::clear() {
    stack_.clear();
}

void Journal::push(const Snapshot& snapshot) {
    stack_.push_back(snapshot);
}

optional<Snapshot> Journal::pop() {
    if (stack_.empty()) return nullopt;
    Snapshot snapshot = stack_.back();
    stack_.pop_back();
    return snapshot;
}

int Journal::depth() const {
    return static_cast<int>(stack_.size());
}

Snapshot capture(const Game& game) {
    Snapshot snapshot;
    snapshot.level = game.level;
    snapshot.rows = game.rows;
    snapshot.cols = game.cols;
    snapshot.blocks = game.registry.all();
    return snapshot;
}

void restore(Game& game, const Snapshot& snapshot) {
    game.level = snapshot.level;
    game.rows = snapshot.rows;
    game.cols = snapshot.cols;
    game.registry.restore(snapshot.blocks);
}

string undo(Game& game, const Args& args) {
    int steps = needIntDefault(args, "steps", 1);
    if (steps < 1 || steps > 100) throw LexError("BOUNDS");
    if (game.journal.depth() == 0) throw LexError("EMPTY");
    int actual = min(steps, game.journal.depth());
    for (int count = 0; count < actual; count++) {
        auto snapshot = game.journal.pop();
        if (!snapshot.has_value()) throw LexError("EMPTY");
        restore(game, *snapshot);
    }
    ostringstream out;
    out << "OK UNDO steps=" << actual << " remaining=" << game.journal.depth()
        << " level=" << game.level << " coverage=" << game.registry.coverage()
        << " target=" << game.rows * game.cols;
    return out.str();
}

} // namespace engine
