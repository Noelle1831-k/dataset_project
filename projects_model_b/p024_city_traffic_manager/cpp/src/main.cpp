#include "common.hpp"

using namespace std;
using namespace engine;

static string trimmed(const string &line) {
    size_t first = line.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = line.find_last_not_of(" \t\r\n");
    return line.substr(first, last - first + 1);
}

static string uppercase(string text) {
    for (char &ch : text) ch = static_cast<char>(toupper(ch));
    return text;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ops::OperationEngine engine;
    string raw;
    while (getline(cin, raw)) {
        string line = trimmed(raw);
        if (line.empty()) continue;
        string upper = uppercase(line);
        if (upper == "EXIT" || upper == "QUIT") {
            cout << "BYE\n";
            break;
        }
        try {
            Command command = lex::parse(line);
            vector<string> lines;
            if (command.verb == "FILTER") {
                lines = srch::filter(engine.registry(), command);
            } else if (command.verb == "REPORT") {
                lines = met::report(engine.registry(), engine.journal(), command);
            } else {
                lines = engine.apply(command);
            }
            for (const string &output : lines) cout << output << '\n';
        } catch (const EngineError &error) {
            cout << "ERR " << error.code << '\n';
        }
    }
    return 0;
}
