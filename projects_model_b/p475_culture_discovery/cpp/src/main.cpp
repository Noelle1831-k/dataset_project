#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
void emit_error(Status status, vector<string>& lines) {
    lines.push_back("ERR " + status_name(status));
}
}  // namespace

int main() {
    Engine engine;
    string line;
    while (getline(cin, line)) {
        bool blank = true;
        for (char letter : line) {
            if (!isspace(static_cast<unsigned char>(letter))) {
                blank = false;
                break;
            }
        }
        if (blank) {
            continue;
        }
        string command;
        Fields fields;
        if (!lex_parse(line, command, fields)) {
            cout << "ERR BAD_ARG\n";
            continue;
        }
        if (command.empty()) {
            continue;
        }
        vector<string> lines;
        bool stop = false;
        if (command == "REGISTER" || command == "UPDATE" ||
            command == "REMOVE" || command == "ROLLBACK") {
            string message;
            Status status = Status::Unknown;
            if (command == "REGISTER") {
                status = ops_register(engine, fields, message);
            } else if (command == "UPDATE") {
                status = ops_update(engine, fields, message);
            } else if (command == "REMOVE") {
                status = ops_remove(engine, fields, message);
            } else {
                status = ops_rollback(engine, fields, message);
            }
            if (status == Status::Ok) {
                lines.push_back(message);
            } else {
                emit_error(status, lines);
            }
        } else if (command == "SEARCH") {
            size_t matched = 0;
            vector<Item> rows;
            Status status = srch_run(engine.registry, fields, matched, rows);
            if (status == Status::Ok) {
                lines = met_render_search(matched, rows);
            } else {
                emit_error(status, lines);
            }
        } else if (command == "REPORT") {
            Status status = met_report(engine.registry, fields, lines);
            if (status != Status::Ok) {
                lines.clear();
                emit_error(status, lines);
            }
        } else if (command == "EXIT" || command == "QUIT") {
            if (!fields.empty()) {
                cout << "ERR BAD_ARG\n";
                continue;
            }
            stop = true;
        } else {
            lines.push_back("ERR UNKNOWN");
        }
        for (const string& output : lines) {
            cout << output << '\n';
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
