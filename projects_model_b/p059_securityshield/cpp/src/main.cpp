#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
vector<string> dispatch(const string& command, const vector<string>& tokens,
                        OperationEngine& engine, Registry& registry) {
    if (command == "REGISTER") return engine.registerDevice(tokens);
    if (command == "UPDATE") return engine.updateDevice(tokens);
    if (command == "REMOVE") return engine.removeDevice(tokens);
    if (command == "SCAN") return engine.scanDevice(tokens);
    if (command == "ROLLBACK") return engine.rollback(tokens);
    const vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "FILTER") return handleFilter(registry, args);
    if (command == "REPORT") return handleReport(registry, args);
    throw CommandError("UNKNOWN_COMMAND");
}
}  // namespace

int main() {
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        const vector<string> tokens = tokenize(line);
        if (tokens.empty()) continue;
        if (tokens[0] == "EXIT" || tokens[0] == "QUIT") break;
        try {
            const vector<string> lines = dispatch(tokens[0], tokens, engine, registry);
            for (const string& output : lines) cout << output << '\n';
        } catch (const CommandError& error) {
            cout << "ERR " << error.code() << '\n';
        } catch (const exception&) {
            cout << "ERR UNKNOWN_COMMAND" << '\n';
        }
    }
    return 0;
}
