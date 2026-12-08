#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

struct RouteResult {
    Lines lines;
    bool stop;
};

static Lines inspect_record(const Registry &registry, const Args &args) {
    require_keys(args, {"id"}, {"id"});
    const string error_id = decode_name(args.at("id"), 16);
    const Record *record = registry.get(error_id);
    if (record == nullptr) return {"ERR NOT_FOUND"};
    return format_record(*record, registry.tick());
}

static RouteResult route(const Parsed &parsed, Registry &registry, OperationEngine &engine) {
    const string &command = parsed.command;
    const Args &args = parsed.args;
    if (command == "EXIT" || command == "QUIT") {
        require_keys(args, {});
        return RouteResult{{}, true};
    }
    if (command == "REGISTER") return RouteResult{engine.register_error(args).lines, false};
    if (command == "UPDATE") return RouteResult{engine.update_error(args).lines, false};
    if (command == "RESOLVE") return RouteResult{engine.resolve_error(args).lines, false};
    if (command == "ROLLBACK") return RouteResult{engine.rollback(args).lines, false};
    if (command == "FILTER") return RouteResult{filter_records(registry, args), false};
    if (command == "LEADERBOARD") return RouteResult{leaderboard(registry, args), false};
    if (command == "REPORT") {
        require_keys(args, {});
        return RouteResult{format_report(compute_metrics(registry)), false};
    }
    if (command == "INSPECT") return RouteResult{inspect_record(registry, args), false};
    return RouteResult{{"ERR UNKNOWN"}, false};
}

int run_stream(istream &input, ostream &output) {
    Registry registry;
    JournalLog journal;
    OperationEngine operations(registry, journal);
    string line;
    while (getline(input, line)) {
        try {
            Parsed parsed;
            if (!tokenize_line(line, parsed)) continue;
            const RouteResult result = route(parsed, registry, operations);
            for (const string &text : result.lines) output << text << '\n';
            if (result.stop) break;
        } catch (const ProtocolError &error) {
            output << "ERR " << error.code << '\n';
        } catch (const exception &) {
            output << "ERR ARG\n";
        }
    }
    return 0;
}

}  // namespace engine

int main() {
    return engine::run_stream(cin, cout);
}
