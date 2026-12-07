#include "common.hpp"

#include <iostream>

using namespace std;
using namespace engine;

namespace {

Status route(const vector<string> &tokens, Engine &engine,
             vector<string> &lines, bool &stop) {
    string command = tokens[0];
    for (char &ch : command) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    const vector<string> args(tokens.begin() + 1, tokens.end());
    stop = false;
    if (command == "EXIT" || command == "QUIT") {
        if (!args.empty()) {
            return Status::BadSyntax;
        }
        stop = true;
        return Status::Ok;
    }
    if (command == "REGISTER") {
        return engine.register_project(args, lines);
    }
    if (command == "UPDATE") {
        return engine.update_project(args, lines);
    }
    if (command == "REMOVE") {
        return engine.remove_project(args, lines);
    }
    if (command == "ROLLBACK") {
        return engine.rollback(args, lines);
    }
    if (command == "FILTER") {
        return engine.filter(args, lines);
    }
    if (command == "LEADERBOARD") {
        return engine.leaderboard(args, lines);
    }
    if (command == "REPORT") {
        return engine.report(args, lines);
    }
    return Status::UnknownCommand;
}

}  // namespace

int main(void) {
    Registry registry;
    JournalLog journal;
    Engine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens;
        lex_split(line, tokens);
        if (tokens.empty()) {
            continue;
        }
        vector<string> lines;
        bool stop = false;
        const Status status = route(tokens, engine, lines, stop);
        if (status != Status::Ok) {
            cout << "ERR " << status_text(status) << '\n';
        } else {
            for (const string &output : lines) {
                cout << output << '\n';
            }
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
