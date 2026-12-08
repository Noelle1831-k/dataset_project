#include "common.hpp"

using namespace std;
using namespace engine;

static void print_lines(const vector<string> &lines) {
    for (const string &line : lines) {
        cout << line << '\n';
    }
}

static void execute_command(const string &command, const FieldSet &fields,
                            OperationEngine &operations, Registry &registry) {
    if (command == "REGISTER") {
        cout << operations.register_entity(fields).line << '\n';
    } else if (command == "UPDATE") {
        cout << operations.update(fields).line << '\n';
    } else if (command == "QUARANTINE") {
        cout << operations.quarantine(fields).line << '\n';
    } else if (command == "ROLLBACK") {
        cout << operations.rollback(fields).line << '\n';
    } else if (command == "FILTER") {
        FilterResult parsed = parse_filters(fields);
        if (!parsed.code.empty()) {
            cout << "ERR " << parsed.code << '\n';
            return;
        }
        print_lines(render_rows(select_entities(registry.all_entities(),
                                                parsed.spec)));
    } else {
        print_lines({format_report(evaluate_metrics(registry.all_entities()))});
    }
}

static FieldResult decode_fields(const string &command,
                                 const vector<string> &tokens) {
    if (command == "REGISTER") {
        return lex_parse_fields(tokens, {"id", "name", "kind", "risk"});
    }
    if (command == "UPDATE") {
        return lex_parse_fields(tokens, {"id", "risk", "status", "name"});
    }
    if (command == "QUARANTINE") {
        return lex_parse_fields(tokens, {"id"});
    }
    if (command == "ROLLBACK") {
        return lex_parse_fields(tokens, {"count"});
    }
    if (command == "FILTER") {
        return lex_parse_fields(tokens,
                                {"status", "kind", "min_risk", "max_risk",
                                 "sort", "order", "limit"});
    }
    return lex_parse_fields(tokens, {});
}

int main() {
    const set<string> commands = {"REGISTER", "UPDATE", "QUARANTINE",
                                  "ROLLBACK", "FILTER", "REPORT", "EXIT",
                                  "QUIT"};
    Registry registry;
    JournalLog journal;
    OperationEngine operations(registry, journal);
    string raw;
    while (getline(cin, raw)) {
        if (raw.find_first_not_of(" \t\r\n") == string::npos) {
            continue;
        }
        LexResult lexed = lex_split_line(raw);
        if (!lexed.code.empty()) {
            cout << "ERR " << lexed.code << '\n';
            continue;
        }
        string command = lexed.tokens[0];
        if (commands.find(command) == commands.end()) {
            cout << "ERR UNKNOWN_COMMAND" << '\n';
            continue;
        }
        vector<string> tail(lexed.tokens.begin() + 1, lexed.tokens.end());
        FieldResult decoded = decode_fields(command, tail);
        if (!decoded.code.empty()) {
            cout << "ERR " << decoded.code << '\n';
            continue;
        }
        if (command == "EXIT" || command == "QUIT") {
            break;
        }
        execute_command(command, decoded.fields, operations, registry);
    }
    return 0;
}
