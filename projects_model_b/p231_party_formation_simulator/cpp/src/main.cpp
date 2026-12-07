#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool blank_line(const string &line) {
    return line.find_first_not_of(" \t\r\n") == string::npos;
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    Engine engine;
    string line;
    while (getline(cin, line)) {
        if (blank_line(line)) {
            continue;
        }
        string command;
        string error;
        ArgMap args;
        if (!is_ok(lex_parse_line(line, command, args, error))) {
            cout << error << '\n';
            continue;
        }
        if (command == "EXIT" || command == "QUIT") {
            break;
        }
        vector<string> output;
        Status status = Status::Ok;
        try {
            if (command == "RANK") {
                status = ops_check_keys(args, {"top"}, {"top"}, error);
                if (is_ok(status)) {
                    i64 limit = 0;
                    status = lex_decode_int(args.at("top"), 1, 1000, limit,
                                            error);
                    if (is_ok(status)) {
                        vector<RankRow> rows;
                        status = srch_rank(engine.parties(), engine.registry(),
                                            limit, rows);
                        output = met_render_rank(rows);
                    }
                }
            } else {
                status = engine.apply(command, args, output, error);
            }
        } catch (const exception &) {
            status = fail(Status::BadArg, error, "ERR ARG");
        }
        if (!is_ok(status)) {
            cout << error << '\n';
            continue;
        }
        for (const string &text : output) {
            cout << text << '\n';
        }
    }
    return 0;
}
