#include "common.hpp"

#include <iostream>
#include <string>
#include <vector>

namespace engine {
namespace {

struct CommandOutcome {
    bool stop = false;
    std::string output;
};

CommandOutcome bad(const std::string& error) {
    return {false, "ERR " + error};
}

CommandOutcome handle(OperationEngine& engine, const std::string& command,
                      const Arguments& args) {
    if (command == "EXIT" || command == "QUIT") {
        if (!args.empty()) {
            return bad("ARGS");
        }
        return {true, ""};
    }

    if (command == "INIT") {
        if (const auto error = check_keys(args, {}, {"mode", "limit"})) {
            return bad(*error);
        }
        ParsedChoice mode = parse_choice(argument_or(args, "mode", "team"),
                                         {"duel", "team"});
        if (!mode.error.empty()) {
            return bad(mode.error);
        }
        const std::string raw_limit = argument_or(
            args, "limit", *mode.value == "duel" ? "2" : "8");
        ParsedInt limit = parse_int(raw_limit, 1, 64);
        if (!limit.error.empty()) {
            return bad(limit.error);
        }
        if (*mode.value == "duel" && *limit.value != 2) {
            return bad("RANGE");
        }
        OperationResult result = engine.init(*mode.value, *limit.value);
        return {false, result.message};
    }

    if (command == "REGISTER") {
        if (const auto error =
                check_keys(args, {"id", "hero", "team", "atk", "def"}, {})) {
            return bad(*error);
        }
        const std::string& pid = *find_argument(args, "id");
        if (!valid_slug(pid)) {
            return bad("BAD_ID");
        }
        ParsedChoice hero = parse_choice(*find_argument(args, "hero"),
                                         {"blade", "guard", "scout"});
        if (!hero.error.empty()) {
            return bad(hero.error);
        }
        ParsedChoice team = parse_choice(*find_argument(args, "team"),
                                         {"red", "blue"});
        if (!team.error.empty()) {
            return bad(team.error);
        }
        ParsedInt attack = parse_int(*find_argument(args, "atk"), 1, 20);
        if (!attack.error.empty()) {
            return bad(attack.error);
        }
        ParsedInt defense = parse_int(*find_argument(args, "def"), 0, 20);
        if (!defense.error.empty()) {
            return bad(defense.error);
        }
        OperationResult result = engine.register_player(
            pid, *hero.value, *team.value, *attack.value, *defense.value);
        return {false, result.message};
    }

    if (command == "STRIKE") {
        if (const auto error =
                check_keys(args, {"attacker", "target", "power"}, {})) {
            return bad(*error);
        }
        ParsedInt power = parse_int(*find_argument(args, "power"), 0, 20);
        if (!power.error.empty()) {
            return bad(power.error);
        }
        OperationResult result = engine.strike(
            *find_argument(args, "attacker"), *find_argument(args, "target"),
            *power.value);
        return {false, result.message};
    }

    if (command == "REMOVE") {
        if (const auto error = check_keys(args, {"id"}, {})) {
            return bad(*error);
        }
        const std::string& pid = *find_argument(args, "id");
        if (!valid_slug(pid)) {
            return bad("BAD_ID");
        }
        OperationResult result = engine.remove_player(pid);
        return {false, result.message};
    }

    if (command == "ROLLBACK") {
        if (const auto error = check_keys(args, {"steps"}, {})) {
            return bad(*error);
        }
        ParsedInt steps = parse_int(*find_argument(args, "steps"), 1, 20);
        if (!steps.error.empty()) {
            return bad(steps.error);
        }
        OperationResult result = engine.rollback(*steps.value);
        return {false, result.message};
    }

    if (command == "LEADERBOARD") {
        if (const auto error = check_keys(
                args, {}, {"team", "status", "sort", "limit"})) {
            return bad(*error);
        }
        ParsedChoice team = parse_choice(argument_or(args, "team", "all"),
                                         {"all", "red", "blue"});
        if (!team.error.empty()) {
            return bad(team.error);
        }
        ParsedChoice status = parse_choice(
            argument_or(args, "status", "all"), {"all", "active", "down"});
        if (!status.error.empty()) {
            return bad(status.error);
        }
        ParsedChoice sort = parse_choice(
            argument_or(args, "sort", "score"),
            {"score", "wins", "damage", "id"});
        if (!sort.error.empty()) {
            return bad(sort.error);
        }
        ParsedInt limit = parse_int(argument_or(args, "limit", "5"), 1, 20);
        if (!limit.error.empty()) {
            return bad(limit.error);
        }

        const std::vector<const Player*> rows = rank_players(
            engine.registry.players, *team.value, *status.value, *sort.value,
            *limit.value);
        const std::vector<std::string> lines = render_rank(rows, *sort.value);
        std::string output;
        for (const std::string& line : lines) {
            if (!output.empty()) {
                output.push_back('\n');
            }
            output += line;
        }
        return {false, output};
    }

    if (command == "STATS") {
        if (!args.empty()) {
            return bad("ARGS");
        }
        return {false, render_stats(engine)};
    }

    return bad("UNKNOWN_CMD");
}

}  // namespace
}  // namespace engine

int main() {
    engine::OperationEngine engine;
    std::string raw;
    while (std::getline(std::cin, raw)) {
        engine::TokenizedLine token = engine::tokenize(raw);
        if (token.command.empty() && token.arguments.empty() &&
            token.error.empty()) {
            continue;
        }
        if (!token.error.empty()) {
            std::cout << "ERR " << token.error << '\n';
            continue;
        }

        engine::CommandOutcome outcome;
        try {
            outcome = engine::handle(engine, token.command, token.arguments);
        } catch (...) {
            outcome = {false, "ERR INTERNAL"};
        }
        if (!outcome.output.empty()) {
            std::cout << outcome.output << '\n';
        }
        if (outcome.stop) {
            break;
        }
    }
    return 0;
}
