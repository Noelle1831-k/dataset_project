#include "common.hpp"

#include <iostream>

using namespace std;
using namespace engine;

namespace {
vector<string> handle_due(const Parsed& parsed, const OperationEngine& engine,
                          const Registry& registry) {
    vector<string> lines;
    if (parsed.args.count("id") > 0) {
        vector<string> values = require_keys(parsed, {"id"});
        const string id = decode_text(values[0], 1, 16);
        const Vehicle* vehicle = registry.find(id);
        if (vehicle == nullptr) {
            throw EngineError(Status::NotFound);
        }
        const DueState state = operation_due(engine, *vehicle);
        lines.push_back(
            "DUE id=" + vehicle->id + " remaining=" + to_string(state.remaining) +
            " status=" + state.status + " due=" + to_string(vehicle->due) +
            " mileage=" + to_string(vehicle->mileage) +
            " interval=" + to_string(vehicle->interval) +
            " services=" + to_string(vehicle->services) +
            " cost=" + to_string(vehicle->cost));
        return lines;
    }
    allow_keys(parsed, {});
    int overdue = 0;
    int soon = 0;
    int ok = 0;
    const vector<const Vehicle*> ordered =
        sorted_by_due(registry.const_values(), engine);
    for (const Vehicle* vehicle : ordered) {
        const DueState state = operation_due(engine, *vehicle);
        if (state.status == "OVERDUE") {
            overdue += 1;
        } else if (state.status == "SOON") {
            soon += 1;
        } else {
            ok += 1;
        }
        lines.push_back(
            "DUE id=" + vehicle->id + " remaining=" + to_string(state.remaining) +
            " status=" + state.status + " due=" + to_string(vehicle->due) +
            " mileage=" + to_string(vehicle->mileage) +
            " interval=" + to_string(vehicle->interval) +
            " services=" + to_string(vehicle->services) +
            " cost=" + to_string(vehicle->cost));
    }
    const int total = overdue + soon + ok;
    lines.push_back("DUE_SUMMARY total=" + to_string(total) +
                    " overdue=" + to_string(overdue) +
                    " soon=" + to_string(soon) + " ok=" + to_string(ok));
    return lines;
}

vector<string> handle_history(const Parsed& parsed, const Registry& registry) {
    vector<string> values = require_keys(parsed, {"id"});
    const string id = decode_text(values[0], 1, 16);
    const Vehicle* vehicle = registry.find(id);
    if (vehicle == nullptr) {
        throw EngineError(Status::NotFound);
    }
    vector<string> lines;
    for (const ServiceRecord* record : history_records(*vehicle)) {
        lines.push_back("HISTORY id=" + vehicle->id +
                        " seq=" + to_string(record->seq) +
                        " type=" + record->kind + " km=" + to_string(record->km) +
                        " cost=" + to_string(record->cost));
    }
    lines.push_back("HISTORY_END id=" + vehicle->id +
                    " records=" + to_string(vehicle->services) +
                    " cost=" + to_string(vehicle->cost));
    return lines;
}

vector<string> handle_report(const Parsed& parsed, const Registry& registry) {
    allow_keys(parsed, {"year_min", "year_max", "type", "limit"});
    const i64 year_min = optional_int(parsed, "year_min", YEAR_MIN, YEAR_MAX, YEAR_MIN);
    const i64 year_max = optional_int(parsed, "year_max", YEAR_MIN, YEAR_MAX, YEAR_MAX);
    if (year_min > year_max) {
        throw EngineError(Status::Range);
    }
    string kind = "";
    if (parsed.args.count("type") > 0) {
        kind = normalize_type(parsed.args.at("type"));
    }
    const i64 limit = optional_int(parsed, "limit", 1, 10, 3);
    vector<const Vehicle*> selected = select_report_vehicles(
        registry.const_values(), static_cast<int>(year_min), static_cast<int>(year_max), kind);
    MetricsCalculator calculator(collect_costs(selected, kind));
    vector<string> lines;
    lines.push_back(render_summary(calculator.summary(static_cast<int>(selected.size()))));
    for (const RankRow& row : rank_leaderboard(selected, kind, static_cast<int>(limit))) {
        lines.push_back(render_rank(static_cast<int>(lines.size()), row));
    }
    return lines;
}

vector<string> handle_rollback(const Parsed& parsed, Journal& journal, Registry& registry) {
    vector<string> values = require_keys(parsed, {"steps"});
    const i64 steps = decode_int(values[0], 1, 100);
    const int reverted = journal.rollback(static_cast<int>(steps), registry);
    return {"OK ROLLBACK steps=" + to_string(steps) + " reverted=" +
            to_string(reverted) + " depth=" + to_string(journal.depth())};
}

bool dispatch(const string& command, const Parsed& parsed, OperationEngine& engine,
              Journal& journal, Registry& registry) {
    if (command == "EXIT" || command == "QUIT") {
        allow_keys(parsed, {});
        return true;
    }
    vector<string> lines;
    if (command == "REGISTER") {
        lines = {operation_register(engine, parsed)};
    } else if (command == "SERVICE") {
        lines = {operation_service(engine, parsed)};
    } else if (command == "DUE") {
        lines = handle_due(parsed, engine, registry);
    } else if (command == "HISTORY") {
        lines = handle_history(parsed, registry);
    } else if (command == "REPORT") {
        lines = handle_report(parsed, registry);
    } else if (command == "ROLLBACK") {
        lines = handle_rollback(parsed, journal, registry);
    } else {
        throw EngineError(Status::Syntax);
    }
    for (const string& line : lines) {
        cout << line << '\n';
    }
    return false;
}
}  // namespace

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        try {
            Parsed parsed;
            if (!parse_line(line, parsed)) {
                continue;
            }
            if (dispatch(parsed.command, parsed, engine, journal, registry)) {
                return 0;
            }
        } catch (const EngineError& error) {
            cout << "ERR " << status_code(error.code()) << '\n';
        } catch (const exception&) {
            cout << "ERR VALUE\n";
        }
    }
    return 0;
}
