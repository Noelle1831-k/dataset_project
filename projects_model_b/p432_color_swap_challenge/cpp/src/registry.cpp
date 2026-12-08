#include "common.hpp"

using namespace std;
using namespace engine;

Registry::Registry()
    : board(), hasBoard(false), movesLeft(0), moveLimit(0), target(0), score(0), cleared(0),
      maxChain(0), active(false), games(0), attempts(0), valid(0), invalid(0), undos(0) {}

bool Registry::hasGame() const {
    return hasBoard;
}

void Registry::start(const Board& source, i64 moves, i64 targetValue) {
    ++games;
    board = source.clone();
    hasBoard = true;
    movesLeft = moves;
    moveLimit = moves;
    target = targetValue;
    score = 0;
    cleared = 0;
    maxChain = 0;
    active = true;
}

bool Registry::updateActive() {
    active = hasGame() && movesLeft > 0 && cleared < target;
    return active;
}

void Registry::completeSwap(i64 movesUsed) {
    movesLeft = std::max<i64>(0, movesLeft - movesUsed);
    updateActive();
}

Snapshot Registry::snapshot() const {
    Snapshot saved;
    saved.board = board.clone();
    saved.movesLeft = movesLeft;
    saved.score = score;
    saved.cleared = cleared;
    saved.maxChain = maxChain;
    saved.active = active;
    return saved;
}

void Registry::restore(const Snapshot& saved) {
    board = saved.board.clone();
    movesLeft = saved.movesLeft;
    score = saved.score;
    cleared = saved.cleared;
    maxChain = saved.maxChain;
    updateActive();
}

i64 Registry::cellCount(int color) const {
    if (!hasBoard) {
        return 0;
    }
    return std::count(board.cells.begin(), board.cells.end(), color);
}

i64 Registry::filledCount() const {
    if (!hasBoard) {
        return 0;
    }
    return std::count_if(board.cells.begin(), board.cells.end(), [](int value) { return value != 0; });
}
