#include "common.hpp"
using namespace std;
using namespace engine;

int main() {
    ios::sync_with_stdio(false);
    Lexer lexer;
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string line;
    vector<string> output;
    while (getline(cin, line)) {
        Request request;
        Status parsed = lexer.parseLine(line, request);
        if (parsed == Status::Syntax) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        if (parsed == Status::BadArg) {
            cout << "ERR ARG\n";
            continue;
        }
        if (request.cmd == "SKIP") continue;
        if (request.cmd == "EXIT") break;
        Status executed = engine.execute(request, output);
        if (executed != Status::Ok) {
            cout << "ERR " << statusText(executed) << "\n";
            continue;
        }
        for (const string &row : output) cout << row << "\n";
    }
    return 0;
}
