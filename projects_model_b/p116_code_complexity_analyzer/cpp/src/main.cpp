#include "common.hpp"

using namespace std;
using namespace engine;

int main() {
    ios::sync_with_stdio(false);
    OperationEngine engine;
    string line;
    vector<string> output;
    while (getline(cin, line)) {
        ParseResult parsed = lex_parse(line);
        if (parsed.blank) continue;
        if (parsed.status != Status::Ok) {
            output.push_back(string("ERR ") + status_code(parsed.status));
            continue;
        }
        if (parsed.stop) {
            output.push_back("OK BYE");
            break;
        }
        try {
            Result result = engine.execute(parsed.command, parsed.fields);
            for (const string &item : result.lines) output.push_back(item);
        } catch (...) {
            output.push_back("ERR ARG");
        }
    }
    for (const string &item : output) {
        cout << item << "\n";
    }
    return 0;
}
