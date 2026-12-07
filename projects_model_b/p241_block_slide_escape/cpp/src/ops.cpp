#include "common.hpp"

namespace engine {
using namespace std;

string OperationEngine::initialize(int width, int height, Pos start, Pos exit_pos) {
    if (width < MIN_SIZE || width > MAX_SIZE || height < MIN_SIZE || height > MAX_SIZE) {
        return "INIT_BOUNDS";
    }
    Board draft(width, height, start, exit_pos);
    if (!in_bounds(draft, start.first, start.second) ||
        !in_bounds(draft, exit_pos.first, exit_pos.second)) {
        return "INIT_COORD";
    }
    if (start == exit_pos) {
        return "INIT_SAME";
    }
    board_ = draft;
    registry_ = Registry();
    journal_.clear();
    ready_ = true;
    return "";
}

PlaceResult OperationEngine::place(int row, int col) {
    PlaceResult result;
    if (!ready_) { result.error = "NO_INIT"; return result; }
    if (board_.status == "ESCAPED") { result.error = "GAME_OVER"; return result; }
    if (!in_bounds(board_, row, col)) { result.error = "PLACE_BOUNDS"; return result; }
    string reason = validate_coord(board_, row, col);
    if (!reason.empty()) { result.error = reason; return result; }
    if (registry_.at(row, col) != 0) { result.error = "PLACE_OCCUPIED"; return result; }
    if (registry_.count() >= MAX_BLOCKS) { result.error = "PLACE_LIMIT"; return result; }
    journal_.record("PLACE", 0, board_, registry_);
    result.block_id = registry_.add(row, col);
    return result;
}

MoveResult OperationEngine::move(const string& direction) {
    MoveResult result;
    if (!ready_) { result.error = "NO_INIT"; return result; }
    if (board_.status == "ESCAPED") { result.error = "GAME_OVER"; return result; }
    Pos delta;
    if (!direction_delta(direction, delta)) { result.error = "MOVE_ARGS"; return result; }
    int row = board_.player.first;
    int col = board_.player.second;
    int nr = row + delta.first;
    int nc = col + delta.second;
    if (!in_bounds(board_, nr, nc)) { result.error = "MOVE_WALL"; return result; }
    if (registry_.at(nr, nc) == 0) {
        int score = 10 + (Pos(nr, nc) == board_.exit_pos ? 100 : 0);
        journal_.record("MOVE", score, board_, registry_);
        board_.player = Pos(nr, nc);
        board_.moves += 1;
        snap_to_exit(board_);
        result.row = nr;
        result.col = nc;
        return result;
    }
    vector<int> chain;
    int cr = nr;
    int cc = nc;
    while (in_bounds(board_, cr, cc) && registry_.at(cr, cc) != 0) {
        chain.push_back(registry_.at(cr, cc));
        cr += delta.first;
        cc += delta.second;
    }
    if (!in_bounds(board_, cr, cc)) { result.error = "MOVE_BLOCKED"; return result; }
    if (Pos(cr, cc) == board_.exit_pos) { result.error = "MOVE_BLOCKED"; return result; }
    int score = 10 + 5 * static_cast<int>(chain.size());
    journal_.record("MOVE", score, board_, registry_);
    registry_.move_chain(chain, delta.first, delta.second);
    board_.player = Pos(nr, nc);
    board_.moves += 1;
    board_.pushes += 1;
    board_.shifts += static_cast<int>(chain.size());
    snap_to_exit(board_);
    result.row = nr;
    result.col = nc;
    result.shifted = static_cast<int>(chain.size());
    return result;
}

UndoResult OperationEngine::undo(int count) {
    UndoResult result;
    if (!ready_) { result.error = "NO_INIT"; return result; }
    JournalEntry entry;
    int actual = 0;
    if (!journal_.rewind(count, entry, actual)) {
        result.error = "UNDO_EMPTY";
        return result;
    }
    int prior_undos = board_.undos;
    board_ = entry.board.clone();
    registry_.restore(entry.registry);
    board_.undos = prior_undos + actual;
    result.actual = actual;
    return result;
}
}
