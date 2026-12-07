#include "common.hpp"

#include <exception>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;
using namespace engine;

namespace {

using Handler = vector<string> (*)(Engine &, const Fields &);

const map<string, Handler> &handlers() {
    static const map<string, Handler> table = {
        {"INIT", [](Engine &engine, const Fields &fields) { return engine.init(fields); }},
        {"REGISTER",
         [](Engine &engine, const Fields &fields) { return engine.registerCar(fields); }},
        {"MOVE", [](Engine &engine, const Fields &fields) { return engine.move(fields); }},
        {"UNDO", [](Engine &engine, const Fields &fields) { return engine.undo(fields); }},
        {"SCORE", [](Engine &engine, const Fields &fields) { return engine.score(fields); }},
        {"LEADERBOARD",
         [](Engine &engine, const Fields &fields) { return leaderboard(engine, fields); }},
        {"STATE", [](Engine &engine, const Fields &fields) { return engine.state(fields); }},
    };
    return table;
}

vector<string> dispatch(Engine &engine, const string &command, const Fields &fields) {
    auto it = handlers().find(command);
    if (it == handlers().end()) {
        throw Fault("UNKNOWN");
    }
    return it->second(engine, fields);
}

}  // namespace

int main() {
    Engine engine;
    vector<string> sink;
    string line;
    while (getline(cin, line)) {
        try {
            vector<string> tokens = tokenize(line);
            if (tokens.empty()) {
                continue;
            }
            string command = commandOf(tokens);
            if (command == "EXIT" || command == "QUIT") {
                if (tokens.size() != 1) {
                    throw Fault("SYNTAX");
                }
                break;
            }
            vector<string> emitted = dispatch(engine, command, fieldMap(tokens));
            for (const string &item : emitted) {
                sink.push_back(item);
            }
        } catch (const Fault &fault) {
            sink.push_back("ERR " + fault.code);
        } catch (const exception &) {
            sink.push_back("ERR SYNTAX");
        }
    }
    for (const string &item : sink) {
        cout << item << '\n';
    }
    return 0;
}
