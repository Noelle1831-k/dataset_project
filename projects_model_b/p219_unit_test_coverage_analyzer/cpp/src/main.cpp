#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool process_line(OperationEngine &engine, const string &rawLine) {
    const vector<string> tokens = lex_split(rawLine);
    if (tokens.empty()) {
        return false;
    }
    try {
        const OperationResult result = engine.execute(tokens);
        for (const string &line : result.lines) {
            cout << line << '\n';
        }
        return result.stop;
    } catch (const ProtocolError &error) {
        cout << "ERR " << error.code << '\n';
        return false;
    } catch (const exception &) {
        cout << "ERR INTERNAL\n";
        return false;
    }
}
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        if (process_line(engine, line)) {
            break;
        }
    }
    return 0;
}
