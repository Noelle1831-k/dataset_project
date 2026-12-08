#include "common.hpp"

using namespace std;
using namespace engine;

static void require_game(const Repository &repository) {
    if (!repository.has_game()) {
        throw CliError("ERR NO_GAME");
    }
}

string OperationEngine::initialize(const vector<string> &tokens) {
    const Fields fields = decode_fields(
        vector<string>(tokens.begin() + 1, tokens.end()));
    const vector<string> raw = require_fields(
        fields, {"size", "colors", "moves", "target", "seed"});
    const i64 size = decode_int(raw[0], 3, 9);
    const i64 colors = decode_int(raw[1], 2, 6);
    const i64 moves = decode_int(raw[2], 1, 99);
    const i64 target = decode_int(raw[3], 1, 999);
    const i64 seed = decode_int(raw[4], 0, 65535);
    repository.reset(static_cast<int>(size), static_cast<int>(colors),
                     moves, target, seed);
    journal.clear();
    return "OK INIT size=" + to_string(size) + " colors=" + to_string(colors) +
           " moves=" + to_string(moves) + " target=" + to_string(target) +
           " seed=" + to_string(seed);
}

string OperationEngine::swap(const vector<string> &tokens) {
    require_game(repository);
    if (repository.status != STATUS_ACTIVE) {
        throw CliError("ERR GAME_OVER");
    }
    const Fields fields = decode_fields(
        vector<string>(tokens.begin() + 1, tokens.end()));
    const vector<string> raw = require_fields(fields, {"r1", "c1", "r2", "c2"});
    const int r1 = static_cast<int>(decode_int(raw[0], 0, 99));
    const int c1 = static_cast<int>(decode_int(raw[1], 0, 99));
    const int r2 = static_cast<int>(decode_int(raw[2], 0, 99));
    const int c2 = static_cast<int>(decode_int(raw[3], 0, 99));
    if (!repository.in_bounds(r1, c1) || !repository.in_bounds(r2, c2)) {
        throw CliError("ERR BOUNDS");
    }
    if (!repository.adjacent(r1, c1, r2, c2)) {
        throw CliError("ERR ADJACENCY");
    }

    const Snapshot snapshot = repository.snapshot();
    Board trial = repository.board->clone();
    trial.swap_cells(r1, c1, r2, c2);
    if (trial.find_matches().empty()) {
        throw CliError("ERR NO_MATCH");
    }
    repository.adopt_board(trial);
    const ResolveResult result = repository.board->resolve(true);
    repository.score += result.gain;
    repository.cleared += result.cleared;
    repository.max_combo = max(repository.max_combo, result.combo);
    repository.moves_left -= 1;
    if (repository.cleared >= repository.target) {
        repository.status = STATUS_WON;
    } else if (repository.moves_left == 0) {
        repository.status = STATUS_LOST;
    } else {
        repository.status = STATUS_ACTIVE;
    }

    const Entry entry = build_entry(
        journal.count() + 1, r1, c1, r2, c2,
        result.gain, result.combo, repository.score);
    journal.push(snapshot, entry);
    return "OK SWAP gain=" + to_string(result.gain) + " combo=" +
           to_string(result.combo) + " score=" + to_string(repository.score) +
           " cleared=" + to_string(repository.cleared) + " moves_left=" +
           to_string(repository.moves_left) + " status=" + repository.status;
}

string OperationEngine::undo(const vector<string> &tokens) {
    require_game(repository);
    require_no_fields(tokens);
    Snapshot state;
    Entry entry;
    if (journal.pop(state, entry) != Status::Ok) {
        throw CliError("ERR UNDO_EMPTY");
    }
    repository.restore(state);
    return "OK UNDO moves_left=" + to_string(repository.moves_left) +
           " score=" + to_string(repository.score) + " cleared=" +
           to_string(repository.cleared) + " status=" + repository.status +
           " history=" + to_string(journal.count());
}

string OperationEngine::filter_color(const vector<string> &tokens) {
    require_game(repository);
    const Fields fields = decode_fields(
        vector<string>(tokens.begin() + 1, tokens.end()));
    const int color = static_cast<int>(
        decode_int(require_fields(fields, {"color"})[0], 0, 99));
    if (color >= repository.board->colors) {
        throw CliError("ERR COLOR");
    }
    const vector<pair<int, int>> cells = select_color_cells(repository, color);
    string body;
    for (size_t index = 0; index < cells.size(); ++index) {
        if (index > 0) {
            body += ";";
        }
        body += to_string(cells[index].first) + "," +
                to_string(cells[index].second);
    }
    if (body.empty()) {
        body = "-";
    }
    return "OK FILTER color=" + to_string(color) + " count=" +
           to_string(cells.size()) + " cells=" + body;
}

string OperationEngine::history(const vector<string> &tokens) {
    require_game(repository);
    require_no_fields(tokens);
    Entry entry;
    const Status found = journal.last(entry);
    const string last = found == Status::Ok ? render_last(entry) : "-";
    return "OK HISTORY count=" + to_string(journal.count()) + " last=" + last;
}
