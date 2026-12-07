#include "common.hpp"
using namespace std;
using namespace engine;

static i64 lower_median(const vector<i64>& values) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    return ordered[(ordered.size() - 1) / 2];
}

static i64 nearest_rank_p90(const vector<i64>& values) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    i64 rank = (9 * static_cast<i64>(ordered.size()) + 9) / 10;
    return ordered[static_cast<size_t>(rank - 1)];
}

static const Target* top_by(const vector<Target>& targets, const string& field) {
    if (targets.empty()) return nullptr;
    const Target* best = &targets[0];
    for (const Target& target : targets) {
        i64 value = field == "threat" ? target.threat : target.bounty;
        i64 best_value = field == "threat" ? best->threat : best->bounty;
        if (value > best_value || (value == best_value && target.id < best->id)) best = &target;
    }
    return best;
}

Metrics engine::compute_metrics(const vector<Target>& targets, i64 journal_depth) {
    Metrics metrics;
    metrics.total = static_cast<i64>(targets.size());
    metrics.journal = journal_depth;
    vector<i64> threats, bounties;
    for (const Target& target : targets) {
        threats.push_back(target.threat);
        bounties.push_back(target.bounty);
        if (target.status == "ACTIVE") metrics.active += 1;
        if (target.status == "NEUTRALIZED") metrics.neutralized += 1;
        if (target.status == "EVADED") metrics.evaded += 1;
        if (target.threat >= 800) metrics.outliers += 1;
    }
    metrics.median_threat = lower_median(threats);
    metrics.p90_threat = nearest_rank_p90(threats);
    if (metrics.total > 0) {
        i64 threat_sum = 0, bounty_sum = 0;
        for (i64 value : threats) threat_sum += value;
        for (i64 value : bounties) bounty_sum += value;
        metrics.avg_threat = threat_sum / metrics.total;
        metrics.avg_bounty = bounty_sum / metrics.total;
    }
    const Target* threat_top = top_by(targets, "threat");
    const Target* bounty_top = top_by(targets, "bounty");
    if (threat_top != nullptr) metrics.top_threat = threat_top->id + ":" + to_string(threat_top->threat);
    if (bounty_top != nullptr) metrics.top_bounty = bounty_top->id + ":" + to_string(bounty_top->bounty);
    return metrics;
}

string engine::format_report(const Metrics& metrics) {
    ostringstream out;
    out << "REPORT total=" << metrics.total << " active=" << metrics.active
        << " neutralized=" << metrics.neutralized << " evaded=" << metrics.evaded
        << " avg_threat=" << metrics.avg_threat << " median_threat=" << metrics.median_threat
        << " p90_threat=" << metrics.p90_threat << " avg_bounty=" << metrics.avg_bounty
        << " outliers=" << metrics.outliers << " top_threat=" << metrics.top_threat
        << " top_bounty=" << metrics.top_bounty << " journal=" << metrics.journal;
    return out.str();
}

vector<string> engine::run_report(const vector<Target>& targets, i64 journal_depth) {
    return {format_report(compute_metrics(targets, journal_depth))};
}
