#include "common.hpp"

using namespace std;
using namespace engine;

int main() {
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        string command;
        Fields fields;
        Status status = lexDecode(line, command, fields);
        if (status != Status::Ok) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        if (command.empty()) continue;
        if (command == "EXIT" || command == "QUIT") {
            if (!fields.empty()) {
                cout << "ERR SYNTAX\n";
                continue;
            }
            break;
        }
        try {
            vector<string> lines = engine.execute(command, fields);
            for (const string &output : lines) cout << output << "\n";
        } catch (const DomainError &error) {
            cout << "ERR " << error.code << "\n";
        } catch (const exception &) {
            cout << "ERR BAD_ARG\n";
        }
    }
    return 0;
}
