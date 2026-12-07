#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
vector<string> dispatch(OperationEngine &engine, const string &command,
                        const vector<string> &args) {
    if (command == "REGISTER") {
        return {"OK REGISTER id=" + engine.register_product(args)};
    }
    if (command == "UPDATE") {
        return {"OK UPDATE id=" + engine.update_product(args)};
    }
    if (command == "REMOVE") {
        return {"OK REMOVE id=" + engine.remove_product(args)};
    }
    if (command == "SEARCH") {
        return run_search(engine.registry, args);
    }
    if (command == "LEADERBOARD") {
        return run_leaderboard(engine.registry, args);
    }
    if (command == "REPORT") {
        if (!args.empty()) {
            throw ProtocolError("SYNTAX", "REPORT takes no arguments");
        }
        return render_report(engine.registry.all());
    }
    if (command == "ROLLBACK") {
        auto result = engine.rollback(args);
        return {"OK ROLLBACK undone=" + to_string(result.first) +
                " remaining=" + to_string(result.second)};
    }
    throw ProtocolError("SYNTAX", "unknown command");
}
}  // namespace

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string command = tokens[0];
        for (char &ch : command) {
            ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        }
        if (command == "EXIT" || command == "QUIT") {
            if (tokens.size() != 1) {
                cout << "ERR SYNTAX\n";
                continue;
            }
            break;
        }
        vector<string> args(tokens.begin() + 1, tokens.end());
        try {
            vector<string> output = dispatch(engine, command, args);
            for (const string &entry : output) {
                cout << entry << '\n';
            }
        } catch (const ProtocolError &error) {
            cout << "ERR " << error.code << '\n';
        } catch (const exception &) {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}
