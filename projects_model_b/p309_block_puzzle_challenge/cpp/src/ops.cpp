#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
Run &active_run(Registry &registry) {
    Run *run = registry.active();
    if (run == nullptr) fail("NO_ACTIVE", Status::NotFound);
    return *run;
}

string hand_text(const vector<string> &hand) {
    string text;
    for (size_t i = 0; i < hand.size(); ++i) {
        if (i > 0) text += ",";
        text += hand[i];
    }
    return text;
}

string placement_error(const Run &run, const string &shape, i64 row, i64 col) {
    for (const auto &offset : shape_cells(shape)) {
        i64 r = row + offset.first;
        i64 c = col + offset.second;
        if (r < 0 || r >= kBoardSize || c < 0 || c >= kBoardSize) return "BOUNDS";
    }
    if (!fits(run, shape, row, col)) return "OCCUPIED";
    return "";
}
} // namespace

vector<string> engine::init_game(Registry &registry, Journal &journal, const Args &args) {
    ensure_keys(args, {"level", "target"});
    i64 level = require_int(args, "level", 1, 5);
    i64 target = optional_int(args, "target", 1, 60).value_or(5 + 5 * level);
    registry.abandon_active();
    Run *run = registry.create(level, target);
    journal.reset();
    ostringstream out;
    out << "OK run=" << run->id << " level=" << run->level
        << " target=" << run->target << " hand=" << hand_text(run->hand);
    return {out.str()};
}

vector<string> engine::place_block(Registry &registry, Journal &journal, const Args &args) {
    ensure_keys(args, {"slot", "row", "col"});
    i64 slot = require_int(args, "slot", 0, 2);
    i64 row = require_int(args, "row", 0, 7);
    i64 col = require_int(args, "col", 0, 7);
    Run &run = active_run(registry);
    if (run.status != "active") fail("GAME_OVER", Status::Ok);
    string shape = run.hand[static_cast<size_t>(slot)];
    string problem = placement_error(run, shape, row, col);
    if (!problem.empty()) fail(problem, Status::Ok);
    journal.capture(run);
    const auto &offsets = shape_cells(shape);
    for (const auto &offset : offsets) {
        run.board[static_cast<size_t>(row + offset.first)]
                  [static_cast<size_t>(col + offset.second)] = 1;
    }
    i64 base = static_cast<i64>(offsets.size()) * 2;
    int cleared = clear_lines(run);
    run.combo = cleared > 0 ? run.combo + 1 : 0;
    i64 bonus = 5LL * cleared * (cleared + 1);
    i64 delta = base + bonus;
    run.score += delta;
    run.lines += cleared;
    ++run.moves;
    run.move_scores.push_back(delta);
    advance_hand(run, slot);
    if (run.lines >= run.target) run.status = "complete";
    else if (!any_placement(run)) run.status = "stuck";
    else run.status = "active";
    ostringstream out;
    out << "OK run=" << run.id << " move=" << run.moves << " slot=" << slot
        << " shape=" << shape << " cells=" << offsets.size() << " lines=" << cleared
        << " score=" << run.score << " status=" << run.status;
    return {out.str()};
}

vector<string> engine::undo_moves(Registry &registry, Journal &journal, const Args &args) {
    ensure_keys(args, {"count"});
    i64 count = optional_int(args, "count", 1, 5).value_or(1);
    Run &run = active_run(registry);
    i64 applied = journal.rollback(run, count);
    if (applied == 0) fail("UNDO_EMPTY", Status::Empty);
    ostringstream out;
    out << "OK undo=" << applied << " run=" << run.id << " move=" << run.moves
        << " score=" << run.score << " lines=" << run.lines
        << " status=" << run.status;
    return {out.str()};
}
