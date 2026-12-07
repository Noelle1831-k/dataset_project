#include "common.hpp"

#include <cctype>
#include <iostream>

using namespace std;
using namespace engine;

namespace {

void push_error(vector<string> &output, const string &code) {
    output.push_back("ERR " + code);
}

bool all_identifier(const ParsedLine &line, size_t first, size_t count, size_t max_len) {
    for (size_t index = first; index < first + count; ++index) {
        if (!valid_identifier(line.tokens[index], max_len)) {
            return false;
        }
    }
    return true;
}

bool handle(OperationEngine &engine, const ParsedLine &line, vector<string> &output) {
    const string &command = line.command;
    if (command == "EXIT" || command == "QUIT" || command == "EOF") {
        if (expect_args(line, 0)) {
            return false;
        }
        push_error(output, "SYNTAX");
        return true;
    }
    if (command == "REGISTER") {
        if (!expect_args(line, 4)) {
            push_error(output, "SYNTAX");
        } else if (!valid_identifier(line.tokens[1], 16) ||
                   !valid_identifier(line.tokens[2], 24)) {
            push_error(output, "ARG");
        } else {
            i64 severity = 0;
            i64 duration = 0;
            if (!bounded_int(line.tokens[3], 1, 10, severity) ||
                !bounded_int(line.tokens[4], 0, 3650, duration)) {
                push_error(output, "RANGE");
            } else {
                OpResult result = engine.register_condition(line.tokens[1], line.tokens[2],
                                                             severity, duration);
                output.insert(output.end(), result.lines.begin(), result.lines.end());
            }
        }
    } else if (command == "UPDATE") {
        if (!expect_args(line, 3)) {
            push_error(output, "SYNTAX");
        } else if (!valid_identifier(line.tokens[1], 16)) {
            push_error(output, "ARG");
        } else {
            i64 severity = 0;
            i64 duration = 0;
            if (!bounded_int(line.tokens[2], 1, 10, severity) ||
                !bounded_int(line.tokens[3], 0, 3650, duration)) {
                push_error(output, "RANGE");
            } else {
                OpResult result = engine.update_condition(line.tokens[1], severity, duration);
                output.insert(output.end(), result.lines.begin(), result.lines.end());
            }
        }
    } else if (command == "LOG") {
        if (!expect_args(line, 4)) {
            push_error(output, "SYNTAX");
        } else if (!all_identifier(line, 1, 2, 16)) {
            push_error(output, "ARG");
        } else {
            i64 severity = 0;
            i64 minutes = 0;
            if (!bounded_int(line.tokens[3], 1, 10, severity) ||
                !bounded_int(line.tokens[4], 0, 1440, minutes)) {
                push_error(output, "RANGE");
            } else {
                OpResult result = engine.log_symptom(line.tokens[1], line.tokens[2], severity,
                                                      minutes);
                output.insert(output.end(), result.lines.begin(), result.lines.end());
            }
        }
    } else if (command == "REMOVE") {
        if (!expect_args(line, 1)) {
            push_error(output, "SYNTAX");
        } else if (!valid_identifier(line.tokens[1], 16)) {
            push_error(output, "ARG");
        } else {
            OpResult result = engine.remove_condition(line.tokens[1]);
            output.insert(output.end(), result.lines.begin(), result.lines.end());
        }
    } else if (command == "ROLLBACK") {
        if (!expect_args(line, 1)) {
            push_error(output, "SYNTAX");
        } else {
            i64 steps = 0;
            if (!bounded_int(line.tokens[1], 1, kMaxJournal, steps)) {
                push_error(output, "ARG");
            } else {
                OpResult result = engine.rollback(static_cast<int>(steps));
                output.insert(output.end(), result.lines.begin(), result.lines.end());
            }
        }
    } else if (command == "FILTER") {
        if (!expect_args(line, 2)) {
            push_error(output, "SYNTAX");
        } else {
            i64 min_severity = 0;
            i64 min_duration = 0;
            if (!bounded_int(line.tokens[1], 0, 10, min_severity) ||
                !bounded_int(line.tokens[2], 0, 3650, min_duration)) {
                push_error(output, "ARG");
            } else {
                vector<string> lines = render_filter(engine.registry().all_records(),
                                                     min_severity, min_duration);
                output.insert(output.end(), lines.begin(), lines.end());
            }
        }
    } else if (command == "REPORT") {
        if (!expect_args(line, 1)) {
            push_error(output, "SYNTAX");
        } else {
            string argument = line.tokens[1];
            for (char &ch : argument) {
                ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
            }
            if (argument == "ALL") {
                vector<string> lines = report_all(engine.registry());
                output.insert(output.end(), lines.begin(), lines.end());
            } else if (!valid_identifier(line.tokens[1], 16)) {
                push_error(output, "ARG");
            } else {
                const Condition *record = engine.registry().find(line.tokens[1]);
                if (record == nullptr) {
                    push_error(output, "NOT_FOUND");
                } else {
                    vector<string> lines = report_condition(*record);
                    output.insert(output.end(), lines.begin(), lines.end());
                }
            }
        }
    } else {
        push_error(output, "UNKNOWN_COMMAND");
    }
    return true;
}

}  // namespace

int main(void) {
    ios::sync_with_stdio(false);
    OperationEngine engine;
    vector<string> output;
    string raw;
    while (getline(cin, raw)) {
        ParsedLine line = tokenize_line(raw);
        if (line.empty()) {
            continue;
        }
        if (!handle(engine, line, output)) {
            break;
        }
    }
    for (const string &line : output) {
        cout << line << '\n';
    }
    return 0;
}
