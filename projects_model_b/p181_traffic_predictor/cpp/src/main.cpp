#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

vector<string> bad(const string& code) {
    return {"ERR " + code};
}

vector<string> route(OperationEngine& engine, const string& command,
                     const vector<string>& args) {
    if (command == "REGISTER") {
        OpResult result = engine.register_segment(args);
        if (!result.ok) {
            return bad(result.code);
        }
        return {"OK REGISTER id=" + result.id + " corridor=" + result.corridor};
    }
    if (command == "UPDATE") {
        OpResult result = engine.update_segment(args);
        if (!result.ok) {
            return bad(result.code);
        }
        return {"OK UPDATE id=" + result.id + " field=" + result.field
                + " value=" + result.value_text};
    }
    if (command == "PREDICT") {
        if (args.size() != 2) {
            return bad("BAD_ARITY");
        }
        if (!is_token(args[0])) {
            return bad("BAD_ID");
        }
        IntResult hour = parse_bounded(args[1], 0, 23);
        if (!hour.ok) {
            return bad(hour.error);
        }
        OpResult result = engine.forecast(args[0], hour.value);
        if (!result.ok) {
            return bad(result.code);
        }
        const Forecast& forecast = result.forecast;
        return {"PREDICT id=" + result.segment.sid
                + " hour=" + std::to_string(hour.value)
                + " speed_kph=" + std::to_string(forecast.speed)
                + " travel_sec=" + std::to_string(forecast.travel)
                + " delay_sec=" + std::to_string(forecast.delay)
                + " demand_vph=" + std::to_string(forecast.demand)
                + " level=" + forecast.level
                + " alert=" + std::to_string(forecast.alert)};
    }
    if (command == "FILTER") {
        if (args.size() != 3) {
            return bad("BAD_ARITY");
        }
        if (!is_token(args[0])) {
            return bad("BAD_ID");
        }
        IntResult hour = parse_bounded(args[1], 0, 23);
        if (!hour.ok) {
            return bad(hour.error);
        }
        IntResult bound = parse_bounded(args[2], 0, 100000);
        if (!bound.ok) {
            return bad(bound.error);
        }
        vector<FilterRow> rows = filter_corridor(engine.registry, args[0],
                                                 hour.value, bound.value);
        return {format_filter(args[0], hour.value, bound.value, rows)};
    }
    if (command == "LEADERBOARD") {
        if (args.size() != 2) {
            return bad("BAD_ARITY");
        }
        IntResult hour = parse_bounded(args[0], 0, 23);
        if (!hour.ok) {
            return bad(hour.error);
        }
        IntResult limit = parse_bounded(args[1], 1, 50);
        if (!limit.ok) {
            return bad(limit.error);
        }
        Board board = leaderboard(engine.registry, hour.value, limit.value);
        return format_leaderboard(hour.value, limit.value, board);
    }
    if (command == "REPORT") {
        if (args.size() != 1) {
            return bad("BAD_ARITY");
        }
        IntResult hour = parse_bounded(args[0], 0, 23);
        if (!hour.ok) {
            return bad(hour.error);
        }
        ReportStats stats = evaluate_metrics(engine.registry, hour.value,
                                             engine.alerts);
        return {format_report(hour.value, stats)};
    }
    if (command == "ROLLBACK") {
        if (args.size() != 1) {
            return bad("BAD_ARITY");
        }
        IntResult steps = parse_bounded(args[0], 0, 1000);
        if (!steps.ok) {
            return bad(steps.error);
        }
        OpResult result = engine.rollback(steps.value);
        if (!result.ok) {
            return bad(result.code);
        }
        return {"ROLLBACK requested=" + std::to_string(result.requested)
                + " restored=" + std::to_string(result.restored)};
    }
    return bad("UNKNOWN_COMMAND");
}

}  // namespace

int main() {
    OperationEngine engine;
    string raw;
    while (std::getline(std::cin, raw)) {
        LexedLine parsed = lex_line(raw);
        if (!parsed.present) {
            continue;
        }
        if (parsed.command == "EXIT" || parsed.command == "QUIT") {
            break;
        }
        vector<string> lines = route(engine, parsed.command, parsed.args);
        for (const string& line : lines) {
            std::cout << line << '\n';
        }
    }
    return 0;
}
