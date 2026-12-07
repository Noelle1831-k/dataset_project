#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool blank(const string &line) {
    return line.find_first_not_of(" \t\r\n") == string::npos;
}

vector<string> dispatch(OperationEngine &engine, const string &line, bool &stop) {
    vector<string> tokens = lex_split(line);
    string command = tokens[0];
    for (char &ch : command) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    if (command == "EXIT" || command == "QUIT") {
        stop = true;
        return {};
    }
    Fields fields;
    if (!lex_parse(tokens, fields)) return {"ERR BAD_SYNTAX"};
    return ops_route(engine, command, fields);
}
} // namespace

int main(void) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    OperationEngine engine;
    string line;
    bool stop = false;
    while (!stop && getline(cin, line)) {
        if (blank(line)) continue;
        vector<string> output = dispatch(engine, line, stop);
        for (const string &text : output) cout << text << '\n';
    }
    return 0;
}
