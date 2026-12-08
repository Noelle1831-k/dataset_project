#include "common.hpp"
using namespace std;
using namespace engine;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    OperationEngine engine;
    map<string, function<vector<string>(OperationEngine &, const Params &)>> handlers;
    handlers["DEFINE"] = [](OperationEngine &op, const Params &p) { return op.define(p); };
    handlers["APPEND"] = [](OperationEngine &op, const Params &p) { return op.append(p); };
    handlers["FILTER"] = [](OperationEngine &op, const Params &p) { return op.filter(p); };
    handlers["FORMAT"] = [](OperationEngine &op, const Params &p) { return op.format(p); };
    handlers["ROLLBACK"] = [](OperationEngine &op, const Params &p) { return op.rollback(p); };
    handlers["REPORT"] = [](OperationEngine &op, const Params &p) { return op.report(p); };
    handlers["LEADERBOARD"] = [](OperationEngine &op, const Params &p) {
        return op.leaderboard(p);
    };
    string line;
    while (getline(cin, line)) {
        bool blank = true;
        for (char ch : line) {
            if (!isspace(static_cast<unsigned char>(ch))) blank = false;
        }
        if (blank) continue;
        try {
            ParsedLine parsed = tokenize(line);
            if (parsed.command == "EXIT" || parsed.command == "QUIT") {
                if (!parsed.params.empty()) {
                    cout << "ERR SYNTAX\n";
                    continue;
                }
                break;
            }
            auto found = handlers.find(parsed.command);
            if (found == handlers.end()) {
                cout << "ERR SYNTAX\n";
                continue;
            }
            vector<string> lines = found->second(engine, parsed.params);
            for (const string &output : lines) cout << output << "\n";
        } catch (const ProtocolError &error) {
            cout << "ERR " << error.code << "\n";
        } catch (const exception &) {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}
