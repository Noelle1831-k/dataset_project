#include "common.hpp"
using namespace std;
using namespace engine;

static void emit(const vector<string> &lines) {
    for (const string &line : lines) cout << line << "\n";
}

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Engine engine;
    string raw;
    while (getline(cin, raw)) {
        size_t first = raw.find_first_not_of(" \t\r\n");
        if (first == string::npos) continue;
        size_t last = raw.find_last_not_of(" \t\r\n");
        string line = raw.substr(first, last - first + 1);
        vector<string> lines;
        try {
            Lexed lexed = split_line(line);
            if (lexed.command == "EXIT" || lexed.command == "QUIT") break;
            lines = engine.execute(lexed.command, parse_pairs(lexed.tokens));
        } catch (const LexError &error) {
            lines = {"ERR " + status_text(error.code)};
        } catch (const exception &) {
            lines = {"ERR SYNTAX"};
        }
        emit(lines);
    }
    return 0;
}
