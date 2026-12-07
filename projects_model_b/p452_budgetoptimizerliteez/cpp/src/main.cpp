#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
string trim_line(const string &text) {
    size_t first = 0;
    while (first < text.size() && isspace(static_cast<unsigned char>(text[first]))) {
        first += 1;
    }
    size_t last = text.size();
    while (last > first && isspace(static_cast<unsigned char>(text[last - 1]))) {
        last -= 1;
    }
    return text.substr(first, last - first);
}
}  // namespace

int main() {
    Engine engine;
    string raw;
    while (getline(cin, raw)) {
        string line = trim_line(raw);
        if (line.empty()) {
            continue;
        }
        vector<string> tokens = lex_tokenize(line);
        string command = lex_upper(tokens[0]);
        if (command == "EXIT" || command == "QUIT" || command == "EOF") {
            if (tokens.size() > 1) {
                cout << "ERR SYNTAX\n";
            }
            break;
        }
        Reply reply{false, {"ERR SYNTAX"}};
        if (command == "CREATE") {
            vector<string> args(tokens.begin() + 1, tokens.end());
            reply = ops_create(engine, args);
        } else if (command == "SPEND") {
            vector<string> args(tokens.begin() + 1, tokens.end());
            reply = ops_spend(engine, args);
        } else if (command == "UPDATE") {
            vector<string> args(tokens.begin() + 1, tokens.end());
            reply = ops_update(engine, args);
        } else if (command == "REMOVE") {
            vector<string> args(tokens.begin() + 1, tokens.end());
            reply = ops_remove(engine, args);
        } else if (command == "FILTER") {
            vector<string> args(tokens.begin() + 1, tokens.end());
            reply = srch_filter(engine.repo, args);
        } else if (command == "REPORT") {
            if (tokens.size() == 1) {
                reply = Reply{true, met_report(engine.repo)};
            }
        } else if (command == "ROLLBACK") {
            vector<string> args(tokens.begin() + 1, tokens.end());
            reply = ops_rollback(engine, args);
        }
        for (const string &output : reply.lines) {
            cout << output << '\n';
        }
    }
    return 0;
}
