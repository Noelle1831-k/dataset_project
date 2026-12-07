#include "common.hpp"

namespace engine {
using namespace std;

i64 percentile_nearest_rank(const vector<i64> &values, i64 percent) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    const i64 count = static_cast<i64>(ordered.size());
    const i64 rank = max<i64>(1, (percent * count + 99) / 100);
    return ordered[static_cast<size_t>(rank - 1)];
}

i64 median_floor(const vector<i64> &values) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    const size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) return ordered[middle];
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

string mission_report(const Registry &repository) {
    const vector<Agent> agents = repository.values();
    const auto counts = repository.status_counts();
    vector<i64> scores;
    i64 kills = 0;
    i64 shots = 0;
    i64 engagements = 0;
    i64 ammo = 0;
    for (const Agent &agent : agents) {
        scores.push_back(agent.score);
        kills += agent.kills;
        shots += agent.shots;
        engagements += agent.engagements;
        ammo += agent.ammo;
    }
    const i64 total = accumulate(scores.begin(), scores.end(), static_cast<i64>(0));
    const i64 mean = scores.empty() ? 0 : total / static_cast<i64>(scores.size());
    ostringstream out;
    out << "REPORT agents=" << agents.size()
        << " active=" << counts.at("active") << " alert=" << counts.at("alert")
        << " critical=" << counts.at("critical") << " kills=" << kills
        << " shots=" << shots << " engagements=" << engagements
        << " score_total=" << total << " score_mean=" << mean
        << " score_median=" << median_floor(scores)
        << " score_p90=" << percentile_nearest_rank(scores, 90)
        << " ammo_total=" << ammo;
    return out.str();
}

vector<string> leaderboard(const Registry &repository, const ArgMap &args) {
    require_keys(args, {"limit"}, {});
    const auto limit = read_opt_int(args, "limit", 0, 100);
    const i64 shown_limit = limit.value_or(3);
    const vector<Agent> agents = repository.values();
    vector<i64> scores;
    for (const Agent &agent : agents) scores.push_back(agent.score);
    const i64 total = accumulate(scores.begin(), scores.end(), static_cast<i64>(0));
    const i64 mean = scores.empty() ? 0 : total / static_cast<i64>(scores.size());
    const vector<Agent> ordered = sort_agents(agents, "score_desc");
    const i64 shown = min<i64>(shown_limit, static_cast<i64>(ordered.size()));
    ostringstream head;
    head << "LEADERBOARD count=" << shown << " total=" << agents.size()
         << " avg_score=" << mean << " median_score=" << median_floor(scores)
         << " p90=" << percentile_nearest_rank(scores, 90);
    vector<string> lines{head.str()};
    for (i64 index = 0; index < shown; ++index) {
        lines.push_back(rank_line(index + 1, ordered[static_cast<size_t>(index)]));
    }
    return lines;
}

vector<string> report(const Registry &repository, const ArgMap &args) {
    require_keys(args, {"id"}, {});
    const auto id = read_opt_int(args, "id", 1, 999999);
    if (!id) return {mission_report(repository)};
    const Agent *agent = repository.get(*id);
    if (agent == nullptr) throw CliError("NOT_FOUND");
    return {agent_line(*agent)};
}
} // namespace engine
