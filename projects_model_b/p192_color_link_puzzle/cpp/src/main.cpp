#include "common.hpp"

#include <climits>

using namespace std;
using namespace engine;

struct Outcome {
    vector<string> lines;
    bool stop = false;
};

static string raw_value(const Parsed &parsed, const string &key) {
    for (const Pair &pair : parsed.pairs) {
        if (pair.key == key) return pair.value;
    }
    return "";
}

static string lower_text(string text) {
    for (char &ch : text) ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    return text;
}

static int coordinate(i64 raw) {
    if (raw < static_cast<i64>(INT_MIN) + 1 || raw > static_cast<i64>(INT_MAX)) throw CliError{"BOUNDS"};
    return static_cast<int>(raw) - 1;
}

static vector<string> handle_init(OperationEngine &engine, const Parsed &parsed) {
    lex_ensure(parsed, {"rows", "cols", "level", "colors"});
    int rows = static_cast<int>(lex_range(lex_get(parsed, "rows", 6), 4, 8));
    int cols = static_cast<int>(lex_range(lex_get(parsed, "cols", 6), 4, 8));
    int level = static_cast<int>(lex_range(lex_get(parsed, "level", 1), 1, 5));
    int colors = static_cast<int>(lex_range(lex_get(parsed, "colors", 3), 2, 4));
    Board &board = engine.start(rows, cols, level, colors);
    ostringstream line;
    line << "INIT rows=" << rows << " cols=" << cols << " level=" << level
         << " colors=" << colors << " moves=" << board.moves << " target=" << board.target;
    return {line.str()};
}

static vector<string> handle_link(OperationEngine &engine, const Parsed &parsed) {
    lex_ensure(parsed, {"r1", "c1", "r2", "c2"});
    int r1 = coordinate(lex_required(parsed, "r1"));
    int c1 = coordinate(lex_required(parsed, "c1"));
    int r2 = coordinate(lex_required(parsed, "r2"));
    int c2 = coordinate(lex_required(parsed, "c2"));
    LinkEvent event = engine.link(r1, c1, r2, c2);
    ostringstream line;
    line << "LINK id=" << event.id << " color=" << event.color << " size=" << event.size
         << " combo=" << event.combo << " gain=" << event.gain << " score=" << event.score
         << " moves=" << event.moves;
    vector<string> lines{line.str()};
    if (event.combo >= 3) {
        lines.push_back("ALERT COMBO combo=" + to_string(event.combo));
    }
    if (event.crossed) {
        lines.push_back("ALERT TARGET score=" + to_string(event.score) +
                        " target=" + to_string(event.target));
    }
    if (event.moves == 0) lines.push_back("ALERT MOVES_LEFT moves=0");
    return lines;
}

static vector<string> handle_undo(OperationEngine &engine, const Parsed &parsed) {
    lex_ensure(parsed, {"n"});
    int count = static_cast<int>(lex_range(lex_get(parsed, "n", 1), 1, 100));
    UndoEvent event = engine.undo(count);
    ostringstream line;
    line << "UNDO count=" << event.count << " depth=" << event.depth
         << " score=" << event.score << " moves=" << event.moves;
    return {line.str()};
}

static vector<string> handle_query(OperationEngine &engine, const Parsed &parsed) {
    const Board &board = engine.require_board();
    lex_ensure(parsed, {"id", "color", "min_size", "sort", "limit"});
    vector<Link> links = engine.registry().all_links();
    if (lex_has(parsed, "id")) {
        const Link *found = engine.registry().get(raw_value(parsed, "id"));
        if (found == nullptr) throw CliError{"NOT_FOUND"};
        links = {*found};
    }
    int color = -1;
    if (lex_has(parsed, "color")) {
        color = static_cast<int>(lex_range(lex_get(parsed, "color", 0), 1, board.colors));
    }
    int min_size = -1;
    if (lex_has(parsed, "min_size")) {
        min_size = static_cast<int>(lex_range(lex_get(parsed, "min_size", 0), 1, 64));
    }
    string mode = lex_has(parsed, "sort") ? lower_text(raw_value(parsed, "sort")) : "score";
    if (!search_valid_sort(mode)) throw CliError{"ARG"};
    int limit = static_cast<int>(lex_range(lex_get(parsed, "limit", 10), 1, 100));
    vector<Link> filtered = search_filter(links, color, min_size);
    vector<Link> selected = search_select(filtered, mode, limit);
    vector<string> lines;
    ostringstream header;
    header << "QUERY matched=" << filtered.size() << " returned=" << selected.size();
    lines.push_back(header.str());
    for (const Link &link : selected) {
        ostringstream line;
        line << "CHAIN id=" << link.id << " color=" << link.color << " size=" << link.size
             << " score=" << link.score << " combo=" << link.combo;
        lines.push_back(line.str());
    }
    return lines;
}

static Outcome dispatch(OperationEngine &engine, const Parsed &parsed) {
    Outcome outcome;
    if (parsed.command == "EXIT" || parsed.command == "QUIT") {
        lex_no_args(parsed);
        outcome.stop = true;
        return outcome;
    }
    if (parsed.command == "INIT") {
        outcome.lines = handle_init(engine, parsed);
    } else if (parsed.command == "LINK") {
        outcome.lines = handle_link(engine, parsed);
    } else if (parsed.command == "UNDO") {
        outcome.lines = handle_undo(engine, parsed);
    } else if (parsed.command == "QUERY") {
        outcome.lines = handle_query(engine, parsed);
    } else if (parsed.command == "EVAL") {
        lex_no_args(parsed);
        const Board &board = engine.require_board();
        Stats stats = met_compute(engine.registry().all_links());
        outcome.lines = met_render_eval(board, engine.registry(), stats);
    } else if (parsed.command == "STATE") {
        lex_no_args(parsed);
        outcome.lines = met_render_state(engine.require_board(), engine.registry());
    } else {
        throw CliError{"SYNTAX"};
    }
    return outcome;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r") == string::npos) continue;
        try {
            Parsed parsed = lex_parse(line);
            Outcome outcome = dispatch(engine, parsed);
            for (const string &output : outcome.lines) cout << output << '\n';
            if (outcome.stop) break;
        } catch (const CliError &error) {
            cout << "ERR " << error.code << '\n';
        } catch (...) {
            cout << "ERR INTERNAL" << '\n';
        }
    }
    return 0;
}
