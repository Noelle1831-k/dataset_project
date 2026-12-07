#include "common.hpp"

using namespace std;

namespace engine {

static string formatError(const ParseError& error) {
    return error.detail.empty() ? "ERR " + error.code : "ERR " + error.code + " " + error.detail;
}

bool runLine(Engine& engine, const string& line, vector<string>& output) {
    Command command;
    try {
        command = parseLine(line);
    } catch (const ParseError& error) {
        output.push_back(formatError(error));
        return false;
    }
    if (!command.present) {
        return false;
    }
    if (command.verb == "EXIT" || command.verb == "QUIT") {
        return true;
    }
    try {
        vector<string> lines = engine.dispatch(command.verb, command.tokens);
        output.insert(output.end(), lines.begin(), lines.end());
    } catch (const ParseError& error) {
        output.push_back(formatError(error));
    }
    return false;
}

}  // namespace engine

int main(void) {
    engine::Registry registry;
    engine::Journal journal;
    engine::Engine engine(registry, journal);
    vector<string> output;
    string line;
    while (getline(cin, line)) {
        if (engine::runLine(engine, line, output)) {
            break;
        }
    }
    for (size_t i = 0; i < output.size(); ++i) {
        cout << output[i] << "\n";
    }
    return 0;
}
