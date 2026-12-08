#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry& registry, JournalLog& journal)
    : registry_(registry), journal_(journal) {}

bool OperationEngine::validCoordinates(i64 x1, i64 y1, i64 x2, i64 y2) const {
    if (x1 < 0 || y1 < 0 || x2 < 0 || y2 < 0) {
        return false;
    }
    if (x1 >= registry_.board.width || x2 >= registry_.board.width) {
        return false;
    }
    return y1 < registry_.board.height && y2 < registry_.board.height;
}

StartResult OperationEngine::start(const vector<i64>& args) {
    StartResult result{};
    if (args.size() < 4) {
        result.error = "SYNTAX";
        return result;
    }
    const i64 width = args[0];
    const i64 height = args[1];
    const i64 moves = args[2];
    const i64 target = args[3];
    if (width < MIN_SIZE || width > MAX_SIZE || height < MIN_SIZE || height > MAX_SIZE) {
        result.error = "BAD_ARG";
        return result;
    }
    if (moves < 1 || moves > 500 || target < 3 || target > 1000) {
        result.error = "BAD_ARG";
        return result;
    }
    const size_t expected = static_cast<size_t>(width * height);
    if (args.size() != expected + 4) {
        result.error = "SYNTAX";
        return result;
    }
    vector<int> values;
    values.reserve(expected);
    for (size_t index = 4; index < args.size(); ++index) {
        values.push_back(static_cast<int>(args[index]));
    }
    const BoardBuild built = buildBoard(static_cast<int>(width), static_cast<int>(height), values);
    if (!built.ok) {
        result.error = built.error;
        return result;
    }
    registry_.start(built.board, moves, target);
    journal_.clear();
    result.ok = true;
    result.info = InitInfo{width, height, moves, target};
    return result;
}

SwapResult OperationEngine::swap(i64 x1, i64 y1, i64 x2, i64 y2) {
    SwapResult result{};
    if (!registry_.hasGame()) {
        result.error = "NO_GAME";
        return result;
    }
    if (!registry_.active) {
        result.error = "GAME_OVER";
        return result;
    }
    ++registry_.attempts;
    if (!validCoordinates(x1, y1, x2, y2)) {
        ++registry_.invalid;
        result.error = "BAD_ARG";
        return result;
    }
    const i64 distance = std::llabs(x1 - x2) + std::llabs(y1 - y2);
    if (distance != 1) {
        ++registry_.invalid;
        result.error = "NOT_ADJACENT";
        return result;
    }
    const int first = static_cast<int>(x1);
    const int secondX = static_cast<int>(x2);
    const int firstY = static_cast<int>(y1);
    const int secondY = static_cast<int>(y2);
    if (registry_.board.get(first, firstY) == registry_.board.get(secondX, secondY)) {
        ++registry_.invalid;
        result.error = "SAME_COLOR";
        return result;
    }
    const Snapshot saved = registry_.snapshot();
    registry_.board.swapCells(first, firstY, secondX, secondY);
    if (!hasMatch(registry_.board)) {
        registry_.board.swapCells(first, firstY, secondX, secondY);
        ++registry_.invalid;
        result.error = "NO_MATCH";
        return result;
    }
    journal_.record(saved);
    ++registry_.valid;
    i64 chain = 0;
    i64 total = 0;
    while (true) {
        const int removed = clearMatches(registry_.board);
        if (removed == 0) {
            break;
        }
        ++chain;
        total += removed;
        registry_.score += static_cast<i64>(removed) * 100 * chain;
        applyGravity(registry_.board);
    }
    registry_.cleared += total;
    registry_.maxChain = std::max(registry_.maxChain, chain);
    registry_.completeSwap(1);
    result.ok = true;
    result.info = SwapInfo{chain, total, registry_.score, registry_.movesLeft};
    return result;
}

UndoResult OperationEngine::undo() {
    UndoResult result{};
    if (!registry_.hasGame()) {
        result.error = "NO_GAME";
        return result;
    }
    if (!journal_.restore(registry_)) {
        result.error = "EMPTY_HISTORY";
        return result;
    }
    ++registry_.undos;
    result.ok = true;
    result.info = UndoInfo{registry_.movesLeft, registry_.score, registry_.cleared};
    return result;
}

FilterResult OperationEngine::filterColor(i64 color) {
    FilterResult result{};
    if (!registry_.hasGame()) {
        result.error = "NO_GAME";
        return result;
    }
    if (color < 1 || color > COLOR_COUNT) {
        result.error = "BAD_ARG";
        return result;
    }
    result.ok = true;
    result.color = static_cast<int>(color);
    return result;
}
