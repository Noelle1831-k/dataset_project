#include "common.hpp"

using namespace std;
using namespace engine;



int main() {
    Registry registry;
    Journal journal;
    OperationEngine operations(registry, journal);
    string line;
    while (getline(cin, line)) {
        try {
            Lexed lexed = lexLine(line);
            if (lexed.empty) {
                continue;
            }
            if (lexed.command == "EXIT" || lexed.command == "QUIT") {
                if (!lexed.fields.empty()) {
                    throw ProtocolError(Status::Syntax);
                }
                break;
            }
            vector<string> output;
            if (lexed.command == "ADD") {
                output = operations.add(lexed.fields);
            } else if (lexed.command == "UPDATE") {
                output = operations.update(lexed.fields);
            } else if (lexed.command == "REMOVE") {
                output = operations.remove(lexed.fields);
            } else if (lexed.command == "PLAN") {
                output = operations.plan(lexed.fields);
            } else if (lexed.command == "FILTER") {
                output = operations.filter(lexed.fields);
            } else if (lexed.command == "REPORT") {
                output = operations.report();
            } else if (lexed.command == "ROLLBACK") {
                output = operations.rollback(lexed.fields);
            } else {
                throw ProtocolError(Status::Command);
            }
            for (const string &row : output) {
                cout << row << "\n";
            }
        } catch (const ProtocolError &error) {
            cout << "ERR " << statusCode(error.code) << "\n";
        } catch (const exception &) {
            cout << "ERR ARG\n";
        }
    }
    return 0;
}

