#include "common.hpp"
#include <algorithm>
#include <iostream>
using namespace std;
using namespace engine;

namespace engine {

namespace {

void emitReply(const Reply &reply) {
    if (reply.status == Status::Ok) {
        cout << reply.text << "\n";
    } else {
        cout << "ERR " << reply.code << "\n";
    }
}

bool route(const vector<string> &tokens, Registry &repo, OperationEngine &engine) {
    const string command = lexUpper(tokens[0]);
    if (command == "EXIT" || command == "QUIT") {
        if (tokens.size() == 1) {
            return true;
        }
        cout << "ERR ARG\n";
        return false;
    }
    const vector<string> &known = lexCommands();
    if (find(known.begin(), known.end(), command) == known.end()) {
        cout << "ERR SYNTAX\n";
        return false;
    }
    if (command == "FOUND") {
        if (tokens.size() != 3 || !lexValidIdent(tokens[1])) {
            cout << "ERR ARG\n";
        } else {
            emitReply(engine.found(tokens[1], lexLower(tokens[2])));
        }
    } else if (command == "BUILD") {
        if (tokens.size() != 3 || !lexValidIdent(tokens[1])) {
            cout << "ERR ARG\n";
        } else {
            emitReply(engine.build(tokens[1], lexLower(tokens[2])));
        }
    } else if (command == "ADVANCE") {
        i64 ticks = 0;
        bool parsed = tokens.size() == 3 && lexInteger(tokens[2], 1, 100, ticks);
        if (!parsed || !lexValidIdent(tokens[1])) {
            cout << "ERR ARG\n";
        } else {
            emitReply(engine.advance(tokens[1], ticks));
        }
    } else if (command == "DEMOLISH") {
        if (tokens.size() != 3 || !lexValidIdent(tokens[1])) {
            cout << "ERR ARG\n";
        } else if (structureInfo(lexLower(tokens[2])) == nullptr) {
            cout << "ERR STRUCTURE\n";
        } else {
            emitReply(engine.demolish(tokens[1], lexLower(tokens[2])));
        }
    } else if (command == "STATUS") {
        if (tokens.size() != 2 || !lexValidIdent(tokens[1])) {
            cout << "ERR ARG\n";
        } else {
            Colony *colony = repo.find(tokens[1]);
            cout << (colony == nullptr ? "ERR NOT_FOUND" : statusLine(*colony)) << "\n";
        }
    } else if (command == "RANK") {
        if (tokens.size() != 1) {
            cout << "ERR ARG\n";
        } else {
            vector<string> lines = rankLines(topColonies(repo.allItems()));
            for (const string &line : lines) {
                cout << line << "\n";
            }
        }
    } else if (command == "UNDO") {
        if (tokens.size() != 2 || !lexValidIdent(tokens[1])) {
            cout << "ERR ARG\n";
        } else {
            emitReply(engine.undo(tokens[1]));
        }
    }
    return false;
}

} // namespace

int runCli() {
    Registry repo;
    Journal journal;
    OperationEngine engine(repo, journal);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = lexTokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (route(tokens, repo, engine)) {
            break;
        }
    }
    return 0;
}

} // namespace engine

int main(void) {
    return engine::runCli();
}
