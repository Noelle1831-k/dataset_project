#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(RouteRegistry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

string OperationEngine::one_id(const Parsed &parsed) const {
    if (parsed.positionals.size() != 1) {
        throw CliError("SYNTAX");
    }
    return parse_identifier(parsed.positionals[0]);
}

string OperationEngine::do_register(const Parsed &parsed) {
    string rid = one_id(parsed);
    require_fields(parsed.fields, {"mode", "distance", "traffic", "cost"});
    if (registry_.has(rid)) {
        throw CliError("DUP_ID");
    }
    Route route = build_route(rid, parsed.fields.at("mode"),
                              parse_uint(parsed.fields.at("distance"), 1, DISTANCE_MAX),
                              parse_uint(parsed.fields.at("traffic"), 0, 100),
                              parse_uint(parsed.fields.at("cost"), 0, COST_MAX));
    journal_.record("register", rid, nullptr);
    registry_.put(route);
    return "OK REGISTER id=" + rid;
}

string OperationEngine::do_update(const Parsed &parsed) {
    string rid = one_id(parsed);
    if (parsed.fields.empty()) {
        throw CliError("SYNTAX");
    }
    for (const auto &entry : parsed.fields) {
        if (entry.first != "mode" && entry.first != "distance" &&
            entry.first != "traffic" && entry.first != "cost") {
            throw CliError("BAD_ARGS");
        }
    }
    const Route *current = registry_.get(rid);
    if (current == nullptr) {
        throw CliError("NOT_FOUND");
    }
    string mode = current->mode;
    i64 distance = current->distance;
    i64 traffic = current->traffic;
    i64 cost = current->cost;
    if (parsed.fields.count("mode") != 0) {
        mode = parsed.fields.at("mode");
    }
    if (parsed.fields.count("distance") != 0) {
        distance = parse_uint(parsed.fields.at("distance"), 1, DISTANCE_MAX);
    }
    if (parsed.fields.count("traffic") != 0) {
        traffic = parse_uint(parsed.fields.at("traffic"), 0, 100);
    }
    if (parsed.fields.count("cost") != 0) {
        cost = parse_uint(parsed.fields.at("cost"), 0, COST_MAX);
    }
    Route updated = build_route(rid, mode, distance, traffic, cost);
    journal_.record("update", rid, current);
    registry_.put(updated);
    return "OK UPDATE id=" + rid;
}

string OperationEngine::do_remove(const Parsed &parsed) {
    if (!parsed.fields.empty()) {
        throw CliError("SYNTAX");
    }
    string rid = one_id(parsed);
    const Route *current = registry_.get(rid);
    if (current == nullptr) {
        throw CliError("NOT_FOUND");
    }
    journal_.record("remove", rid, current);
    registry_.remove(rid);
    return "OK REMOVE id=" + rid;
}

string OperationEngine::do_inspect(const Parsed &parsed) {
    if (!parsed.fields.empty()) {
        throw CliError("SYNTAX");
    }
    string rid = one_id(parsed);
    const Route *current = registry_.get(rid);
    if (current == nullptr) {
        throw CliError("NOT_FOUND");
    }
    return render_route(*current);
}

string OperationEngine::do_plan(const Parsed &parsed) {
    if (!parsed.positionals.empty()) {
        throw CliError("SYNTAX");
    }
    const vector<string> allowed = {"budget", "mode", "maxdistance", "maxtraffic", "limit"};
    for (const auto &entry : parsed.fields) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw CliError("BAD_ARGS");
        }
    }
    if (parsed.fields.count("budget") == 0) {
        throw CliError("SYNTAX");
    }
    i64 budget = parse_uint(parsed.fields.at("budget"), 0, COST_MAX);
    string mode = parsed.fields.count("mode") == 0 ? "" : parse_mode(parsed.fields.at("mode"));
    i64 maxdistance = parsed.fields.count("maxdistance") == 0
        ? DISTANCE_MAX : parse_uint(parsed.fields.at("maxdistance"), 0, DISTANCE_MAX);
    i64 maxtraffic = parsed.fields.count("maxtraffic") == 0
        ? 100 : parse_uint(parsed.fields.at("maxtraffic"), 0, 100);
    i64 limit = parsed.fields.count("limit") == 0
        ? 5 : parse_uint(parsed.fields.at("limit"), 1, 20);
    PlanResult result = select_routes(registry_.routes(), budget, mode,
                                      maxdistance, maxtraffic, limit);
    return render_plan(result.eligible_count, result.chosen, budget);
}

string OperationEngine::do_rollback(const Parsed &parsed) {
    if (!parsed.fields.empty() || parsed.positionals.size() != 1) {
        throw CliError("SYNTAX");
    }
    i64 steps = parse_uint(parsed.positionals[0], 0, 100000);
    i64 done = journal_.rollback(steps, registry_);
    return "OK ROLLBACK steps=" + to_string(done) +
           " remaining=" + to_string(journal_.depth());
}

string OperationEngine::do_report(const Parsed &parsed) {
    if (!parsed.positionals.empty() || !parsed.fields.empty()) {
        throw CliError("SYNTAX");
    }
    return render_report(registry_.routes());
}
