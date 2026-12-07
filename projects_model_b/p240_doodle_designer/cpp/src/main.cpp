#include "common.hpp"

using namespace std;
using namespace engine;

struct CommandResult {
    vector<string> lines;
    bool stop = false;
};

static string read_id(const map<string, string> &fields) {
    const string value = text_field(fields, "id");
    if (!valid_id(value)) throw EngineError("ARG");
    return value;
}

static CommandResult dispatch(OperationEngine &engine, Journal &journal, Registry &registry,
                              const ParsedLine &parsed) {
    const string &command = parsed.command;
    const map<string, string> &fields = parsed.fields;
    CommandResult result;
    if (command == "EXIT" || command == "QUIT") {
        if (!fields.empty()) throw EngineError("SYNTAX");
        result.stop = true;
        return result;
    }
    if (command == "CREATE") {
        require_fields(fields, {"id", "w", "h"});
        reject_extra(fields, {"id", "w", "h"});
        result.lines.push_back(engine.create(read_id(fields), int_field(fields, "w", 1, MAX_DIM),
                                             int_field(fields, "h", 1, MAX_DIM)));
    } else if (command == "STROKE") {
        require_fields(fields, {"id", "x", "y", "size", "opacity"});
        reject_extra(fields, {"id", "x", "y", "size", "opacity"});
        result.lines.push_back(engine.stroke(read_id(fields), int_field(fields, "x", 0, 255),
                                             int_field(fields, "y", 0, 255),
                                             int_field(fields, "size", 1, 31),
                                             int_field(fields, "opacity", 0, 100)));
    } else if (command == "ERASE") {
        require_fields(fields, {"id", "x", "y", "size"});
        reject_extra(fields, {"id", "x", "y", "size"});
        result.lines.push_back(engine.erase(read_id(fields), int_field(fields, "x", 0, 255),
                                            int_field(fields, "y", 0, 255),
                                            int_field(fields, "size", 1, 31)));
    } else if (command == "REORDER") {
        require_fields(fields, {"id", "z"});
        reject_extra(fields, {"id", "z"});
        result.lines.push_back(engine.reorder(read_id(fields), int_field(fields, "z", 0, MAX_Z)));
    } else if (command == "FILTER") {
        reject_extra(fields, {"id", "min", "max", "z", "sort", "order", "limit"});
        FilterOptions options;
        if (fields.count("min")) options.minimum = int_field(fields, "min", 0, 1000000000);
        if (fields.count("max")) options.maximum = int_field(fields, "max", 0, 1000000000);
        if (fields.count("z")) {
            options.has_z = true;
            options.z = int_field(fields, "z", 0, MAX_Z);
        }
        if (fields.count("id")) {
            options.has_id = true;
            options.layer_id = read_id(fields);
        }
        if (fields.count("sort")) options.sort_key = fields.at("sort");
        if (options.sort_key != "id" && options.sort_key != "z" && options.sort_key != "coverage") {
            throw EngineError("ARG");
        }
        if (fields.count("order")) {
            const string &order = fields.at("order");
            if (order != "asc" && order != "desc") throw EngineError("ARG");
            options.descending = order == "desc";
        }
        if (fields.count("limit")) options.limit = int_field(fields, "limit", 1, 50);
        const vector<Layer> rows = filter_layers(registry, options);
        if (rows.empty()) {
            result.lines.push_back("EMPTY");
        } else {
            for (const Layer &layer : rows) {
                result.lines.push_back("MATCH id=" + layer.layer_id + " coverage="
                                       + to_string(layer.coverage) + " z=" + to_string(layer.z));
            }
        }
    } else if (command == "REPORT") {
        reject_extra(fields, {"top"});
        i64 top_count = fields.count("top") ? int_field(fields, "top", 1, 10) : 3;
        MetricsCalculator calculator(registry);
        result.lines = calculator.render(top_count);
    } else if (command == "ROLLBACK") {
        require_fields(fields, {"steps"});
        reject_extra(fields, {"steps"});
        const i64 replayed = journal.rollback(registry, int_field(fields, "steps", 1, 64));
        if (replayed < 0) throw EngineError("EMPTY");
        result.lines.push_back("OK ROLLBACK steps=" + to_string(replayed) + " layers="
                               + to_string(registry.count()));
    } else {
        throw EngineError("SYNTAX");
    }
    return result;
}

int main() {
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        try {
            ParsedLine parsed;
            if (!parse_line(line, parsed)) continue;
            CommandResult result = dispatch(engine, journal, registry, parsed);
            for (const string &output : result.lines) cout << output << '\n';
            if (result.stop) break;
        } catch (const EngineError &error) {
            cout << "ERR " << error.code << '\n';
        }
    }
    return 0;
}
