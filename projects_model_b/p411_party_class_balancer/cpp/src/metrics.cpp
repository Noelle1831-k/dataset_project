#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine::metrics {

i64 basis_points(i64 total, size_t count) {
    return count == 0 ? 0 : (total * 100) / static_cast<i64>(count);
}

Lines render_filter(const vector<CharacterClass> &entries) {
    Lines lines;
    lines.push_back("FILTER " + to_string(entries.size()));
    for (const auto &entry : entries) {
        lines.push_back("R " + entry.id + " " + entry.role + " " + to_string(entry.power)
                        + " " + to_string(entry.synergy) + " " + to_string(entry.cost));
    }
    return lines;
}

Lines render_leaderboard(const vector<CharacterClass> &entries) {
    Lines lines;
    lines.push_back("LEADERBOARD " + to_string(entries.size()));
    for (size_t i = 0; i < entries.size(); ++i) {
        lines.push_back("L " + to_string(i + 1) + " " + entries[i].id + " "
                        + to_string(dom::score_of(entries[i])));
    }
    return lines;
}

Lines render_recommendation(const Recommendation &result) {
    if (!result.found) {
        return {"ERR NO_PARTY"};
    }
    Lines lines;
    lines.push_back("RECOMMEND " + to_string(result.members.size()) + " "
                    + to_string(result.value) + " " + to_string(result.cost));
    for (const auto &entry : result.members) {
        lines.push_back("P " + entry.role + " " + entry.id);
    }
    return lines;
}

string render_report(const Registry &registry) {
    auto items = registry.all_items();
    auto counts = registry.role_counts();
    i64 total_power = 0;
    i64 total_synergy = 0;
    const CharacterClass *best = nullptr;
    for (const auto &entry : items) {
        total_power += entry.power;
        total_synergy += entry.synergy;
        if (best == nullptr) {
            best = &entry;
        } else if (dom::score_of(entry) > dom::score_of(*best)
                   || (dom::score_of(entry) == dom::score_of(*best) && entry.id < best->id)) {
            best = &entry;
        }
    }
    string best_id = best == nullptr ? "NONE" : best->id;
    i64 best_score = best == nullptr ? 0 : dom::score_of(*best);
    return "REPORT total=" + to_string(items.size())
        + " tank=" + to_string(counts["TANK"]) + " heal=" + to_string(counts["HEAL"])
        + " dps=" + to_string(counts["DPS"]) + " support=" + to_string(counts["SUPPORT"])
        + " avg_power_bp=" + to_string(basis_points(total_power, items.size()))
        + " avg_synergy_bp=" + to_string(basis_points(total_synergy, items.size()))
        + " best=" + best_id + " best_score=" + to_string(best_score);
}

} // namespace engine::metrics
