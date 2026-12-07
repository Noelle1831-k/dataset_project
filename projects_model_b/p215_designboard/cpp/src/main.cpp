#include "common.hpp"

#include <iostream>

using namespace std;
using namespace engine;

int main(void) {
    Engine engine;
    string line;
    string cmd;
    map<string, string> pairs;
    while (getline(cin, line)) {
        bool has_command = false;
        try {
            has_command = tokenize(line, cmd, pairs);
        } catch (Failure& failure) {
            cout << "ERR " << failure.code << "\n";
            continue;
        }
        if (!has_command) {
            continue;
        }
        if (cmd == "EXIT" || cmd == "QUIT") {
            break;
        }
        try {
            const vector<string> lines = engine.execute(cmd, pairs);
            for (const string& out_line : lines) {
                cout << out_line << "\n";
            }
        } catch (Failure& failure) {
            cout << "ERR " << failure.code << "\n";
        } catch (exception&) {
            cout << "ERR INTERNAL\n";
        } catch (...) {
            cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}
