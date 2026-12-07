#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
struct DispatchResult {
    vector<string> lines;
    bool stop = false;
};

vector<string> show_state(Registry &registry, const Args &args) {
    ensure_keys(args, {"run"});
    auto id = optional_int(args, "run", 1);
    Run *run = nullptr;
    if (!id.has_value()) {
        run = registry.active();
        if (run == nullptr) fail("NO_ACTIVE", Status::NotFound);
    } else {
        if (registry.probe(*id) == Status::NotFound) fail("RUN_NOT_FOUND", Status::NotFound);
        run = registry.get(*id);
    }
    return render_state(*run);
}

DispatchResult dispatch_command(const string &command, const Args &args,
                                Registry &registry, Journal &journal) {
    if (command == "INIT") return {init_game(registry, journal, args), false};
    if (command == "PLACE") return {place_block(registry, journal, args), false};
    if (command == "UNDO") return {undo_moves(registry, journal, args), false};
    if (command == "STATE") return {show_state(registry, args), false};
    if (command == "QUERY") return {query_runs(registry, args), false};
    if (command == "STATS") return {stats(registry, args), false};
    if (command == "EXIT" || command == "QUIT") {
        ensure_keys(args, {});
        return {{}, true};
    }
    fail("UNKNOWN_COMMAND", Status::NotFound);
}
} // namespace

int main(void) {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal;
    string raw;
    while (getline(cin, raw)) {
        string command;
        Args args;
        string error;
        if (!lex_line(raw, command, args, error)) {
            if (!error.empty()) cout << "ERR " << error << '\n';
            continue;
        }
        try {
            DispatchResult result = dispatch_command(command, args, registry, journal);
            for (const string &line : result.lines) cout << line << '\n';
            if (result.stop) break;
        } catch (const ProtocolError &problem) {
            cout << "ERR " << problem.code << '\n';
        } catch (const exception &) {
            cout << "ERR BAD_SYNTAX\n";
        }
    }
    return 0;
}
