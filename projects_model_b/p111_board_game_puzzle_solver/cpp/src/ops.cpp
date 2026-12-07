#include "common.hpp"
using namespace std;
using namespace engine;

void Engine::ready() const {
    if (!initialized) {
        throw InputError("NO_INIT");
    }
}

vector<string> Engine::init(const map<string, string> &args) {
    require_exact(args, {"rows", "cols", "budget", "goal"});
    const int next_rows = static_cast<int>(int_arg(args, "rows", 2, 16));
    const int next_cols = static_cast<int>(int_arg(args, "cols", 2, 16));
    const i64 next_budget = int_arg(args, "budget", 1, 500);
    const i64 next_goal = int_arg(args, "goal", 0, 100000);
    registry.reset(next_rows, next_cols);
    journal.reset();
    initialized = true;
    rows = next_rows;
    cols = next_cols;
    budget = next_budget;
    remaining = next_budget;
    goal = next_goal;
    score = 0;
    moves = 0;
    return {"OK INIT rows=" + to_string(rows) + " cols=" + to_string(cols) +
            " budget=" + to_string(budget) + " goal=" + to_string(goal)};
}

vector<string> Engine::add(const map<string, string> &args) {
    ready();
    require_exact(args, {"id", "x", "y", "value", "cost", "kind"});
    const string piece_id = id_arg(args);
    const int x = static_cast<int>(int_arg(args, "x", 0, rows - 1));
    const int y = static_cast<int>(int_arg(args, "y", 0, cols - 1));
    const int value = static_cast<int>(int_arg(args, "value", 1, 999));
    const int cost = static_cast<int>(int_arg(args, "cost", 1, 200));
    const Kind kind = parse_kind_text(args.at("kind"));
    const Piece piece = make_piece(piece_id, x, y, value, cost, kind);
    check_invariants(piece, rows, cols);
    registry.add(piece);
    journal.record("ADD", piece_id, moves);
    return {"OK ADD id=" + piece_id + " x=" + to_string(x) + " y=" +
            to_string(y) + " value=" + to_string(value) + " cost=" +
            to_string(cost) + " kind=" + kind_text(kind) + " points=" +
            to_string(points_for(piece)) + " status=STAGED"};
}

vector<string> Engine::play(const map<string, string> &args) {
    ready();
    require_exact(args, {"id"});
    const string piece_id = id_arg(args);
    Piece *piece = registry.find(piece_id);
    if (piece == nullptr) {
        throw InputError("NOT_FOUND");
    }
    if (piece->status != Status::Staged) {
        throw InputError("STATE");
    }
    string owner;
    if (registry.cell_owner(piece->x, piece->y, owner)) {
        throw InputError("OCCUPIED");
    }
    if (static_cast<i64>(piece->cost) > remaining) {
        throw InputError("BUDGET");
    }
    const Snapshot frame{piece_id, remaining, score, moves};
    journal.push(frame);
    registry.reserve(*piece);
    remaining -= piece->cost;
    score += points_for(*piece);
    ++moves;
    piece->played_tick = moves;
    journal.record("PLAY", piece_id, moves);
    return {"OK PLAY id=" + piece_id + " tick=" + to_string(moves) +
            " score=" + to_string(score) + " budget_remaining=" +
            to_string(remaining)};
}

vector<string> Engine::undo(const map<string, string> &args) {
    ready();
    reject_args(args);
    Snapshot frame;
    if (!journal.pop(frame)) {
        throw InputError("EMPTY");
    }
    Piece *piece = registry.find(frame.piece_id);
    if (piece == nullptr) {
        throw InputError("EMPTY");
    }
    registry.release(*piece);
    remaining = frame.budget_remaining;
    score = frame.score;
    moves = frame.moves;
    journal.record("UNDO", piece->id, moves);
    return {"OK UNDO id=" + piece->id + " tick=" + to_string(moves) +
            " score=" + to_string(score) + " budget_remaining=" +
            to_string(remaining)};
}

vector<string> Engine::evaluate(const map<string, string> &args) {
    ready();
    reject_args(args);
    return {format_eval(evaluate_state(*this))};
}

vector<string> Engine::query(const map<string, string> &args) {
    ready();
    const vector<const Piece *> selected = run_query(registry, args);
    vector<string> lines{"RESULT count=" + to_string(selected.size())};
    for (const Piece *piece : selected) {
        lines.push_back("PIECE id=" + piece->id + " x=" +
                        to_string(piece->x) + " y=" + to_string(piece->y) +
                        " value=" + to_string(piece->value) + " cost=" +
                        to_string(piece->cost) + " kind=" +
                        kind_text(piece->kind) + " status=" +
                        status_text(piece->status) + " points=" +
                        to_string(points_for(*piece)));
    }
    return lines;
}

vector<string> Engine::stats(const map<string, string> &args) {
    ready();
    reject_args(args);
    return {format_stats(stats_state(*this))};
}
