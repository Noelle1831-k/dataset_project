#include "common.hpp"

using namespace std;
using namespace engine;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    OperationEngine engine;
    using Handler = vector<string> (OperationEngine::*)(const map<string, string> &);
    const map<string, Handler> routes = {
        {"LOAD", &OperationEngine::load},
        {"UPDATE", &OperationEngine::update},
        {"REMOVE", &OperationEngine::remove},
        {"BLEND", &OperationEngine::blend},
        {"ROLLBACK", &OperationEngine::rollback},
        {"INSPECT", &OperationEngine::inspect},
        {"LEADERBOARD", &OperationEngine::leaderboard},
    };
    string line;
    while (getline(cin, line)) {
        ParsedLine parsed = lex_parse_line(line);
        if (parsed.status != Status::Ok) {
            cout << "ERR " << met_status_name(parsed.status) << '\n';
            continue;
        }
        if (parsed.stop) break;
        if (parsed.command.empty()) continue;
        auto route = routes.find(parsed.command);
        if (route == routes.end()) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        vector<string> lines = (engine.*route->second)(parsed.args);
        for (const string &output : lines) cout << output << '\n';
    }
    return 0;
}
