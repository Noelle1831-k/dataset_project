#include "common.hpp"

#include <cctype>
#include <exception>

using namespace std;
using namespace engine;

namespace {

bool handle_line(Registry& registry, Journal& journal, const string& line,
                 vector<string>& output) {
    vector<string> tokens = tokenize(line);
    if (tokens.empty()) {
        return false;
    }
    string command = tokens[0];
    transform(command.begin(), command.end(), command.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "EXIT" || command == "QUIT") {
        return true;
    }
    try {
        if (command == "REGISTER") {
            output = apply_register(registry, journal, args);
        } else if (command == "MOBILIZE") {
            output = apply_mobilize(registry, journal, args);
        } else if (command == "ENGAGE") {
            output = apply_engage(registry, journal, args);
        } else if (command == "ROLLBACK") {
            if (!args.empty()) {
                fail("SYNTAX");
            }
            i64 depth = 0;
            if (!journal.rollback(registry, depth)) {
                fail("EMPTY_JOURNAL", Status::Empty);
            }
            output = {"OK ROLLBACK " + to_string(depth)};
        } else if (command == "FILTER") {
            Criteria criteria = build_criteria(args);
            vector<Unit> rows = filter_units(registry, criteria);
            if (rows.empty()) {
                output = {"NONE"};
            } else {
                for (const Unit& unit : rows) {
                    output.push_back(render_unit(unit));
                }
            }
        } else if (command == "LEADERBOARD") {
            if (args.size() != 1) {
                fail("SYNTAX");
            }
            i64 count = decode_uint(args[0], 1, 100);
            vector<Unit> rows = top_units(registry, count);
            if (rows.empty()) {
                output = {"NONE"};
            } else {
                i64 index = 1;
                for (const Unit& unit : rows) {
                    output.push_back(render_rank(index, unit));
                    index += 1;
                }
            }
        } else if (command == "STATS") {
            if (!args.empty()) {
                fail("SYNTAX");
            }
            output = {render_stats(compute_stats(registry))};
        } else {
            output = {"ERR UNKNOWN_COMMAND"};
        }
    } catch (const ProtocolError& err) {
        output = {"ERR " + err.code};
    } catch (const exception&) {
        output = {"ERR SYNTAX"};
    }
    return false;
}

}  // namespace

int main(void) {
    Registry registry;
    Journal journal;
    string line;
    bool stop = false;
    while (!stop && getline(cin, line)) {
        vector<string> output;
        stop = handle_line(registry, journal, line, output);
        for (const string& row : output) {
            cout << row << "\n";
        }
    }
    return 0;
}
