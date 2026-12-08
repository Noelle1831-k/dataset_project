#include "common.hpp"

using namespace std;
using namespace engine;

static i64 medianOf(vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    size_t count = values.size();
    if (count % 2 == 1) return values[count / 2];
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

ReportSummary engine::evaluateMetrics(const GameState &state, const vector<Squad> &squads) {
    ReportSummary summary;
    summary.squads = static_cast<i64>(squads.size());
    set<i64> sectors;
    vector<i64> strengths;
    i64 scoreTotal = 0;
    for (const Squad &squad : squads) {
        sectors.insert(squad.sector);
        strengths.push_back(squad.strength);
        summary.totalStrength += squad.strength;
        scoreTotal += squad.score();
    }
    summary.sectors = static_cast<i64>(sectors.size());
    summary.meanStrength = squads.empty() ? 0 : summary.totalStrength / summary.squads;
    summary.medianStrength = medianOf(strengths);
    summary.minStrength = squads.empty() ? 0 : *min_element(strengths.begin(), strengths.end());
    summary.maxStrength = squads.empty() ? 0 : *max_element(strengths.begin(), strengths.end());
    summary.avgScore = squads.empty() ? 0 : scoreTotal / summary.squads;
    if (!squads.empty()) {
        Squad top = rankSquads(squads, "score").front();
        summary.topId = top.id;
        summary.topScore = top.score();
    }
    summary.battles = state.battles;
    summary.wins = state.wins;
    summary.losses = state.losses;
    return summary;
}

string engine::formatSquad(const Squad &squad) {
    ostringstream out;
    out << "SQUAD id=" << squad.id << " type=" << squad.unit
        << " strength=" << squad.strength << " sector=" << squad.sector
        << " stance=" << squad.stance << " score=" << squad.score();
    return out.str();
}

string engine::formatReport(const ReportSummary &summary) {
    ostringstream out;
    out << "OK REPORT squads=" << summary.squads << " sectors=" << summary.sectors
        << " total_strength=" << summary.totalStrength << " mean_strength=" << summary.meanStrength
        << " median_strength=" << summary.medianStrength << " min_strength=" << summary.minStrength
        << " max_strength=" << summary.maxStrength << " avg_score=" << summary.avgScore
        << " top_id=" << summary.topId << " top_score=" << summary.topScore
        << " battles=" << summary.battles << " wins=" << summary.wins
        << " losses=" << summary.losses;
    return out.str();
}
