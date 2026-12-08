#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const char *status_code(Status status) {
    switch (status) {
    case Status::Syntax:
        return "SYNTAX";
    case Status::BadArg:
        return "ARG";
    case Status::NotFound:
        return "NOT_FOUND";
    case Status::Empty:
        return "EMPTY";
    case Status::Exists:
        return "EXISTS";
    case Status::Range:
        return "RANGE";
    case Status::Unknown:
        return "UNKNOWN";
    case Status::Ok:
        return "OK";
    }
    return "ERROR";
}

bool is_stop(const string &verb) { return verb == "EXIT" || verb == "QUIT" || verb == "EOF"; }

bool is_known(const string &verb) {
    const vector<string> &verbs = ops_verbs();
    return find(verbs.begin(), verbs.end(), verb) != verbs.end();
}

} // namespace

int main() {
    ios::sync_with_stdio(false);
    OperationEngine engine;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = lex_split(line);
        if (tokens.empty()) {
            continue;
        }
        string verb;
        if (!lex_verb(tokens, verb)) {
            cout << "ERR SYNTAX" << '\n';
            continue;
        }
        if (is_stop(verb)) {
            break;
        }
        if (!is_known(verb)) {
            cout << "ERR UNKNOWN" << '\n';
            continue;
        }
        vector<string> rest(tokens.begin() + 1, tokens.end());
        map<string, string> fields;
        if (!lex_pairs(rest, fields)) {
            cout << "ERR SYNTAX" << '\n';
            continue;
        }
        Outcome result = engine.dispatch(verb, fields);
        if (result.status == Status::Ok) {
            for (size_t index = 0; index < result.lines.size(); ++index) {
                cout << result.lines[index] << '\n';
            }
        } else {
            cout << "ERR " << status_code(result.status) << '\n';
        }
    }
    return 0;
}
