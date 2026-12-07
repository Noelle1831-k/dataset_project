#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string handle_init(Repository &repo, Journal &journal, const Args &args) {
    const i64 maxhp = args.number("maxhp", DEFAULT_MAXHP);
    const i64 focus = args.number("focus", DEFAULT_FOCUS);
    repo.reset(maxhp, focus);
    journal.clear();
    return "OK INIT maxhp=" + to_string(maxhp) + " focus=" + to_string(focus) +
           " hp=" + to_string(repo.hp);
}

vector<string> dispatch(Repository &repo, Journal &journal, const string &cmd,
                        const Args &args, bool &stop) {
    if (cmd == "EXIT" || cmd == "QUIT") {
        stop = true;
        return vector<string>{"OK BYE"};
    }
    if (cmd == "INIT") {
        return vector<string>{handle_init(repo, journal, args)};
    }
    if (cmd == "ROOM") {
        return vector<string>{ops_room(repo, journal, args)};
    }
    if (cmd == "ENTER") {
        return vector<string>{ops_enter(repo, journal, args)};
    }
    if (cmd == "HINT") {
        return vector<string>{ops_hint(repo, journal, args)};
    }
    if (cmd == "SOLVE") {
        return vector<string>{ops_solve(repo, journal, args)};
    }
    if (!repo.initialized) {
        return vector<string>{"ERR STATE not_init"};
    }
    if (cmd == "ROLLBACK") {
        return vector<string>{jrn_apply_rollback(repo, journal, args.number("n", 1))};
    }
    if (cmd == "FILTER") {
        return met_filter(srch_select(repo, args));
    }
    if (cmd == "STATS") {
        return met_stats(repo);
    }
    return vector<string>{"ERR SYNTAX unknown_cmd=" + cmd};
}

}  // namespace

int main() {
    Repository repo;
    Journal journal;
    string raw;
    while (getline(cin, raw)) {
        const string line = lex_trim(raw);
        if (line.empty()) {
            continue;
        }
        string cmd;
        Args args;
        string error;
        if (!lex_parse(line, cmd, args, error)) {
            if (!error.empty()) {
                cout << error << "\n";
            }
            continue;
        }
        const string invalid = lex_validate(cmd, args);
        if (!invalid.empty()) {
            cout << invalid << "\n";
            continue;
        }
        bool stop = false;
        const vector<string> lines = dispatch(repo, journal, cmd, args, stop);
        for (const string &text : lines) {
            cout << text << "\n";
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
