#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

static pair<string, bool> dispatch(
    OperationEngine &engine, const vector<string> &tokens) {
    string command = tokens[0];
    for (char &letter : command) {
        if (letter >= 'a' && letter <= 'z') {
            letter = static_cast<char>(letter - 'a' + 'A');
        }
    }
    if (command == "INIT") {
        return {engine.initialize(tokens), false};
    }
    if (command == "SWAP") {
        return {engine.swap(tokens), false};
    }
    if (command == "UNDO") {
        return {engine.undo(tokens), false};
    }
    if (command == "FILTER") {
        return {engine.filter_color(tokens), false};
    }
    if (command == "HISTORY") {
        return {engine.history(tokens), false};
    }
    if (command == "REPORT") {
        require_no_fields(tokens);
        if (!engine.repository.has_game()) {
            throw CliError("ERR NO_GAME");
        }
        return {Metrics(engine.repository).render(), false};
    }
    if (command == "EXIT" || command == "QUIT") {
        require_no_fields(tokens);
        return {"OK BYE", true};
    }
    throw CliError("ERR UNKNOWN");
}

int main(void) {
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r") == string::npos) {
            continue;
        }
        try {
            const pair<string, bool> result = dispatch(engine, tokenize(line));
            cout << result.first << '\n';
            if (result.second) {
                break;
            }
        } catch (const CliError &error) {
            cout << error.code << '\n';
        } catch (const exception &) {
            cout << "ERR ARGS" << '\n';
        }
    }
    return 0;
}
