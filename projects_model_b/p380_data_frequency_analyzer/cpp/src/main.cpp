#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

struct Outcome {
    vector<string> lines;
    bool stop = false;
};

Outcome fail(const char *code) {
    Outcome outcome;
    outcome.lines.push_back(code);
    return outcome;
}

Outcome done(vector<string> lines) {
    Outcome outcome;
    outcome.lines = std::move(lines);
    return outcome;
}

Outcome handle(OperationEngine &engine, const vector<string> &tokens) {
    const string &verb = tokens[0];
    const size_t argc = tokens.size() - 1;
    if (verb == "EXIT" || verb == "QUIT") {
        if (argc != 0) {
            return fail(kErrSyntax);
        }
        Outcome outcome;
        outcome.stop = true;
        return outcome;
    }
    if (verb == "REGISTER") {
        if (argc != 2) {
            return fail(kErrSyntax);
        }
        if (!lex_valid_id(tokens[1]) || !lex_valid_label(tokens[2])) {
            return fail(kErrBadArg);
        }
        return done(engine.reg_register(tokens[1], tokens[2]));
    }
    if (verb == "ADD") {
        if (argc != 2) {
            return fail(kErrSyntax);
        }
        if (!lex_valid_id(tokens[1])) {
            return fail(kErrBadArg);
        }
        i64 value = 0;
        if (lex_decode_int(tokens[2], value) != Status::Ok) {
            return fail(kErrBadArg);
        }
        return done(engine.reg_add(tokens[1], value));
    }
    if (verb == "FREQ" || verb == "STATS" || verb == "INSPECT") {
        if (argc != 1) {
            return fail(kErrSyntax);
        }
        if (!lex_valid_id(tokens[1])) {
            return fail(kErrBadArg);
        }
        if (verb == "FREQ") {
            return done(engine.reg_freq(tokens[1]));
        }
        if (verb == "STATS") {
            return done(engine.reg_stats(tokens[1]));
        }
        return done(engine.reg_inspect(tokens[1]));
    }
    if (verb == "LEADERBOARD") {
        if (argc != 2) {
            return fail(kErrSyntax);
        }
        if (!lex_valid_id(tokens[1])) {
            return fail(kErrBadArg);
        }
        i64 limit = 0;
        if (lex_decode_int(tokens[2], limit) != Status::Ok) {
            return fail(kErrBadArg);
        }
        if (limit < static_cast<i64>(kTopKMin) ||
            limit > static_cast<i64>(kTopKMax)) {
            return fail(kErrRange);
        }
        return done(engine.reg_leaderboard(tokens[1],
                                           static_cast<size_t>(limit)));
    }
    if (verb == "FILTER") {
        if (argc != 3) {
            return fail(kErrSyntax);
        }
        if (!lex_valid_id(tokens[1])) {
            return fail(kErrBadArg);
        }
        i64 low = 0;
        i64 high = 0;
        if (lex_decode_int(tokens[2], low) != Status::Ok ||
            lex_decode_int(tokens[3], high) != Status::Ok) {
            return fail(kErrBadArg);
        }
        if (low > high) {
            return fail(kErrRange);
        }
        return done(engine.reg_filter(tokens[1], low, high));
    }
    if (verb == "ROLLBACK") {
        if (argc != 1) {
            return fail(kErrSyntax);
        }
        i64 steps = 0;
        if (lex_decode_int(tokens[1], steps) != Status::Ok) {
            return fail(kErrBadArg);
        }
        if (steps < 0 || steps > kRollbackMax) {
            return fail(kErrRange);
        }
        return done(engine.reg_rollback(static_cast<size_t>(steps)));
    }
    return fail(kErrUnknown);
}

} // namespace

int main() {
    Registry registry;
    OperationEngine engine(registry);
    vector<string> output;
    string line;
    while (std::getline(std::cin, line)) {
        vector<string> tokens;
        if (!lex_tokenize(line, tokens)) {
            continue;
        }
        Outcome result = handle(engine, tokens);
        for (const string &item : result.lines) {
            output.push_back(item);
        }
        if (result.stop) {
            break;
        }
    }
    for (const string &item : output) {
        std::cout << item << '\n';
    }
    return 0;
}
