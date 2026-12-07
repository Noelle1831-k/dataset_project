#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::dispatch(Engine& engine, const string& command,
                                const vector<string>& tokens) {
    map<string, string> pairs = parsePairs(tokens, 1);
    if (command == "REGISTER") return {engine.registerUser(pairs)};
    if (command == "BUDGET") return {engine.budget(pairs)};
    if (command == "SPEND") return {engine.spend(pairs)};
    if (command == "ROLLBACK") return {engine.rollback(pairs)};
    if (command == "FILTER") return filterUsers(engine.registry, pairs);
    if (command == "TOP") return rankUsers(engine.registry, pairs);
    if (command == "REPORT") {
        checkKeys(pairs, {"id"}, {});
        string uid = word(pairs.at("id"), 1, 12);
        const User& user = engine.registry.get(uid);
        return {renderReport(uid, calculate(engine.registry, user))};
    }
    fail(Status::BadArg, "COMMAND");
}

int engine::run(istream& input, ostream& output) {
    Registry registry;
    Journal journal;
    Engine engine{registry, journal};
    string raw;
    while (getline(input, raw)) {
        if (trim(raw).empty()) continue;
        try {
            vector<string> tokens = splitLine(raw);
            string command = upperAscii(tokens[0]);
            if (command == "EXIT" || command == "QUIT") {
                if (tokens.size() != 1) fail(Status::BadArg, "ARG");
                break;
            }
            vector<string> responses = dispatch(engine, command, tokens);
            for (const string& response : responses) {
                output << response << '\n';
            }
        } catch (const EngineError& error) {
            output << "ERR " << error.code << '\n';
        } catch (...) {
            output << "ERR ARG\n";
        }
    }
    return 0;
}

int main(void) {
    return engine::run(cin, cout);
}
