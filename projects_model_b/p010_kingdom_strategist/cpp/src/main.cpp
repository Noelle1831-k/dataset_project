#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

string handle_line(const string& raw, Registry& registry, OperationEngine& operations,
                   Journal& journal, bool& stop) {
    const ParseResult parsed = parse_line(raw);
    if (!parsed.accepted) {
        return "ERR " + parsed.error;
    }
    const string& command = parsed.command;
    const Args& args = parsed.args;
    if (command == "BLANK") {
        return "";
    }
    if (command == "EXIT" || command == "QUIT") {
        stop = true;
        return "";
    }
    if (command == "FOUND") {
        return operations.found(args);
    }
    if (command == "DEVELOP") {
        return operations.develop(args);
    }
    if (command == "RECRUIT") {
        return operations.recruit(args);
    }
    if (command == "MARCH") {
        return operations.march(args);
    }
    if (command == "STATUS") {
        if (!args.has("id")) {
            return "ERR SYNTAX";
        }
        Kingdom* kingdom = nullptr;
        if (registry.locate(args.get_or("id", ""), kingdom) != Status::Ok) {
            return "ERR NOTFOUND";
        }
        return format_status(*kingdom);
    }
    if (command == "REPORT") {
        const string sort_text = args.get_or("sort", "score");
        const auto sort = parse_sort(sort_text);
        if (!sort.has_value()) {
            return "ERR SORT";
        }
        i64 limit = 5;
        if (args.has("limit")) {
            const auto decoded = positive_arg(args, "limit", 50);
            if (!decoded.has_value()) {
                return "ERR SYNTAX";
            }
            limit = *decoded;
        }
        const vector<string> report = format_report(registry, *sort, limit);
        string rendered;
        for (const string& line : report) {
            rendered += line + "\n";
        }
        return rendered;
    }
    if (command == "ROLLBACK") {
        if (!args.has("steps")) {
            return "ERR SYNTAX";
        }
        const auto steps = positive_arg(args, "steps", 100);
        if (!steps.has_value()) {
            return "ERR SYNTAX";
        }
        Snapshot state;
        if (journal.undo(*steps, state) != Status::Ok) {
            return "ERR RANGE";
        }
        registry.restore(state);
        return "ROLLBACK steps=" + to_string(*steps) +
               " remaining=" + to_string(journal.count());
    }
    return "ERR UNKNOWN";
}

}  // namespace

int main() {
    Registry registry;
    Journal journal;
    OperationEngine operations(registry, journal);
    string line;
    bool stop = false;
    while (!stop && getline(cin, line)) {
        const string rendered = handle_line(line, registry, operations, journal, stop);
        if (!rendered.empty()) {
            if (rendered.back() == '\n') {
                cout << rendered;
            } else {
                cout << rendered << "\n";
            }
        }
    }
    return 0;
}
