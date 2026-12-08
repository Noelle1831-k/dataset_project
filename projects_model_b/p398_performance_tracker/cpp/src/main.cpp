#include "common.hpp"

namespace engine {

static bool blank_line(const std::string &line) {
    for (char ch : line) {
        if (!std::isspace(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    return true;
}

static int run_cli() {
    OperationEngine engine;
    const std::map<std::string, int> routes{
        {"REGISTER", 1}, {"UPDATE", 2}, {"REMOVE", 3}, {"ROLLBACK", 4},
        {"FILTER", 5}, {"LEADERBOARD", 6}, {"REPORT", 7},
    };
    std::string line;
    while (std::getline(std::cin, line)) {
        if (blank_line(line)) {
            continue;
        }
        ParsedLine parsed;
        std::string error;
        if (!lex_tokenize(line, parsed, error)) {
            std::cout << "ERR " << error << '\n';
            continue;
        }
        if (parsed.command == "EXIT" || parsed.command == "QUIT") {
            if (!lex_check_keys(parsed.args, {}, {}, error)) {
                std::cout << "ERR " << error << '\n';
                continue;
            }
            std::cout << "OK EXIT\n";
            break;
        }
        auto route = routes.find(parsed.command);
        if (route == routes.end()) {
            std::cout << "ERR SYNTAX\n";
            continue;
        }
        try {
            OpResult result;
            if (route->second == 1) {
                result = engine.handle_register(parsed.args);
            } else if (route->second == 2) {
                result = engine.handle_update(parsed.args);
            } else if (route->second == 3) {
                result = engine.handle_remove(parsed.args);
            } else if (route->second == 4) {
                result = engine.handle_rollback(parsed.args);
            } else {
                std::string metric;
                std::string err;
                if (route->second == 5) {
                    if (!lex_check_keys(parsed.args, {"metric", "min", "limit", "sport"},
                                        {"metric"}, err)) {
                        result = OpResult{false, "", err};
                    } else if (!lex_metric_name(parsed.args, metric)) {
                        result = OpResult{false, "", "ARG"};
                    } else {
                        i64 minimum = 0;
                        i64 limit = 0;
                        if (!lex_bounded_default(parsed.args, "min", 0, 100, 0,
                                                 minimum, err) ||
                            !lex_bounded_default(parsed.args, "limit", 1, 50, 10,
                                                 limit, err)) {
                            result = OpResult{false, "", err};
                        } else {
                            std::string sport = "*";
                            if (parsed.args.find("sport") != parsed.args.end() &&
                                !lex_decode_word(parsed.args.at("sport"), 24, sport)) {
                                result = OpResult{false, "", "ARG"};
                            } else {
                                SearchResult found = srch_filter(
                                    engine.registry, metric, minimum, sport,
                                    static_cast<std::size_t>(limit));
                                result = OpResult{true, met_render_filter(
                                    metric, minimum, sport, limit, found.matched,
                                    srch_entry_text(found.players, metric)), ""};
                            }
                        }
                    }
                } else if (route->second == 6) {
                    if (!lex_check_keys(parsed.args, {"metric", "top"},
                                        {"metric", "top"}, err)) {
                        result = OpResult{false, "", err};
                    } else if (!lex_metric_name(parsed.args, metric)) {
                        result = OpResult{false, "", "ARG"};
                    } else {
                        i64 top = 0;
                        if (!lex_bounded(parsed.args, "top", 1, 20, top, err)) {
                            result = OpResult{false, "", err};
                        } else {
                            SearchResult found = srch_leaderboard(
                                engine.registry, metric, static_cast<std::size_t>(top));
                            result = OpResult{true, met_render_leaderboard(
                                metric, top, found.matched,
                                srch_entry_text(found.players, metric)), ""};
                        }
                    }
                } else {
                    std::string name;
                    if (!lex_check_keys(parsed.args, {"player"}, {"player"}, err)) {
                        result = OpResult{false, "", err};
                    } else if (!lex_decode_word(parsed.args.at("player"), 24, name)) {
                        result = OpResult{false, "", "ARG"};
                    } else {
                        Player *player = engine.registry.require(name);
                        if (player == nullptr) {
                            result = OpResult{false, "", "NOT_FOUND"};
                        } else {
                            result = OpResult{true, met_render_report(
                                *player, met_report(*player, engine.journal.depth(name))), ""};
                        }
                    }
                }
            }
            std::cout << (result.ok ? result.output : "ERR " + result.error) << '\n';
        } catch (const std::exception &) {
            std::cout << "ERR ARG\n";
        }
    }
    return 0;
}

} // namespace engine

int main() {
    return engine::run_cli();
}
