#include "common.hpp"

using namespace std;
using namespace engine;

bool OperationEngine::number(const Command& command, const string& key, i64 low, i64 high, i64& out) {
    auto found = command.params.find(key);
    if (found == command.params.end()) return false;
    i64 value = 0;
    if (!lex_parse_int(found->second, value) || value < low || value > high) return false;
    out = value;
    return true;
}

vector<string> OperationEngine::error(Status status) {
    return {string("ERR ") + lex_error_text(status)};
}

void OperationEngine::record_mutation(const string& event, const string& ident) {
    journal_.record(event, ident, registry_);
    registry_.bump_revision();
}

bool OperationEngine::execute(const string& line, vector<string>& lines, bool& stop) {
    stop = false;
    Command command = lex_parse(line);
    if (command.status == Status::Empty) return true;
    if (command.status == Status::Syntax) {
        lines = error(Status::Syntax);
        return true;
    }
    if (command.name == "EXIT" || command.name == "QUIT") {
        if (!command.params.empty()) {
            lines = error(Status::Syntax);
        } else {
            stop = true;
        }
        return true;
    }
    if (command.name == "REGISTER") lines = register_command(command);
    else if (command.name == "RUN") lines = run_command(command);
    else if (command.name == "RETIRE") lines = retire_command(command);
    else if (command.name == "FILTER") lines = filter_command(command);
    else if (command.name == "REPORT") lines = report_command(command);
    else if (command.name == "ROLLBACK") lines = rollback_command(command);
    else lines = error(Status::Unknown);
    return true;
}

vector<string> OperationEngine::register_command(const Command& command) {
    if (!lex_has_keys(command, {"id", "car", "speed", "grip"}, {})) return error(Status::Syntax);
    string ident;
    string car;
    i64 speed = 0;
    i64 grip = 0;
    if (!dom_normalize_id(command.params.at("id"), ident) ||
        !dom_normalize_car(command.params.at("car"), car) ||
        !number(command, "speed", 80, 400, speed) ||
        !number(command, "grip", 0, 100, grip)) {
        return error(Status::BadArg);
    }
    if (registry_.find(ident) != nullptr) return error(Status::Duplicate);
    record_mutation("REGISTER", ident);
    registry_.add(dom_make_racer(ident, car, speed, grip));
    return {"OK REGISTER id=" + ident};
}

vector<string> OperationEngine::run_command(const Command& command) {
    if (!lex_has_keys(command, {"id", "laps", "boost"}, {})) return error(Status::Syntax);
    string ident;
    i64 laps = 0;
    i64 boost = 0;
    if (!dom_normalize_id(command.params.at("id"), ident) ||
        !number(command, "laps", 1, 60, laps) ||
        !number(command, "boost", 0, 40, boost)) {
        return error(Status::BadArg);
    }
    Racer* racer = registry_.find(ident);
    if (racer == nullptr) return error(Status::NotFound);
    record_mutation("RUN", ident);
    i64 score = dom_score(racer->speed, racer->grip, boost, laps);
    i64 lap = dom_lap(racer->speed, racer->grip, boost);
    racer->runs += 1;
    racer->points += score;
    if (racer->best == 0 || lap < racer->best) racer->best = lap;
    ostringstream output;
    output << "OK RUN id=" << ident << " score=" << score << " lap=" << lap
           << " points=" << racer->points << " status=" << dom_status_for(racer->points);
    return {output.str()};
}

vector<string> OperationEngine::retire_command(const Command& command) {
    if (!lex_has_keys(command, {"id"}, {})) return error(Status::Syntax);
    string ident;
    if (!dom_normalize_id(command.params.at("id"), ident)) return error(Status::BadArg);
    if (registry_.find(ident) == nullptr) return error(Status::NotFound);
    record_mutation("RETIRE", ident);
    registry_.remove(ident);
    return {"OK RETIRE id=" + ident};
}

vector<string> OperationEngine::filter_command(const Command& command) {
    if (!lex_has_keys(command, {}, {"min_speed", "car", "top", "sort"})) {
        return error(Status::Syntax);
    }
    i64 min_speed = 0;
    if (command.params.count("min_speed") != 0 && !number(command, "min_speed", 0, 400, min_speed)) {
        return error(Status::BadArg);
    }
    optional<string> car;
    if (command.params.count("car") != 0) {
        string value;
        if (!dom_normalize_car(command.params.at("car"), value)) return error(Status::BadArg);
        car = value;
    }
    i64 top = 0;
    if (command.params.count("top") != 0 && !number(command, "top", 1, 100, top)) {
        return error(Status::BadArg);
    }
    string sort_key = command.params.count("sort") != 0 ? command.params.at("sort") : "points";
    if (sort_key != "points" && sort_key != "speed" && sort_key != "grip" &&
        sort_key != "id" && sort_key != "best") {
        return error(Status::BadArg);
    }
    auto rows = srch_apply_filter(registry_.all_racers(), min_speed, car, top, sort_key);
    vector<string> lines;
    for (const Racer& racer : rows) lines.push_back(met_render_row(racer));
    lines.push_back("END count=" + to_string(rows.size()));
    return lines;
}

vector<string> OperationEngine::report_command(const Command& command) {
    if (!lex_has_keys(command, {}, {})) return error(Status::Syntax);
    MetricsSummary summary = met_calculate(registry_.all_racers());
    return met_render_report(summary, registry_.total_runs(), registry_.total_points());
}

vector<string> OperationEngine::rollback_command(const Command& command) {
    if (!lex_has_keys(command, {}, {"steps"})) return error(Status::Syntax);
    i64 steps = 1;
    if (command.params.count("steps") != 0 && !number(command, "steps", 1, 100, steps)) {
        return error(Status::BadArg);
    }
    Snapshot restored;
    if (!journal_.rollback(static_cast<int>(steps), restored)) return error(Status::NoHistory);
    registry_.restore(restored);
    return {"OK ROLLBACK steps=" + to_string(steps) + " rev=" + to_string(restored.rev)};
}
