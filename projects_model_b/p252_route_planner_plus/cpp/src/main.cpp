#include "common.hpp"

using namespace std;
using namespace engine;

static string upper_word(const string &word) {
    string result = word;
    transform(result.begin(), result.end(), result.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    return result;
}

pair<string, bool> engine::process_line(OperationEngine &engine,
                                        const string &line) {
    vector<string> tokens = tokenize(line);
    string command = upper_word(tokens.front());
    if (command == "EXIT" || command == "QUIT") {
        if (tokens.size() != 1) {
            throw CliError("SYNTAX");
        }
        return make_pair("BYE", true);
    }
    vector<string> tail(tokens.begin() + 1, tokens.end());
    Parsed parsed = partition(tail);
    if (command == "REGISTER") {
        return make_pair(engine.do_register(parsed), false);
    }
    if (command == "UPDATE") {
        return make_pair(engine.do_update(parsed), false);
    }
    if (command == "REMOVE") {
        return make_pair(engine.do_remove(parsed), false);
    }
    if (command == "INSPECT") {
        return make_pair(engine.do_inspect(parsed), false);
    }
    if (command == "PLAN") {
        return make_pair(engine.do_plan(parsed), false);
    }
    if (command == "ROLLBACK") {
        return make_pair(engine.do_rollback(parsed), false);
    }
    if (command == "REPORT") {
        return make_pair(engine.do_report(parsed), false);
    }
    throw CliError("UNKNOWN_CMD");
}

int engine::run_cli(istream &input, ostream &output) {
    RouteRegistry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(input, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) {
            continue;
        }
        try {
            pair<string, bool> result = process_line(engine, line);
            output << result.first << "\n";
            if (result.second) {
                break;
            }
        } catch (const CliError &error) {
            output << "ERR " << error.code << "\n";
        }
    }
    return 0;
}

int main(void) {
    return run_cli(cin, cout);
}
