#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

vector<string> route(OperationEngine &engine, const string &command,
                     const vector<string> &tokens) {
    if (command == "INIT") return engine.init(tokens);
    if (command == "ROLE") return engine.role(tokens);
    if (command == "ASSIGN") return engine.assign(tokens);
    if (command == "ADVANCE") return engine.advance(tokens);
    if (command == "UNDO") return engine.undo(tokens);
    if (command == "FILTER") return engine.filter(tokens);
    if (command == "REPORT") return engine.report(tokens);
    return {"ERR CMD"};
}

int run_stream(istream &input, ostream &output) {
    OperationEngine engine;
    string raw;
    while (getline(input, raw)) {
        vector<string> tokens = lex_tokenize(raw);
        if (tokens.empty()) {
            continue;
        }
        string command = lex_command(tokens);
        if (command == "EXIT" || command == "QUIT") {
            break;
        }
        vector<string> lines = route(engine, command, tokens);
        for (const string &line : lines) {
            output << line << '\n';
        }
    }
    return 0;
}

} // namespace engine

int main() {
    return run_stream(cin, cout);
}
