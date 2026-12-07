#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

vector<string> handle_command(OperationEngine &engine, const Tokens &tokens) {
    if (tokens.command == "REGISTER") return engine.register_employee(parse_args(tokens.raw));
    if (tokens.command == "REQUEST") return engine.request_vacation(parse_args(tokens.raw));
    if (tokens.command == "DECIDE") return engine.decide(parse_args(tokens.raw));
    if (tokens.command == "CANCEL") return engine.cancel(parse_args(tokens.raw));
    if (tokens.command == "ROLLBACK") return engine.rollback(parse_args(tokens.raw));
    if (tokens.command == "FILTER") return filter_requests(engine.registry, parse_args(tokens.raw));
    if (tokens.command == "REPORT") return render_report(engine.registry, parse_args(tokens.raw));
    return {"ERR UNKNOWN"};
}

}  // namespace

int main() {
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        Tokens tokens;
        try {
            tokens = tokenize_line(line);
        } catch (const CommandError &error) {
            cout << "ERR " << status_text(error.code) << '\n';
            continue;
        }
        if (tokens.blank) continue;
        if (tokens.command == "EXIT" || tokens.command == "QUIT") {
            if (!tokens.raw.empty()) {
                cout << "ERR ARG\n";
                continue;
            }
            break;
        }
        vector<string> lines;
        try {
            lines = handle_command(engine, tokens);
        } catch (const CommandError &error) {
            cout << "ERR " << status_text(error.code) << '\n';
            continue;
        }
        for (const string &output : lines) cout << output << '\n';
    }
    return 0;
}
