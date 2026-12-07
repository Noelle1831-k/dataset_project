#include "common.hpp"
using namespace std;
using namespace engine;

Engine::Engine() : registry_(), journal_(), difficulty_("EASY"), moves_(0), hint_count_(0), undos_(0) {
    init_state("EASY");
}

void Engine::init_state(const string &difficulty) {
    difficulty_ = difficulty;
    registry_.load_cells(build_cells(difficulty));
    journal_.clear();
    moves_ = 0;
    hint_count_ = 0;
    undos_ = 0;
}

Snapshot Engine::counters() const {
    Snapshot snapshot{};
    snapshot.moves = moves_;
    snapshot.hints = hint_count_;
    snapshot.undos = undos_;
    return snapshot;
}

void Engine::restore_counters(const Snapshot &snapshot) {
    moves_ = snapshot.moves;
    hint_count_ = snapshot.hints;
    undos_ = snapshot.undos;
}

string Engine::init(const Request &request) {
    init_state(request.has_difficulty ? request.difficulty : "EASY");
    int filled = registry_.filled();
    string label = difficulty_;
    transform(label.begin(), label.end(), label.begin(), [](char ch) { return static_cast<char>(tolower(static_cast<unsigned char>(ch))); });
    return "OK INIT difficulty=" + label + " givens=" + to_string(filled) + " filled=" + to_string(filled);
}

string Engine::place(const Request &request) {
    int row = request.numbers.at("R");
    int col = request.numbers.at("C");
    int value = request.numbers.at("V");
    if (row < 1 || row > 9 || col < 1 || col > 9) throw EngineError("ERR_SCOPE");
    if (value < 1 || value > 9) throw EngineError("ERR_ARG");
    if (registry_.is_given(row, col)) throw EngineError("ERR_FIXED");
    if (registry_.occupied(row, col)) throw EngineError("ERR_OCCUPIED");
    if (registry_.would_conflict(row, col, value)) throw EngineError("ERR_CONFLICT");
    Snapshot before = counters();
    journal_.record(registry_, before.moves, before.hints, before.undos);
    registry_.assign(row, col, value);
    ++moves_;
    return "OK PLACE r=" + to_string(row) + " c=" + to_string(col) + " v=" + to_string(value) +
           " filled=" + to_string(registry_.filled()) + " errors=" + to_string(registry_.conflict_units());
}

string Engine::remove(const Request &request) {
    int row = request.numbers.at("R");
    int col = request.numbers.at("C");
    if (row < 1 || row > 9 || col < 1 || col > 9) throw EngineError("ERR_SCOPE");
    if (registry_.is_given(row, col)) throw EngineError("ERR_FIXED");
    if (!registry_.occupied(row, col)) throw EngineError("ERR_EMPTY_CELL");
    Snapshot before = counters();
    journal_.record(registry_, before.moves, before.hints, before.undos);
    registry_.clear_cell(row, col);
    ++moves_;
    return "OK REMOVE r=" + to_string(row) + " c=" + to_string(col) +
           " filled=" + to_string(registry_.filled()) + " errors=" + to_string(registry_.conflict_units());
}

string Engine::hint(const Request &) {
    optional<Hint> choice = best_hint(registry_);
    if (!choice) throw EngineError("ERR_NO_HINT");
    Snapshot before = counters();
    journal_.record(registry_, before.moves, before.hints, before.undos);
    ++hint_count_;
    return "OK HINT r=" + to_string(choice->row) + " c=" + to_string(choice->col) +
           " v=" + to_string(choice->value) + " candidates=" + to_string(choice->candidates);
}

string Engine::undo(const Request &request) {
    int amount = request.numbers.at("N");
    if (amount < 1) throw EngineError("ERR_ARG");
    int restored = 0;
    for (int step = 0; step < amount; ++step) {
        optional<Snapshot> snapshot = journal_.pop();
        if (!snapshot) break;
        registry_.restore_grid(snapshot->grid);
        restore_counters(*snapshot);
        ++undos_;
        ++restored;
    }
    if (restored == 0) throw EngineError("ERR_EMPTY");
    return "OK UNDO n=" + to_string(restored) + " history=" + to_string(journal_.size()) +
           " moves=" + to_string(moves_);
}

string Engine::check(const Request &) {
    int filled = registry_.filled();
    int errors = registry_.conflict_units();
    int candidates = total_candidates(registry_);
    bool solved = filled == 81 && errors == 0;
    Status status = errors > 0 ? Status::Conflict : (filled == 81 ? Status::Solved : Status::Progress);
    int score = calculate_score(filled, difficulty_, moves_, hint_count_, undos_, solved);
    return format_check(status_text(status), filled, errors, candidates, score);
}

string Engine::stats(const Request &) {
    int filled = registry_.filled();
    int errors = registry_.conflict_units();
    int candidates = total_candidates(registry_);
    bool solved = filled == 81 && errors == 0;
    int score = calculate_score(filled, difficulty_, moves_, hint_count_, undos_, solved);
    return format_stats(difficulty_, filled, errors, candidates, moves_, hint_count_, undos_, score, solved);
}
