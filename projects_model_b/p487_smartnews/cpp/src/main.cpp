#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

string statusCode(Status status) {
    switch (status) {
        case Status::Syntax: return "SYNTAX";
        case Status::BadArg: return "ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Duplicate: return "DUPLICATE";
        case Status::Range: return "RANGE";
        case Status::Empty: return "EMPTY";
        case Status::Ok: break;
    }
    return "STATE";
}

}

int main() {
    OperationEngine engine;
    string raw;
    while (std::getline(cin, raw)) {
        Line line;
        bool empty = false;
        Status status = lex::parseLine(raw, line, empty);
        if (status != Status::Ok) {
            cout << "ERR " << statusCode(status) << "\n";
            continue;
        }
        if (empty) continue;
        if (line.command == "EXIT" || line.command == "QUIT" || line.command == "EOF") {
            if (lex::checkKeys(line, {}, {}) != Status::Ok) {
                cout << "ERR " << statusCode(Status::BadArg) << "\n";
                continue;
            }
            break;
        }
        Response response = engine.dispatch(line);
        if (response.status != Status::Ok) {
            cout << "ERR " << statusCode(response.status) << "\n";
            continue;
        }
        for (const string& output : response.lines) cout << output << "\n";
    }
    return 0;
}
