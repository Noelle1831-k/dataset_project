#include "common.hpp"

using namespace std;
using namespace engine;

class TilePlacerApp {
public:
    TilePlacerApp() : operations_(registry_, journal_) {}

    vector<string> handle_init(const ParsedLine &line) {
        allow_only(line, {"rows", "cols", "players", "target"});
        require_keys(line, {"rows", "cols"});
        const i64 rows = decode_int(line, "rows", true);
        const i64 cols = decode_int(line, "cols", true);
        const i64 players = decode_int(line, "players", false, 2);
        const i64 target = decode_int(line, "target", false, 0);
        in_range(rows, MIN_SIDE, MAX_SIDE);
        in_range(cols, MIN_SIDE, MAX_SIDE);
        in_range(players, 1, MAX_PLAYERS);
        in_range(target, 0, MAX_TARGET);
        registry_.initialize(static_cast<int>(rows), static_cast<int>(cols),
                             static_cast<int>(players), target);
        journal_.clear();
        return {"OK INIT rows=" + to_string(rows) + " cols=" + to_string(cols) +
                " players=" + to_string(players) + " target=" + to_string(target)};
    }

    vector<string> handle_place(const ParsedLine &line) {
        const PlaceResult result = operations_.place(line);
        return {"OK PLACE player=" + to_string(result.placement.player) +
                " tile=" + result.placement.tile +
                " row=" + to_string(result.placement.row) +
                " col=" + to_string(result.placement.col) +
                " points=" + to_string(result.placement.points) +
                " score=" + to_string(result.score) +
                " turn=" + to_string(result.turn) +
                " filled=" + to_string(result.filled)};
    }

    vector<string> handle_remove(const ParsedLine &line) {
        const RemoveResult result = operations_.remove(line);
        return {"OK REMOVE tile=" + result.placement.tile +
                " row=" + to_string(result.placement.row) +
                " col=" + to_string(result.placement.col) +
                " points=" + to_string(result.placement.points) +
                " player=" + to_string(result.placement.player) +
                " score=" + to_string(result.score) +
                " filled=" + to_string(result.filled)};
    }

    vector<string> handle_rollback(const ParsedLine &line) {
        const RollbackResult result = operations_.rollback(line);
        return {"OK ROLLBACK steps=" + to_string(result.steps) +
                " entries=" + to_string(result.entries)};
    }

    vector<string> handle_leaderboard(const ParsedLine &line) {
        registry_.ensure_ready();
        allow_only(line, {});
        return leaderboard_lines(registry_);
    }

    vector<string> handle_inspect(const ParsedLine &line) {
        registry_.ensure_ready();
        allow_only(line, {"player", "row", "col"});
        if (has_field(line, "player")) {
            if (has_field(line, "row") || has_field(line, "col")) {
                throw CliError("ARG");
            }
            const i64 pid = decode_int(line, "player", true);
            in_range(pid, 1, registry_.player_count);
            return {format_player(registry_, static_cast<int>(pid))};
        }
        if (has_field(line, "row") || has_field(line, "col")) {
            require_keys(line, {"row", "col"});
            const i64 row = decode_int(line, "row", true);
            const i64 col = decode_int(line, "col", true);
            in_range(row, 0, registry_.rows - 1);
            in_range(col, 0, registry_.cols - 1);
            const string cell = render_cell(registry_.cell(
                static_cast<int>(row), static_cast<int>(col)));
            if (!cell.empty()) {
                return {cell};
            }
            return {"CELL row=" + to_string(row) + " col=" + to_string(col) +
                    " tile=NONE player=0 points=0"};
        }
        vector<string> lines = {format_board_header(registry_), format_metrics(registry_)};
        for (const Placement &item : occupied_cells(registry_)) {
            lines.push_back(render_cell(&item));
        }
        return lines;
    }

    bool execute(const string &line) {
        const ParsedLine parsed = parse_line(line);
        if (parsed.command == "EXIT" || parsed.command == "QUIT") {
            return true;
        }
        vector<string> output;
        if (parsed.command == "INIT") {
            output = handle_init(parsed);
        } else if (parsed.command == "PLACE") {
            output = handle_place(parsed);
        } else if (parsed.command == "REMOVE") {
            output = handle_remove(parsed);
        } else if (parsed.command == "ROLLBACK") {
            output = handle_rollback(parsed);
        } else if (parsed.command == "LEADERBOARD") {
            output = handle_leaderboard(parsed);
        } else if (parsed.command == "INSPECT") {
            output = handle_inspect(parsed);
        } else {
            throw CliError("CMD");
        }
        for (const string &text : output) {
            cout << text << "\n";
        }
        return false;
    }

private:
    Registry registry_;
    JournalLog journal_;
    OperationEngine operations_;
};

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    TilePlacerApp app;
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) {
            continue;
        }
        try {
            if (app.execute(line)) {
                break;
            }
        } catch (const CliError &error) {
            cout << "ERR " << error.code << "\n";
        }
    }
    return 0;
}
