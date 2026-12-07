#include "common.hpp"

using namespace std;
using namespace engine;

struct DispatchResult {
    string lines;
    bool stop = false;
};

static DispatchResult run_command(const string &command,
                                  const map<string, string> &pairs,
                                  Registry &registry,
                                  OperationEngine &engine) {
    DispatchResult result;
    if (command == "EXIT" || command == "QUIT") {
        result.stop = true;
        return result;
    }
    if (command == "REGISTER") result.lines = engine.register_sample(pairs);
    else if (command == "UPDATE") result.lines = engine.update_sample(pairs);
    else if (command == "REMOVE") result.lines = engine.remove_sample(pairs);
    else if (command == "ROLLBACK") result.lines = engine.rollback(pairs);
    else if (command == "FILTER") result.lines = met_render_filter(srch_filter(registry, pairs));
    else if (command == "REPORT") {
        GroupSelection selection = srch_select_group(registry, pairs);
        if (selection.items.empty()) fail(Status::Empty);
        result.lines = met_render_report(selection.items, selection.label);
    } else if (command == "LEADERBOARD") {
        RankResult ranked = srch_leaderboard(registry, pairs);
        if (ranked.items.empty()) fail(Status::Empty);
        result.lines = met_render_leaderboard(ranked.items);
    } else {
        fail(Status::Syntax);
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        try {
            ParseResult parsed = lex_parse_line(line);
            if (parsed.blank) continue;
            DispatchResult result = run_command(parsed.command, parsed.pairs, registry, engine);
            if (!result.lines.empty()) cout << result.lines << '\n';
            if (result.stop) break;
        } catch (const EngineError &error) {
            cout << "ERR " << status_code(error.status) << '\n';
        } catch (const exception &) {
            cout << "ERR ARG\n";
        }
    }
    return 0;
}
