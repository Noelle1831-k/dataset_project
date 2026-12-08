#include "common.hpp"
#include <exception>

using namespace std;
using namespace engine;

static bool is_exit_word(const string &command) {
    return command == "EXIT" || command == "QUIT";
}

int main() {
    ios::sync_with_stdio(false);
    Registry repository;
    Journal journal;
    OperationEngine engine(repository, journal);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = lex::tokenize(line);
        if (tokens.empty()) continue;
        string command = lex::normalize(tokens[0]);
        if (is_exit_word(command)) break;
        vector<string> payload(tokens.begin() + 1, tokens.end());
        vector<string> output;
        try {
            engine.handle(command, payload, output);
        } catch (const exception &) {
            output.push_back("ERR SYNTAX");
        }
        for (const string &text : output) cout << text << '\n';
    }
    return 0;
}
