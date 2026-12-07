#include "common.hpp"
using namespace std;
using namespace engine;

static vector<string> dispatch(const string &command, const vector<string> &tokens,
                               Registry &registry, OperationEngine &engine, bool &stop) {
    if (command == "QUIT" || command == "EXIT") {
        if (!tokens.empty()) throw LexError("SYNTAX");
        stop = true;
        return {};
    }
    Params params = decode_pairs(tokens);
    if (command == "REGISTER") return engine.register_vehicle(params);
    if (command == "TUNE") return engine.tune(params);
    if (command == "RUN") return engine.run(params);
    if (command == "QUERY") return query(registry, params);
    if (command == "LEADERBOARD") return leaderboard(registry, params);
    if (command == "ROLLBACK") return engine.rollback(params);
    if (command == "REPORT") {
        if (params.size() != 1 || params.count("id") == 0) throw LexError("BAD_KEY");
        string id = decode_id(params.at("id"));
        Vehicle *car = registry.get(id);
        if (car == nullptr) throw LexError("UNKNOWN_ID");
        return report_lines(*car, registry);
    }
    throw LexError("UNKNOWN_CMD");
}

int main() {
    Registry registry;
    Journal journal(registry);
    OperationEngine engine(registry, journal);
    string line;
    bool stop = false;
    while (!stop && getline(cin, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) continue;
        try {
            string command;
            vector<string> tokens = split_line(line, command);
            vector<string> output = dispatch(command, tokens, registry, engine, stop);
            for (const string &row : output) cout << row << '\n';
        } catch (const LexError &error) {
            cout << "ERR " << error.code << '\n';
        } catch (const exception &) {
            cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}
