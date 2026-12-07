#include "common.hpp"

using namespace std;
using namespace engine;

Board &OperationEngine::start(int rows, int cols, int level, int colors) {
    board_ = make_unique<Board>(dom_board(rows, cols, level, colors));
    registry_.reset();
    journal_.clear();
    return *board_;
}

Board &OperationEngine::require_board() {
    if (!board_) throw CliError{"STATE"};
    return *board_;
}

const Board &OperationEngine::require_board() const {
    if (!board_) throw CliError{"STATE"};
    return *board_;
}

LinkEvent OperationEngine::link(int r1, int c1, int r2, int c2) {
    Board &board = require_board();
    if (board.moves <= 0) throw CliError{"LIMIT"};
    if (!dom_in_bounds(board, r1, c1) || !dom_in_bounds(board, r2, c2)) throw CliError{"BOUNDS"};
    int color = dom_color_at(board, r1, c1);
    if (color == 0 || color != dom_color_at(board, r2, c2)) throw CliError{"COLOR"};
    if (abs(r1 - r2) + abs(c1 - c2) != 1) throw CliError{"ADJ"};

    Board snapshot = dom_clone(board);
    i64 old_score = board.score;
    int new_combo = board.prev_color == color ? static_cast<int>(board.combo) + 1 : 1;
    int size = dom_clear_component(board, r1, c1);
    i64 base = 30 + board.level * 8 + size * 10 + (board.colors - color) * 3;
    i64 gain = base * new_combo;
    Link link = registry_.add(color, size, gain, new_combo);
    journal_.record(snapshot, link.id);

    board.score += gain;
    board.moves -= 1;
    board.combo = new_combo;
    board.prev_color = color;
    board.cleared += size;
    LinkEvent event;
    event.id = link.id;
    event.color = color;
    event.size = size;
    event.combo = new_combo;
    event.gain = gain;
    event.score = board.score;
    event.moves = board.moves;
    event.crossed = old_score < board.target && board.score >= board.target;
    event.target = board.target;
    return event;
}

UndoEvent OperationEngine::undo(int count) {
    require_board();
    if (count > journal_.depth()) throw CliError{"EMPTY"};
    for (int index = 0; index < count; ++index) {
        board_ = make_unique<Board>(journal_.replay(registry_));
    }
    const Board &current = *board_;
    UndoEvent event;
    event.count = count;
    event.depth = journal_.depth();
    event.score = current.score;
    event.moves = current.moves;
    return event;
}

Registry &OperationEngine::registry() {
    return registry_;
}

const Registry &OperationEngine::registry() const {
    return registry_;
}
