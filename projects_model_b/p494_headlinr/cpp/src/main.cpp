#include "common.hpp"
using namespace std;
using namespace engine;

static bool has_only(const FieldMap& fields, initializer_list<const char*> names) {
    for (const auto& field : fields) {
        bool found = false;
        for (const char* name : names) found = found || field.first == name;
        if (!found) return false;
    }
    return true;
}

static vector<string> dispatch(const Parsed& parsed, Operations& operations, bool& stop) {
    const string& command = parsed.command;
    const FieldMap& fields = parsed.fields;
    if (command == "EXIT" || command == "QUIT") {
        if (!fields.empty()) return {"ERR ARGS"};
        stop = true;
        return {};
    }
    if (command == "PUBLISH") return operations.publish(fields);
    if (command == "REVISE") return operations.revise(fields);
    if (command == "RETRACT") return operations.retract(fields);
    if (command == "PREF") return operations.set_preference(fields);
    if (command == "HEADLINES") {
        if (!has_only(fields, {"topic", "source", "limit"})) return {"ERR ARGS"};
        string topic = fields.count("topic") != 0 ? fields.at("topic") : "*";
        string source = fields.count("source") != 0 ? fields.at("source") : "*";
        if ((topic != "*" && !is_slug(topic)) || (source != "*" && !is_slug(source))) {
            return {"ERR VALUE"};
        }
        i64 limit_value = 0;
        if (!parse_i64(fields.count("limit") != 0 ? fields.at("limit") : "10", 1, 100, limit_value)) {
            return {"ERR VALUE"};
        }
        return render_feed(*operations.registry, operations.preferences, topic, source,
                           static_cast<int>(limit_value));
    }
    if (command == "ROLLBACK") {
        if (!has_only(fields, {"steps"})) return {"ERR ARGS"};
        i64 steps = 0;
        if (!parse_i64(fields.count("steps") != 0 ? fields.at("steps") : "1", 1, 1000, steps)) {
            return {"ERR VALUE"};
        }
        int applied = operations.journal->rollback(static_cast<int>(steps), *operations.registry,
                                                   operations.preferences);
        return {"OK ROLLBACK applied=" + to_string(applied)};
    }
    if (command == "REPORT") {
        if (!fields.empty()) return {"ERR ARGS"};
        return render_report(*operations.registry, operations.preferences);
    }
    return {"ERR UNKNOWN"};
}

int main() {
    Registry registry;
    Journal journal;
    Operations operations;
    operations.registry = &registry;
    operations.journal = &journal;
    string line;
    bool stop = false;
    while (!stop && getline(cin, line)) {
        Parsed parsed = parse_line(line);
        if (parsed.status == Status::Empty) continue;
        vector<string> lines;
        if (parsed.status == Status::BadArg) {
            lines = {"ERR SYNTAX"};
        } else {
            lines = dispatch(parsed, operations, stop);
        }
        for (const string& output : lines) cout << output << '\n';
    }
    return 0;
}
