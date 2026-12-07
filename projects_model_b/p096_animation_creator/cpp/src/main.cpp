#include "common.hpp"

using namespace std;
using namespace engine;

static bool is_blank(const string &line) {
    for (char ch : line) {
        if (!isspace(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    return true;
}

static bool is_mutation(const string &command) {
    return command == "REGISTER" || command == "KEYFRAME" ||
           command == "REMOVE" || command == "ROLLBACK";
}

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal;
    OperationEngine operations(registry, journal);
    string line;
    while (getline(cin, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (is_blank(line)) {
            continue;
        }
        try {
            vector<string> tokens = tokenize(line);
            string command = to_upper(tokens.front());
            vector<string> tail(tokens.begin() + 1, tokens.end());
            Args args = decode_args(tail);
            if (command == "EXIT" || command == "QUIT") {
                if (!args.empty()) {
                    throw LexError("ARG");
                }
                break;
            }
            vector<string> output;
            if (is_mutation(command)) {
                output = operations.execute(command, args);
            } else if (command == "FILTER") {
                output = filter_lines(registry, args);
            } else if (command == "REPORT") {
                output = report_lines(registry, args);
            } else if (command == "LEADERBOARD") {
                output = leaderboard_lines(registry, args);
            } else {
                throw LexError("UNKNOWN");
            }
            for (const string &entry : output) {
                cout << entry << '\n';
            }
        } catch (const LexError &error) {
            cout << "ERR " << error.code << '\n';
        } catch (...) {
            cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}
