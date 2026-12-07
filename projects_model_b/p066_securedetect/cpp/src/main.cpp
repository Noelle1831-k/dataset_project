#include "common.hpp"
using namespace std;
using namespace engine;

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    JournalLog journal;
    string line;
    while (getline(cin, line)) {
        try {
            string command;
            Args args;
            if (!tokenize(line, command, args)) {
                continue;
            }
            if (command == "EXIT" || command == "QUIT") {
                break;
            }
            const vector<string> output = dispatch(registry, journal, command, args);
            for (const string& response : output) {
                cout << response << '\n';
            }
        } catch (const ProtocolError& error) {
            cout << "ERR " << error.code << '\n';
        } catch (const exception&) {
            cout << "ERR SYNTAX" << '\n';
        }
    }
    return 0;
}
