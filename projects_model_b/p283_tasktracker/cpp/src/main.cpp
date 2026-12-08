#include "common.hpp"

using namespace std;
using namespace engine;

static void emit(Status status, const string &text) {
    if (status == Status::Ok) {
        cout << text << "\n";
    } else {
        cout << "ERR " << status_code(status) << "\n";
    }
}

static void parse_number_error(Status status) {
    cout << "ERR " << status_code(status) << "\n";
}

int main() {
    Registry registry;
    Journal journal;
    OperationEngine engine{&registry, &journal};
    string line;
    while (getline(cin, line)) {
        const vector<string> tokens = split_tokens(line);
        if (tokens.empty()) {
            continue;
        }
        const string command = tokens[0];
        if (command == "EXIT" || command == "QUIT") {
            break;
        }
        if (command == "REGISTER") {
            vector<string> words(tokens.begin() + 1, tokens.end());
            string text;
            emit(engine.register_task(words, text), text);
        } else if (command == "UPDATE") {
            if (tokens.size() < 3) {
                cout << "ERR SYNTAX\n";
            } else {
                vector<string> pairs(tokens.begin() + 2, tokens.end());
                string text;
                emit(engine.update_task(tokens[1], pairs, text), text);
            }
        } else if (command == "REMOVE") {
            if (tokens.size() != 2) {
                cout << "ERR SYNTAX\n";
            } else {
                string text;
                emit(engine.remove_task(tokens[1], text), text);
            }
        } else if (command == "ROLLBACK") {
            if (tokens.size() != 2) {
                cout << "ERR SYNTAX\n";
            } else {
                i64 amount = 0;
                Status status = parse_uint(tokens[1], 1, 1000, amount);
                if (status != Status::Ok) {
                    parse_number_error(status);
                } else {
                    string text;
                    emit(engine.rollback(amount, text), text);
                }
            }
        } else if (command == "FILTER") {
            Filter filter;
            vector<string> pairs(tokens.begin() + 1, tokens.end());
            Status status = parse_filter(pairs, filter);
            if (status != Status::Ok) {
                parse_number_error(status);
            } else {
                vector<Task> selected = filter_tasks(registry.all_tasks(), filter);
                cout << "OK FILTER " << selected.size() << "\n";
                for (const Task &task : selected) {
                    cout << render_task(task) << "\n";
                }
            }
        } else if (command == "LEADERBOARD") {
            if (tokens.size() != 2) {
                cout << "ERR SYNTAX\n";
            } else {
                i64 limit = 0;
                Status status = parse_uint(tokens[1], 1, 100, limit);
                if (status != Status::Ok) {
                    parse_number_error(status);
                } else {
                    vector<Task> ranked = rank_tasks(registry.all_tasks(), limit);
                    cout << "OK RANK " << ranked.size() << "\n";
                    for (size_t i = 0; i < ranked.size(); ++i) {
                        cout << render_rank(static_cast<i64>(i + 1), ranked[i])
                             << "\n";
                    }
                }
            }
        } else if (command == "REPORT") {
            if (tokens.size() != 1) {
                cout << "ERR SYNTAX\n";
            } else {
                cout << render_report(registry.all_tasks()) << "\n";
            }
        } else {
            cout << "ERR UNKNOWN\n";
        }
    }
    return 0;
}
