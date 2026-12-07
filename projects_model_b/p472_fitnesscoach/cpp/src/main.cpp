#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
void print_error(Err code) {
    cout << "ERR " << code_text(code) << '\n';
}

void print_lines(const vector<string> &lines) {
    for (const string &line : lines) cout << line << '\n';
}
}

int main() {
    ios::sync_with_stdio(false);
    Engine engine;
    string raw;
    while (getline(cin, raw)) {
        Line line;
        try {
            line = lex_line(raw);
        } catch (const CliError &error) {
            print_error(error.code);
            continue;
        }
        if (line.command.empty()) continue;
        if (line.command == "EXIT" || line.command == "QUIT") return 0;
        try {
            if (line.command == "REGISTER") print_lines(engine.cmd_register(line));
            else if (line.command == "ADDEX") print_lines(engine.cmd_addex(line));
            else if (line.command == "REMOVEEX") print_lines(engine.cmd_removeex(line));
            else if (line.command == "PLAN") print_lines(engine.cmd_plan(line));
            else if (line.command == "LOG") print_lines(engine.cmd_log(line));
            else if (line.command == "ROLLBACK") print_lines(engine.cmd_rollback(line));
            else if (line.command == "SEARCH") print_lines(render_search(engine.registry, line));
            else if (line.command == "BOARD") print_lines(render_board(engine.registry, line));
            else if (line.command == "REPORT") {
                require_keys(line, {"id"});
                string id = parse_id(line, "id");
                auto found = engine.registry.clients.find(id);
                if (found == engine.registry.clients.end()) throw CliError(Err::NotFound);
                print_lines({render_report(found->second)});
            } else {
                throw CliError(Err::UnknownCmd);
            }
        } catch (const CliError &error) {
            print_error(error.code);
        }
    }
    return 0;
}
