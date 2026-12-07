#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
struct CommandResult {
    vector<string> lines;
    bool stop = false;
};

CommandResult handle_filter(const map<string, string> &fields, Registry &registry) {
    if (fields.count("mode") != 0) {
        require_keys(fields, {"mode", "top"});
        string mode = decode_word(fields.at("mode"));
        if (mode != "leaderboard") {
            throw EngineError("ARG");
        }
        i64 top = decode_int(fields.at("top"), 0, 1000000, "ARG");
        return CommandResult{format_ranking(leaderboard(registry.all(), top)), false};
    }
    require_keys(fields, {"filter"}, {"min", "max", "order", "top"});
    string filter_name = decode_filter(fields.at("filter"));
    if (filter_name == "none") {
        throw EngineError("ARG");
    }
    i64 minimum = fields.count("min") != 0 ? decode_int(fields.at("min"), 0, 100, "ARG") : -1;
    i64 maximum = fields.count("max") != 0 ? decode_int(fields.at("max"), 0, 100, "ARG") : -1;
    if (minimum >= 0 && maximum >= 0 && minimum > maximum) {
        throw EngineError("RANGE");
    }
    string order = fields.count("order") != 0 ? decode_word(fields.at("order")) : "id";
    if (order != "id" && order != "score" && order != "intensity") {
        throw EngineError("ARG");
    }
    vector<Photo> chosen = select_photos(registry.all(), filter_name, minimum, maximum);
    chosen = order_photos(chosen, order);
    if (fields.count("top") != 0) {
        chosen = truncate(chosen, decode_int(fields.at("top"), 0, 1000000, "ARG"));
    }
    return CommandResult{format_results(chosen), false};
}

CommandResult dispatch(const string &command, const map<string, string> &fields,
                       Registry &registry, OperationEngine &engine, Journal &journal) {
    if (command == "LOAD") {
        return CommandResult{{engine.load(fields)}, false};
    }
    if (command == "APPLY") {
        return CommandResult{{engine.apply(fields)}, false};
    }
    if (command == "UPDATE") {
        return CommandResult{{engine.update(fields)}, false};
    }
    if (command == "ROLLBACK") {
        return CommandResult{{engine.rollback(fields)}, false};
    }
    if (command == "INSPECT") {
        return CommandResult{{engine.inspect(fields)}, false};
    }
    if (command == "FILTER") {
        return handle_filter(fields, registry);
    }
    if (command == "REPORT") {
        require_keys(fields, {});
        return CommandResult{{render_report(registry, journal)}, false};
    }
    if (command == "EXIT" || command == "QUIT") {
        require_keys(fields, {});
        return CommandResult{{"OK BYE"}, true};
    }
    throw EngineError("UNKNOWN_CMD");
}

int run_stream() {
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string raw;
    while (getline(cin, raw)) {
        if (is_blank(raw)) {
            continue;
        }
        try {
            ParsedLine parsed = parse_line(raw);
            CommandResult result = dispatch(parsed.command, parsed.fields, registry, engine, journal);
            for (const string &line : result.lines) {
                cout << line << '\n';
            }
            if (result.stop) {
                return 0;
            }
        } catch (const EngineError &error) {
            cout << "ERR " << error.code << '\n';
        } catch (const exception &) {
            cout << "ERR ARG\n";
        }
    }
    return 0;
}
}  // namespace

int main() {
    return run_stream();
}
