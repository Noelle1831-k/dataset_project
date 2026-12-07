#include "common.hpp"

namespace engine {

struct CommandResult {
    std::vector<std::string> lines;
    bool stop = false;
};

CommandResult route(const Params &params, Registry &registry,
                    OperationEngine &engine, Journal &journal) {
    const std::string &command = params.command;
    if (command == "EXIT" || command == "QUIT") {
        ensure_keys(params, {});
        return {{}, true};
    }
    if (command == "REGISTER") {
        Snapshot snapshot = journal.capture(registry);
        const std::string line = engine.register_team(params);
        journal.commit(snapshot);
        return {{line}, false};
    }
    if (command == "CONTRACT") {
        Snapshot snapshot = journal.capture(registry);
        const std::string line = engine.sign_contract(params);
        journal.commit(snapshot);
        return {{line}, false};
    }
    if (command == "PLAY") {
        Snapshot snapshot = journal.capture(registry);
        const std::string line = engine.play_match(params);
        journal.commit(snapshot);
        return {{line}, false};
    }
    if (command == "ROLLBACK") {
        ensure_keys(params, {"steps"});
        const i64 steps = require_int(params, "steps", 1, MAX_STEPS);
        return {{journal.rollback(registry, steps)}, false};
    }
    if (command == "FILTER") {
        ensure_keys(params, {"min_points", "max_budget"});
        const i64 min_points = require_int(params, "min_points", 0, 1000);
        const i64 max_budget = require_int(params, "max_budget", 0, 5000000);
        return {filter_teams(registry, min_points, max_budget), false};
    }
    if (command == "LEADERBOARD") {
        ensure_keys(params, {"limit"});
        const i64 limit = require_int(params, "limit", 1, MAX_TEAMS);
        return {leaderboard(registry, limit), false};
    }
    if (command == "REPORT") {
        if (params.values.empty()) {
            return {{league_report(registry)}, false};
        }
        if (params.values.size() != 1 || !params.has("id")) {
            fail(Status::Syntax);
        }
        const std::string team_id = require_ident(params, "id", 8);
        return {team_report(registry, team_id), false};
    }
    fail(Status::Syntax);
}

int run() {
    Registry registry;
    OperationEngine engine(&registry);
    Journal journal;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line.find_first_not_of(" \t\r") == std::string::npos) {
            continue;
        }
        try {
            const Params params = parse_command(line);
            const CommandResult result = route(params, registry, engine, journal);
            for (const std::string &output : result.lines) {
                std::cout << output << '\n';
            }
            if (result.stop) {
                break;
            }
        } catch (const ProtocolError &error) {
            std::cout << "ERR " << error.code() << '\n';
        } catch (const std::exception &) {
            std::cout << "ERR SYNTAX\n";
        } catch (...) {
            std::cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}

}  // namespace engine

int main() {
    return engine::run();
}
