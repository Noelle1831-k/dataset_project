#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string lower_word(const string &text) {
    string result = text;
    for (char &value : result) {
        value = static_cast<char>(tolower(value));
    }
    return result;
}

void handle_command(const vector<string> &tokens, Registry &registry, OperationEngine &operations) {
    string command = tokens[0];
    for (char &value : command) {
        value = static_cast<char>(toupper(value));
    }
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "REGISTER") {
        if (args.size() != 4) {
            throw CommandError{ErrorCode::Syntax};
        }
        Task task = dom_make_task(lex_id(args[0]), lex_title(args[1]),
                                  lex_integer(args[2], PRIORITY_MIN, PRIORITY_MAX),
                                  lex_integer(args[3], DURATION_MIN, DURATION_MAX));
        operations.register_task(task);
        cout << "OK REGISTERED " << task.id << '\n';
    } else if (command == "UPDATE") {
        if (args.size() != 3) {
            throw CommandError{ErrorCode::Syntax};
        }
        const string task_id = lex_id(args[0]);
        const string field = lower_word(args[1]);
        if (field == "title") {
            operations.update(task_id, field, lex_title(args[2]));
        } else if (field == "priority") {
            operations.update_number(task_id, field, lex_integer(args[2], PRIORITY_MIN, PRIORITY_MAX));
        } else if (field == "duration") {
            operations.update_number(task_id, field, lex_integer(args[2], DURATION_MIN, DURATION_MAX));
        } else if (field == "status") {
            operations.update(task_id, field, lex_status(args[2]));
        } else {
            throw CommandError{ErrorCode::Field};
        }
        cout << "OK UPDATED " << task_id << ' ' << field << '\n';
    } else if (command == "SCHEDULE") {
        if (args.size() != 2) {
            throw CommandError{ErrorCode::Syntax};
        }
        const string task_id = lex_id(args[0]);
        operations.schedule(task_id, lex_integer(args[1], 0, DAY_MINUTES - 1));
        const Task *task = registry.find(task_id);
        cout << "OK SCHEDULED " << task->id << ' ' << task->start << ' ' << dom_end(*task) << '\n';
    } else if (command == "REMOVE") {
        if (args.size() != 1) {
            throw CommandError{ErrorCode::Syntax};
        }
        const string task_id = lex_id(args[0]);
        operations.remove(task_id);
        cout << "OK REMOVED " << task_id << '\n';
    } else if (command == "ROLLBACK") {
        if (args.size() != 1) {
            throw CommandError{ErrorCode::Syntax};
        }
        i64 count = lex_integer(args[0], 1, 100);
        operations.rollback(count);
        cout << "OK ROLLED_BACK " << count << '\n';
    } else if (command == "INSPECT") {
        if (args.size() != 1) {
            throw CommandError{ErrorCode::Syntax};
        }
        const Task *task = registry.find(lex_id(args[0]));
        if (task == nullptr) {
            throw CommandError{ErrorCode::NotFound};
        }
        cout << dom_render(*task) << '\n';
    } else if (command == "FILTER") {
        FilterSpec spec = lex_filter(args);
        for (const string &line : srch_filter(registry.all(), spec)) {
            cout << line << '\n';
        }
    } else if (command == "LEADERBOARD") {
        if (args.size() != 1) {
            throw CommandError{ErrorCode::Syntax};
        }
        i64 count = lex_integer(args[0], 1, 50);
        for (const string &line : srch_leaderboard(registry.all(), count)) {
            cout << line << '\n';
        }
    } else if (command == "REPORT") {
        if (!args.empty()) {
            throw CommandError{ErrorCode::Syntax};
        }
        cout << met_report(registry.all()) << '\n';
    } else {
        throw CommandError{ErrorCode::UnknownCommand};
    }
}

}  // namespace

int engine::main_loop() {
    Registry registry;
    Journal journal;
    OperationEngine operations(registry, journal);
    string line;
    while (getline(cin, line)) {
        const vector<string> tokens = lex_tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string command = tokens[0];
        for (char &value : command) {
            value = static_cast<char>(toupper(value));
        }
        if (command == "EXIT" || command == "QUIT") {
            return 0;
        }
        try {
            handle_command(tokens, registry, operations);
        } catch (const CommandError &error) {
            cout << "ERR " << dom_error_name(error.code) << '\n';
        } catch (const exception &) {
            cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}

int main() {
    try {
        return engine::main_loop();
    } catch (const exception &) {
        std::cout << "ERR INTERNAL\n";
        return 0;
    }
}
