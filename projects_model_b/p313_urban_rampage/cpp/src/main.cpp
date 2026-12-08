#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

vector<string> resolve_leaderboard(Registry& registry, const Args& args) {
    if (!registry.ready()) {
        return {"ERR STATE"};
    }
    string stray;
    if (reject_unknown(args, {"k", "min_score", "max_heat"}, stray)) {
        return {"ERR SYNTAX " + stray};
    }
    IntResult k = require_int(args, "k", 1, 32);
    if (!k.ok) {
        return {k.code};
    }
    i64 min_score = 0;
    if (has_arg(args, "min_score")) {
        IntResult bound = require_int(args, "min_score", 0, 999999);
        if (!bound.ok) {
            return {bound.code};
        }
        min_score = bound.value;
    }
    i64 max_heat = 99;
    if (has_arg(args, "max_heat")) {
        IntResult bound = require_int(args, "max_heat", 0, 99);
        if (!bound.ok) {
            return {bound.code};
        }
        max_heat = bound.value;
    }
    return render_ranked(registry.all(), k.value, min_score, max_heat);
}

vector<string> resolve_report(Registry& registry, const Args& args) {
    if (!registry.ready()) {
        return {"ERR STATE"};
    }
    string stray;
    if (reject_unknown(args, {"id"}, stray)) {
        return {"ERR SYNTAX " + stray};
    }
    if (!has_arg(args, "id")) {
        return render_rollup(registry);
    }
    IdResult ident = require_id(args, "id");
    if (!ident.ok) {
        return {ident.code};
    }
    const Vigilante* vig = registry.get(ident.value);
    if (vig == nullptr) {
        return {"ERR NOTFOUND " + ident.value};
    }
    return render_individual(*vig);
}

pair<vector<string>, bool> dispatch(OperationEngine& engine, const ParsedLine& parsed) {
    const string& command = parsed.command;
    if (command == "EXIT" || command == "QUIT") {
        const Campaign& camp = engine.registry().campaign();
        return {{"BYE vigilantes=" + to_string(static_cast<i64>(engine.registry().count())) +
                 " turn=" + to_string(camp.turn)}, true};
    }
    if (command == "INIT") {
        return {engine.handle_init(parsed.args), false};
    }
    if (command == "RECRUIT") {
        return {engine.handle_recruit(parsed.args), false};
    }
    if (command == "DEPLOY") {
        return {engine.handle_deploy(parsed.args), false};
    }
    if (command == "UPGRADE") {
        return {engine.handle_upgrade(parsed.args), false};
    }
    if (command == "ROLLBACK") {
        return {engine.handle_rollback(parsed.args), false};
    }
    if (command == "LEADERBOARD") {
        return {resolve_leaderboard(engine.registry(), parsed.args), false};
    }
    if (command == "REPORT") {
        return {resolve_report(engine.registry(), parsed.args), false};
    }
    return {{"ERR UNKNOWN " + command}, false};
}

void run_stream(istream& input) {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string raw;
    while (getline(input, raw)) {
        ParsedLine parsed = parse_line(raw);
        if (!parsed.ok) {
            if (!parsed.code.empty()) {
                cout << parsed.code << '\n';
            }
            continue;
        }
        pair<vector<string>, bool> result = dispatch(engine, parsed);
        for (const string& line : result.first) {
            cout << line << '\n';
        }
        if (result.second) {
            return;
        }
    }
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    run_stream(cin);
    return 0;
}
