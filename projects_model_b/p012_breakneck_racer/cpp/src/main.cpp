#include "common.hpp"

namespace engine {

using namespace std;

CommandRouter::CommandRouter() : repository_(), journal_(), engine_(repository_, journal_) {}

RouteResult CommandRouter::route(const string &command, const map<string, string> &args) {
    if (command == "REGISTER") {
        return {engine_.register_car(args), false};
    }
    if (command == "TUNE") {
        return {engine_.tune(args), false};
    }
    if (command == "RACE") {
        return {engine_.race(args), false};
    }
    if (command == "ROLLBACK") {
        require_keys(args, {"n"});
        int steps = static_cast<int>(int_in(args.at("n"), 1, 32));
        return {journal_.rollback(steps, repository_), false};
    }
    if (command == "FILTER") {
        return {filter_cars(repository_, args), false};
    }
    if (command == "LEADERBOARD") {
        require_keys(args, {"k"}, {"sort"});
        int top_k = static_cast<int>(int_in(args.at("k"), 1, 10));
        string sort_key = args.count("sort") != 0 ? args.at("sort") : "points";
        if (sort_key != "points" && sort_key != "best" && sort_key != "races") {
            throw Fault("ARG");
        }
        vector<string> lines = leaderboard(repository_, top_k, sort_key);
        lines.push_back(format_summary(repository_));
        return {lines, false};
    }
    if (command == "EXIT") {
        require_keys(args, {});
        return {{"BYE"}, true};
    }
    throw Fault("SYNTAX");
}

} // namespace engine

int main() {
    using namespace engine;
    CommandRouter router;
    string raw;
    bool finished = false;
    while (!finished && std::getline(std::cin, raw)) {
        try {
            Line line = parse_line(raw);
            if (line.blank) {
                continue;
            }
            RouteResult outcome = router.route(line.command, line.args);
            for (const string &text : outcome.lines) {
                std::cout << text << '\n';
            }
            finished = outcome.stop;
        } catch (const Fault &fault) {
            std::cout << format_error(fault.code) << '\n';
        } catch (...) {
            std::cout << format_error("INTERNAL") << '\n';
        }
    }
    return 0;
}
