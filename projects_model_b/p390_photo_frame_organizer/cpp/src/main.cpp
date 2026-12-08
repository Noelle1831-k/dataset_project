#include "common.hpp"

#include <iostream>

using namespace std;
using namespace engine;

using Handler = vector<string> (OperationEngine::*)(const Pairs &);

int main() {
    const map<string, Handler> table{
        {"register", &OperationEngine::register_frame},
        {"update", &OperationEngine::update_frame},
        {"remove", &OperationEngine::remove_frame},
        {"inspect", &OperationEngine::inspect_frame},
        {"filter", &OperationEngine::filter_command},
        {"leaderboard", &OperationEngine::leaderboard},
        {"rollback", &OperationEngine::rollback},
    };
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) continue;
        try {
            string command = read_command(tokens);
            if (command == "exit" || command == "quit") {
                if (tokens.size() > 1) throw ParseError(Status::BadArg);
                break;
            }
            auto found = table.find(command);
            if (found == table.end()) throw ParseError(Status::Syntax);
            Pairs pairs = read_pairs(tokens);
            vector<string> lines = (engine.*(found->second))(pairs);
            for (const string &output : lines) cout << output << '\n';
        } catch (const ParseError &error) {
            cout << "ERR " << error_text(error.status) << '\n';
        } catch (const exception &) {
            cout << "ERR ARG\n";
        }
    }
    return 0;
}
