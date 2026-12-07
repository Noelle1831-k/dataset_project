#include "common.hpp"

using namespace std;
using namespace engine;

static vector<string> dispatch_report(const vector<string> &args, Registry &registry) {
    if (args.empty()) {
        throw CommandError("SYNTAX");
    }
    string mode = args[0];
    for (char &ch : mode) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    if (mode == "FILTER") {
        if (args.size() != 4) {
            throw CommandError("SYNTAX");
        }
        string scope = decode_scope(args[1]);
        i64 minimum = decode_amount(args[2]);
        i64 maximum = decode_amount(args[3]);
        if (minimum > maximum) {
            throw CommandError("ARG");
        }
        return render_filter(filter_items(registry.active_items(), scope, minimum, maximum));
    }
    if (mode == "STATS") {
        if (args.size() != 2) {
            throw CommandError("SYNTAX");
        }
        string scope = decode_scope(args[1]);
        vector<Expense> selected;
        for (const Expense &item : registry.active_items()) {
            if (scope == "*" || item.category == scope) {
                selected.push_back(item);
            }
        }
        i64 limit = scope == "*" ? UNSET_BUDGET : registry.budget_for(scope);
        return {render_stats(scope, selected, limit)};
    }
    if (mode == "TOP") {
        if (args.size() != 2) {
            throw CommandError("SYNTAX");
        }
        return render_top(ranked_categories(registry.active_items(), decode_top(args[1])));
    }
    if (mode == "CATEGORIES") {
        if (args.size() != 1) {
            throw CommandError("SYNTAX");
        }
        return render_categories(registry);
    }
    throw CommandError("SYNTAX");
}

static vector<string> dispatch(const Parsed &parsed, OperationEngine &engine,
                               Registry &registry, bool &stop) {
    const string &command = parsed.command;
    const vector<string> &args = parsed.args;
    if (command == "EXIT" || command == "QUIT") {
        expect_arity(args, 0, 0);
        stop = true;
        return {};
    }
    if (command == "REGISTER") {
        expect_arity(args, 3, 3);
        return {engine.register_expense(decode_id(args[0]), decode_category(args[1]),
                                        decode_amount(args[2]))};
    }
    if (command == "UPDATE") {
        expect_arity(args, 2, 3);
        bool change = args.size() == 3;
        string category = change ? decode_category(args[2]) : "";
        return {engine.update_expense(decode_id(args[0]), decode_amount(args[1]), category, change)};
    }
    if (command == "REMOVE") {
        expect_arity(args, 1, 1);
        return {engine.remove_expense(decode_id(args[0]))};
    }
    if (command == "BUDGET") {
        expect_arity(args, 2, 2);
        return {engine.set_budget(decode_category(args[0]), decode_amount(args[1]))};
    }
    if (command == "ROLLBACK") {
        expect_arity(args, 1, 1);
        return {engine.rollback(decode_steps(args[0]))};
    }
    if (command == "REPORT") {
        return dispatch_report(args, registry);
    }
    throw CommandError("SYNTAX");
}

int main(void) {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r") == string::npos) {
            continue;
        }
        try {
            Parsed parsed = parse_line(line);
            bool stop = false;
            vector<string> lines = dispatch(parsed, engine, registry, stop);
            for (const string &output : lines) {
                cout << output << '\n';
            }
            if (stop) {
                break;
            }
        } catch (const CommandError &error) {
            cout << "ERR " << error.code << '\n';
        } catch (const exception &) {
            cout << "ERR ARG\n";
        }
    }
    return 0;
}
