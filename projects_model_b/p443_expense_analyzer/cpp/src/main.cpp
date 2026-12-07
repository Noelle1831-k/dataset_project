#include "common.hpp"

using namespace std;
using namespace engine;

static void arity(const vector<string> &tokens, size_t expected) {
    if (tokens.size() != expected) {
        throw ProtocolError("SYNTAX");
    }
}

static vector<string> route(OperationEngine &engine, const string &command,
                            const vector<string> &tokens) {
    if (command == "REGISTER") {
        arity(tokens, 4);
        return engine.register_expense(decode_id(tokens[1]), decode_category(tokens[2]),
                                       decode_amount(tokens[3]));
    }
    if (command == "UPDATE") {
        arity(tokens, 4);
        return engine.update_expense(decode_id(tokens[1]), decode_category(tokens[2]),
                                     decode_amount(tokens[3]));
    }
    if (command == "REMOVE") {
        arity(tokens, 2);
        return engine.remove_expense(decode_id(tokens[1]));
    }
    if (command == "BUDGET") {
        arity(tokens, 3);
        return engine.set_budget(decode_category(tokens[1]), decode_amount(tokens[2]));
    }
    if (command == "ROLLBACK") {
        arity(tokens, 2);
        return engine.rollback(static_cast<int>(decode_steps(tokens[1])));
    }
    if (command == "REPORT") {
        if (tokens.size() == 1) {
            return engine.report();
        }
        if (tokens.size() == 2) {
            return engine.report(decode_category(tokens[1]));
        }
        throw ProtocolError("SYNTAX");
    }
    if (command == "LEADERBOARD") {
        if (tokens.size() == 2) {
            return engine.leaderboard(static_cast<int>(decode_k(tokens[1])));
        }
        if (tokens.size() == 3) {
            return engine.leaderboard(static_cast<int>(decode_k(tokens[1])),
                                      decode_category(tokens[2]));
        }
        throw ProtocolError("SYNTAX");
    }
    throw ProtocolError("UNKNOWN_COMMAND");
}

int engine::run(istream &input, ostream &output) {
    OperationEngine engine;
    string line;
    while (getline(input, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        vector<string> lines;
        try {
            string command = command_of(tokens);
            if (command == "EXIT" || command == "QUIT") {
                arity(tokens, 1);
                output << "BYE\n";
                return 0;
            }
            lines = route(engine, command, tokens);
        } catch (const ProtocolError &error) {
            lines.push_back("ERR " + error.code);
        } catch (const exception &) {
            lines.push_back("ERR BAD_ARG");
        }
        for (const string &item : lines) {
            output << item << "\n";
        }
    }
    return 0;
}

int main() {
    ios::sync_with_stdio(false);
    return engine::run(cin, cout);
}
