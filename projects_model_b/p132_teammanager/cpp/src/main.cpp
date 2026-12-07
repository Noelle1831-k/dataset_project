#include "common.hpp"

using namespace std;
using namespace engine;

int main() {
    Engine engine;
    string line;
    while (getline(cin, line)) {
        if (is_blank(line)) {
            continue;
        }
        Command command;
        if (!parse_command(line, command)) {
            cout << "ERR SYNTAX\n";
            continue;
        }
        vector<string> output;
        Status status = Status::Ok;
        if (command.name == "EXIT") {
            if (!command.fields.empty()) {
                cout << "ERR BAD_ARG\n";
                continue;
            }
            break;
        } else if (command.name == "INIT") {
            status = engine.init(command, output);
        } else if (command.name == "SIGN") {
            status = engine.sign(command, output);
        } else if (command.name == "TRAIN") {
            status = engine.train(command, output);
        } else if (command.name == "MATCH") {
            status = engine.match(command, output);
        } else if (command.name == "ROLLBACK") {
            status = engine.rollback(command, output);
        } else if (command.name == "REPORT") {
            if (!engine.state().initialized) {
                status = Status::NoInit;
            } else {
                status = build_report(engine.state(), command, output);
            }
        } else {
            status = Status::Unknown;
        }
        if (status == Status::Ok) {
            for (const string &text : output) {
                cout << text << '\n';
            }
        } else {
            cout << "ERR " << status_code(status) << '\n';
        }
    }
    return 0;
}
