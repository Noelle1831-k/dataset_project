#include "common.hpp"
#include <cctype>
using namespace std;
using namespace engine;

int engine::dispatch(const vector<string> &tokens, Registry &registry,
                     OperationEngine &operations, bool &stop) {
    stop = false;
    if (tokens.empty()) {
        return 0;
    }
    string command = tokens[0];
    for (char &character : command) {
        character = static_cast<char>(toupper(static_cast<unsigned char>(character)));
    }
    if (command == "EXIT" || command == "QUIT") {
        expect_arity(tokens, 1);
        stop = true;
        return 0;
    }
    if (command == "CREATE") {
        expect_arity(tokens, 4);
        cout << operations.create(parse_loop_id(tokens[1]),
            parse_int(tokens[2], 20, 300), parse_int(tokens[3], 0, 11)) << '\n';
        return 0;
    }
    if (command == "SET") {
        expect_arity(tokens, 6);
        cout << operations.set_chord(parse_loop_id(tokens[1]),
            parse_int(tokens[2], 0, 31), parse_int(tokens[3], 0, 11),
            parse_quality(tokens[4]), parse_int(tokens[5], 1, 16)) << '\n';
        return 0;
    }
    if (command == "REMOVE") {
        expect_arity(tokens, 3);
        cout << operations.remove_chord(parse_loop_id(tokens[1]),
            parse_int(tokens[2], 0, 31)) << '\n';
        return 0;
    }
    if (command == "ROLLBACK") {
        expect_arity(tokens, 3);
        cout << operations.rollback(parse_loop_id(tokens[1]),
            parse_int(tokens[2], 1, 64)) << '\n';
        return 0;
    }
    if (command == "FILTER") {
        expect_arity(tokens, 4);
        string quality = parse_quality(tokens[1]);
        int low = parse_int(tokens[2], 0, 16);
        int high = parse_int(tokens[3], 0, 16);
        if (low > high) {
            throw EngineError(Status::BadArg, "ERR ARG");
        }
        for (const string &line : filter_events(registry, quality, low, high)) {
            cout << line << '\n';
        }
        return 0;
    }
    if (command == "REPORT") {
        expect_arity(tokens, 2);
        const Loop *loop = registry.get(parse_loop_id(tokens[1]));
        if (loop == nullptr) {
            throw EngineError(Status::NotFound, "ERR NOT_FOUND");
        }
        if (loop->chords.empty()) {
            throw EngineError(Status::Empty, "ERR EMPTY");
        }
        cout << report_line(*loop) << '\n';
        return 0;
    }
    if (command == "LEADERBOARD") {
        expect_arity(tokens, 2);
        for (const string &line : leaderboard(registry, parse_int(tokens[1], 1, 100))) {
            cout << line << '\n';
        }
        return 0;
    }
    throw EngineError(Status::Syntax, "ERR SYNTAX");
}

int engine::run() {
    Registry registry;
    Journal journal;
    OperationEngine operations(registry, journal);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        bool stop = false;
        try {
            dispatch(tokens, registry, operations, stop);
        } catch (const EngineError &error) {
            cout << error.code << '\n';
        }
        if (stop) {
            break;
        }
    }
    return 0;
}

int main() {
    return engine::run();
}
