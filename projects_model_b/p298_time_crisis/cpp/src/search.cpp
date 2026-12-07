#include "common.hpp"

namespace engine {
using namespace std;

vector<Agent> sort_agents(const vector<Agent> &agents, const string &order) {
    vector<Agent> result = agents;
    if (order == "score_desc") {
        stable_sort(result.begin(), result.end(), [](const Agent &left, const Agent &right) {
            if (left.score != right.score) return left.score > right.score;
            if (left.kills != right.kills) return left.kills > right.kills;
            return left.id < right.id;
        });
    } else if (order == "score_asc") {
        stable_sort(result.begin(), result.end(), [](const Agent &left, const Agent &right) {
            if (left.score != right.score) return left.score < right.score;
            return left.id < right.id;
        });
    } else if (order == "id_asc") {
        stable_sort(result.begin(), result.end(), [](const Agent &left, const Agent &right) {
            return left.id < right.id;
        });
    } else if (order == "call_asc") {
        stable_sort(result.begin(), result.end(), [](const Agent &left, const Agent &right) {
            if (left.call != right.call) return left.call < right.call;
            return left.id < right.id;
        });
    } else if (order == "threat_desc") {
        stable_sort(result.begin(), result.end(), [](const Agent &left, const Agent &right) {
            if (left.threat != right.threat) return left.threat > right.threat;
            return left.id < right.id;
        });
    } else {
        throw CliError("BAD_ARG");
    }
    return result;
}

vector<string> filter_agents(const Registry &repository, const ArgMap &args) {
    require_keys(args,
                 {"id", "role", "status", "zone", "min_score", "max_score", "sort", "limit"},
                 {});
    const auto id = read_opt_int(args, "id", 1, 999999);
    const auto role = read_opt_choice(args, "role", {"assault", "recon", "support", "heavy"});
    const auto status = read_opt_choice(args, "status", {"active", "alert", "critical"});
    const auto zone = read_opt_token(args, "zone", true);
    const auto minimum = read_opt_int(args, "min_score", 0, 2000000000);
    const auto maximum = read_opt_int(args, "max_score", 0, 2000000000);
    const auto limit = read_opt_int(args, "limit", 0, 1000);
    const auto order = read_opt_choice(args, "sort",
        {"score_desc", "score_asc", "id_asc", "call_asc", "threat_desc"});
    if (minimum && maximum && *minimum > *maximum) throw CliError("BAD_ARG");
    vector<Agent> matched;
    for (const Agent &agent : repository.values()) {
        if (id && agent.id != *id) continue;
        if (role && agent.role != *role) continue;
        if (status && agent.status != *status) continue;
        if (zone && agent.zone != *zone) continue;
        if (minimum && agent.score < *minimum) continue;
        if (maximum && agent.score > *maximum) continue;
        matched.push_back(agent);
    }
    const vector<Agent> ordered = sort_agents(matched, order.value_or("score_desc"));
    const i64 shown = limit ? min<i64>(*limit, static_cast<i64>(ordered.size()))
                            : static_cast<i64>(ordered.size());
    ostringstream head;
    head << "FILTER count=" << shown << " matched=" << matched.size();
    vector<string> lines{head.str()};
    for (i64 index = 0; index < shown; ++index) {
        lines.push_back(agent_line(ordered[static_cast<size_t>(index)]));
    }
    return lines;
}
} // namespace engine
