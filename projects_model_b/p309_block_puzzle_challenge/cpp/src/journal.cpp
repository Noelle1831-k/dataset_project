#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::reset() {
    stack_.clear();
}

void Journal::capture(const Run &run) {
    Snapshot snap;
    snap.run_id = run.id;
    snap.board = run.board;
    snap.score = run.score;
    snap.lines = run.lines;
    snap.moves = run.moves;
    snap.combo = run.combo;
    snap.status = run.status;
    snap.hand = run.hand;
    snap.next_index = run.next_index;
    snap.move_scores = run.move_scores;
    stack_.push_back(std::move(snap));
    if (stack_.size() > limit_) stack_.erase(stack_.begin());
}

i64 Journal::rollback(Run &run, i64 count) {
    i64 applied = 0;
    while (applied < count && !stack_.empty()) {
        Snapshot snap = std::move(stack_.back());
        stack_.pop_back();
        if (snap.run_id != run.id) continue;
        run.board = std::move(snap.board);
        run.score = snap.score;
        run.lines = snap.lines;
        run.moves = snap.moves;
        run.combo = snap.combo;
        run.status = snap.status;
        run.hand = std::move(snap.hand);
        run.next_index = snap.next_index;
        run.move_scores = std::move(snap.move_scores);
        ++applied;
    }
    return applied;
}

size_t Journal::depth() const {
    return stack_.size();
}
