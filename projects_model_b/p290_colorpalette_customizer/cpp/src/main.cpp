#include "common.hpp"

namespace engine {
using namespace std;

namespace {

bool dispatch(Engine &engine, const string &command, const vector<Token> &tokens,
              string &output) {
    if (command == "EXIT" || command == "QUIT") {
        if (!tokens.empty()) {
            throw Fault{"SYNTAX"};
        }
        return false;
    }
    if (command == "REGISTER") {
        output = ops_register(engine, tokens);
        return true;
    }
    if (command == "ADJUST") {
        output = ops_adjust(engine, tokens);
        return true;
    }
    if (command == "REMOVE") {
        output = ops_remove(engine, tokens);
        return true;
    }
    if (command == "ROLLBACK") {
        output = ops_rollback(engine, tokens);
        return true;
    }
    const vector<Color> colors = reg_values(engine.registry);
    if (command == "FILTER") {
        output = srch_filter(colors, tokens);
        return true;
    }
    if (command == "LEADERBOARD") {
        output = srch_leaderboard(colors, tokens);
        return true;
    }
    if (command == "REPORT") {
        if (!tokens.empty()) {
            throw Fault{"SYNTAX"};
        }
        output = met_report(colors);
        return true;
    }
    throw Fault{"UNKNOWN_CMD"};
}

}  // namespace

bool run_session(istream &stream) {
    Engine engine;
    string line;
    while (getline(stream, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.find_first_not_of(" \t\v\f") == string::npos) {
            continue;
        }
        try {
            const Lexed parsed = lex_line(line);
            string output;
            if (!dispatch(engine, parsed.command, parsed.tokens, output)) {
                return true;
            }
            cout << output << '\n';
        } catch (const Fault &fault) {
            cout << "ERR " << fault.code << '\n';
        }
    }
    return true;
}

}  // namespace engine

int main() {
    engine::run_session(std::cin);
    return 0;
}
