#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
struct RouteResult {
    vector<string> lines;
    bool stop = false;
};

vector<string> handle_filter(const vector<string> &args, Registry &repository) {
    if (args.size() != 2) {
        return {"ERR SYNTAX"};
    }
    auto minimum = parse_uint(args[0], 0, 10000);
    auto maximum = parse_uint(args[1], 0, 10000);
    if (!minimum.has_value() || !maximum.has_value() || *minimum > *maximum) {
        return {"ERR RANGE"};
    }
    return format_filter(filter_records(repository.all(), *minimum, *maximum));
}

vector<string> handle_leaderboard(const vector<string> &args, Registry &repository) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    auto k = parse_uint(args[0], 1, 1000);
    if (!k.has_value()) {
        return {"ERR RANGE"};
    }
    if (repository.count() == 0) {
        return {"ERR EMPTY"};
    }
    return format_leaderboard(top_k(repository.all(), static_cast<size_t>(*k)));
}

vector<string> handle_report(const vector<string> &args, Registry &repository,
                             MetricsCalculator &calculator) {
    if (!args.empty()) {
        return {"ERR SYNTAX"};
    }
    Summary summary = calculator.summarize(repository.all());
    return {report_line(summary)};
}

RouteResult route(const vector<string> &tokens, Registry &repository,
                  OperationEngine &engine, MetricsCalculator &calculator) {
    string command = command_of(tokens);
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "REGISTER") {
        return {engine.register_file(args), false};
    }
    if (command == "UPDATE") {
        return {engine.update_file(args), false};
    }
    if (command == "REMOVE") {
        return {engine.remove_file(args), false};
    }
    if (command == "ROLLBACK") {
        return {engine.rollback(args), false};
    }
    if (command == "FILTER") {
        return {handle_filter(args, repository), false};
    }
    if (command == "LEADERBOARD") {
        return {handle_leaderboard(args, repository), false};
    }
    if (command == "REPORT") {
        return {handle_report(args, repository, calculator), false};
    }
    if (command == "EXIT" || command == "QUIT") {
        if (!args.empty()) {
            return {{"ERR SYNTAX"}, false};
        }
        return {{}, true};
    }
    return {{"ERR CMD"}, false};
}
}  // namespace

int engine::run_cli(istream &input, ostream &output) {
    Registry repository;
    JournalLog history;
    OperationEngine engine(repository, history);
    MetricsCalculator calculator;
    string line;
    while (getline(input, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        RouteResult result = route(tokens, repository, engine, calculator);
        for (const string &text : result.lines) {
            output << text << "\n";
        }
        if (result.stop) {
            break;
        }
    }
    return 0;
}

int main() {
    ios::sync_with_stdio(false);
    return engine::run_cli(cin, cout);
}
