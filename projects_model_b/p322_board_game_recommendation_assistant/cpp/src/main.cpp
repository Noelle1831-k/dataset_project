#include "common.hpp"

using namespace std;
using namespace engine;

static string format_error(const ProtocolError& error) {
    const string& code = error.code;
    if (code == "DUP_KEY" || code == "UNKNOWN_KEY" || code == "MISSING" || code == "BAD_TYPE")
        return "ERR " + code + " key=" + error.detail;
    if (code == "EXISTS" || code == "NOT_FOUND") return "ERR " + code + " id=" + error.detail;
    if (code == "BAD_ARG") return "ERR BAD_ARG field=" + error.detail;
    if (code == "RANGE") return "ERR RANGE " + error.detail;
    return "ERR " + code;
}

static bool execute(const string& command, const map<string, string>& args, OperationEngine& engine) {
    if (command == "EXIT" || command == "QUIT") {
        if (!args.empty()) throw ProtocolError{"SYNTAX", ""};
        return true;
    }
    if (command == "REGISTER") {
        Game game = engine.register_game(args);
        cout << "OK REGISTER id=" << game.id << " total=" << engine.registry().total() << '\n';
    } else if (command == "UPDATE") {
        UpdateOutcome outcome = engine.update(args);
        cout << "OK UPDATE id=" << outcome.game.id << " changed=" << outcome.changed
             << " total=" << engine.registry().total() << '\n';
    } else if (command == "REMOVE") {
        Game game = engine.remove(args);
        cout << "OK REMOVE id=" << game.id << " total=" << engine.registry().total() << '\n';
    } else if (command == "PREF") {
        cout << render_pref(engine.set_preferences(args)) << '\n';
    } else if (command == "RECOMMEND") {
        int top = engine.recommend_top(args);
        vector<ScoredGame> rows = rank_games(engine.registry().all(), engine.pref(), top);
        cout << "OK RECOMMEND count=" << rows.size() << '\n';
        for (size_t index = 0; index < rows.size(); ++index) {
            cout << render_game(static_cast<int>(index + 1), rows[index].game, rows[index].score) << '\n';
        }
    } else if (command == "ROLLBACK") {
        RollbackOutcome outcome = engine.rollback(args);
        cout << "OK ROLLBACK steps=" << outcome.steps << " history=" << outcome.remaining
             << " total=" << engine.registry().total()
             << " pref=" << (outcome.has_pref ? "set" : "none") << '\n';
    } else if (command == "STATS") {
        if (!args.empty()) throw ProtocolError{"SYNTAX", ""};
        cout << render_stats(collect_stats(engine.registry().all())) << '\n';
    } else {
        cout << "ERR UNKNOWN_COMMAND cmd=" << command << '\n';
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    OperationEngine engine;
    string raw;
    while (getline(cin, raw)) {
        try {
            ParsedLine parsed = parse_line(raw);
            if (!parsed.present) continue;
            if (execute(parsed.command, parsed.args, engine)) break;
        } catch (const ProtocolError& error) {
            cout << format_error(error) << '\n';
        }
    }
    return 0;
}
