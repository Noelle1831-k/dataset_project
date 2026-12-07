#include "common.hpp"

using namespace std;
using namespace engine;

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string rawLine;
    while (getline(cin, rawLine)) {
        LexLine parsed;
        if (!lex::splitLine(rawLine, parsed)) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        if (parsed.tokens.empty()) {
            continue;
        }
        const string& command = parsed.tokens[0];
        if (command == "EXIT" || command == "QUIT") {
            break;
        }
        if (!lex::isUppercaseCommand(command)) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        vector<string> args;
        args.reserve(parsed.tokens.size() - 1);
        for (size_t index = 1; index < parsed.tokens.size(); ++index) {
            args.push_back(parsed.tokens[index]);
        }
        OpResult result = engine.handle(command, args);
        for (const string& line : result.lines) {
            cout << line << '\n';
        }
    }
    return 0;
}
