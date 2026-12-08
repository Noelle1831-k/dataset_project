#include "common.hpp"

using namespace std;
using namespace engine;

static bool dispatch(OperationEngine &engine, const string &line,
                     vector<string> &output) {
    ParsedLine parsed = parse_line(line);
    if (parsed.command == "EXIT" || parsed.command == "QUIT") {
        return true;
    }
    if (parsed.command == "REGISTER") {
        output = engine.register_snippet(parsed.args);
    } else if (parsed.command == "UPDATE") {
        output = engine.update_snippet(parsed.args);
    } else if (parsed.command == "REMOVE") {
        output = engine.remove_snippet(parsed.args);
    } else if (parsed.command == "ROLLBACK") {
        output = engine.rollback_snippet(parsed.args);
    } else if (parsed.command == "SEARCH") {
        output = engine.search_snippets(parsed.args);
    } else if (parsed.command == "REPORT") {
        output = engine.report_snippets(parsed.args);
    } else if (parsed.command == "INSPECT") {
        output = engine.inspect_snippet(parsed.args);
    } else {
        throw CommandError(Status::Syntax);
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    JournalLog journal;
    OperationEngine engine(&registry, &journal);
    string line;
    while (getline(cin, line)) {
        size_t begin = line.find_first_not_of(" \t\r\n");
        if (begin == string::npos) {
            continue;
        }
        size_t end = line.find_last_not_of(" \t\r\n");
        line = line.substr(begin, end - begin + 1);
        vector<string> output;
        bool stop = false;
        try {
            stop = dispatch(engine, line, output);
        } catch (const CommandError &error) {
            output.push_back("ERR " + string(status_text(error.status)));
        }
        for (const string &rendered : output) {
            cout << rendered << '\n';
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
