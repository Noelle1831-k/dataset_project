#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
string code_for(Status status) {
    switch (status) {
        case Status::BadArg: return "ARG";
        case Status::Syntax: return "SYNTAX";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Duplicate: return "DUP_ID";
        case Status::Unknown: return "CMD";
        default: return "ARG";
    }
}

bool blank_line(const std::string& line) {
    return all_of(line.begin(), line.end(), [](unsigned char ch) {
        return isspace(ch) != 0;
    });
}
}  // namespace

int main() {
    Engine engine;
    string raw;
    while (getline(cin, raw)) {
        if (blank_line(raw)) continue;
        try {
            ParsedLine line = lex_parse_line(raw);
            if (line.command == "EXIT" || line.command == "QUIT") break;
            vector<string> output;
            engine.execute(line, output);
            for (const string& row : output) cout << row << '\n';
        } catch (const CliError& error) {
            cout << "ERR " << code_for(error.code) << '\n';
        } catch (const std::exception&) {
            cout << "ERR ARG\n";
        }
    }
    return 0;
}
