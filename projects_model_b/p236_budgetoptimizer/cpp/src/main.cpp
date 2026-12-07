#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string trimLine(const string &line) {
    size_t first = line.find_first_not_of(" \t\r\n\v\f");
    if (first == string::npos) {
        return "";
    }
    size_t last = line.find_last_not_of(" \t\r\n\v\f");
    return line.substr(first, last - first + 1);
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    OperationEngine engine;
    string raw;
    while (getline(cin, raw)) {
        string line = trimLine(raw);
        if (line.empty()) {
            continue;
        }
        try {
            Command command = decodeLine(line);
            if (command.verb == "EXIT" || command.verb == "QUIT") {
                break;
            }
            vector<string> output = engine.dispatch(command.verb, command.args);
            for (const string &entry : output) {
                cout << entry << '\n';
            }
        } catch (const LexError &error) {
            cout << "ERR " << error.code << '\n';
        } catch (...) {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}
