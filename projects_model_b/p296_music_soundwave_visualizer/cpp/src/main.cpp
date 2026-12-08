#include "common.hpp"

#include <string>

using namespace std;

namespace engine {

struct Outcome {
    vector<string> lines;
    bool stop = false;
};

static vector<string> report_lines(const vector<string> &args,
                                   const Registry &repository) {
    try {
        if (args.empty()) {
            if (repository.count() == 0) return {"ERR EMPTY"};
            return met_aggregate_lines(repository);
        }
        vector<Pair> pairs = lex_assignments(args);
        if (pairs.size() != 1 || pairs[0].key != "id") return {"ERR ARG"};
        const Track *track = repository.find(pairs[0].value);
        if (track == nullptr) return {"ERR NOT_FOUND"};
        return {met_format_track(met_view(*track))};
    } catch (const CliError &error) {
        return {"ERR " + error.code};
    }
}

static Outcome route(const vector<string> &tokens, Registry &repository,
                     OperationEngine &operations) {
    string command = lex_upper(tokens[0]);
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "EXIT" || command == "QUIT") {
        return {args.empty() ? vector<string>{} : vector<string>{"ERR ARG"}, true};
    }
    if (command == "REGISTER") return {{operations.op_register(args)}, false};
    if (command == "UPDATE") return {{operations.op_update(args)}, false};
    if (command == "REMOVE") return {{operations.op_remove(args)}, false};
    if (command == "ROLLBACK") return {{operations.op_rollback(args)}, false};
    if (command == "FILTER") {
        try {
            Query query = srch_parse_query(args);
            vector<View> rows = srch_select(repository, query);
            vector<string> lines = {"FILTER count=" + to_string(rows.size())};
            for (const View &row : rows) lines.push_back(met_format_row(row));
            return {lines, false};
        } catch (const CliError &error) {
            return {{"ERR " + error.code}, false};
        }
    }
    if (command == "REPORT") return {report_lines(args, repository), false};
    return {{"ERR UNKNOWN"}, false};
}

int run_main() {
    ios::sync_with_stdio(false);
    Registry repository;
    JournalLog journal;
    OperationEngine operations(repository, journal);
    vector<string> output;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens;
        try {
            tokens = lex_split_line(line);
        } catch (const CliError &error) {
            output.push_back("ERR " + error.code);
            continue;
        }
        if (tokens.empty()) continue;
        Outcome outcome;
        try {
            outcome = route(tokens, repository, operations);
        } catch (...) {
            outcome = {{"ERR INTERNAL"}, false};
        }
        for (const string &item : outcome.lines) output.push_back(item);
        if (outcome.stop) break;
    }
    for (const string &item : output) cout << item << '\n';
    return 0;
}

}

int main() {
    return engine::run_main();
}
