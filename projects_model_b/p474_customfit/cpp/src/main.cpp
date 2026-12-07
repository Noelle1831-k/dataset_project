#include "common.hpp"

using namespace std;
using namespace engine;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        const ParsedLine parsed = parse_line(line);
        if (parsed.kind == ParsedLine::Kind::Blank) continue;
        if (parsed.kind == ParsedLine::Kind::Error) {
            cout << "ERR " << parsed.code << '\n';
            continue;
        }
        if (parsed.command == "EXIT" || parsed.command == "QUIT") return 0;
        for (const string &output : engine.execute(parsed.command, parsed.args)) {
            cout << output << '\n';
        }
    }
    return 0;
}
