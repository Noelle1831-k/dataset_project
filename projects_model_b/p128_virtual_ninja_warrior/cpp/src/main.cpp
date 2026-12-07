#include "common.hpp"

#include <iostream>

using namespace std;

namespace engine {

namespace {

string uppercase(const string& text) {
    string value;
    value.reserve(text.size());
    for (char ch : text) {
        if (ch >= 'a' && ch <= 'z') {
            value.push_back(static_cast<char>(ch - 'a' + 'A'));
        } else {
            value.push_back(ch);
        }
    }
    return value;
}

}  // namespace

pair<vector<string>, bool> dispatch(OperationEngine& engine, const string& line) {
    vector<string> tokens = tokenize(line);
    if (tokens.empty()) {
        return {vector<string>(), false};
    }
    string command = uppercase(tokens[0]);
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "EXIT" || command == "QUIT") {
        return {vector<string>(), true};
    }
    if (command == "REGISTER") {
        return {engine.register_ninja(args), false};
    }
    if (command == "UPDATE") {
        return {engine.update(args), false};
    }
    if (command == "REMOVE") {
        return {engine.remove(args), false};
    }
    if (command == "MOVE") {
        return {engine.move(args), false};
    }
    if (command == "ROLLBACK") {
        return {engine.rollback(args), false};
    }
    if (command == "FILTER") {
        if (args.size() != 2) {
            throw ProtocolError{"ARGS"};
        }
        i64 minimum = parse_int(args[0], 0, 1000000000);
        FilterMode wanted = parse_status(args[1]);
        return {filter_roster(engine.registry, minimum, wanted), false};
    }
    if (command == "RANK") {
        if (args.size() != 1) {
            throw ProtocolError{"ARGS"};
        }
        i64 limit = parse_int(args[0], 1, 1000);
        return {leaderboard(engine.registry, limit), false};
    }
    if (command == "REPORT") {
        if (!args.empty()) {
            throw ProtocolError{"ARGS"};
        }
        return {vector<string>{summarize(engine.registry)}, false};
    }
    throw ProtocolError{"UNKNOWN_CMD"};
}

int run() {
    OperationEngine engine;
    string raw;
    while (getline(cin, raw)) {
        try {
            pair<vector<string>, bool> result = dispatch(engine, raw);
            for (const string& output : result.first) {
                cout << output << '\n';
            }
            if (result.second) {
                break;
            }
        } catch (const ProtocolError& error) {
            cout << "ERR " << error.code << '\n';
        }
    }
    return 0;
}

}  // namespace engine

int main() {
    return engine::run();
}
