#include "common.hpp"
using namespace std;
using namespace engine;

Stats engine::summarize(const Registry& registry, const string& patient) {
    Stats stats;
    const Enrollment* plan = registry.get_plan(patient);
    const vector<Session>& sessions = registry.sessions_for(patient);
    if (plan == nullptr) return stats;
    stats.found = true;
    if (sessions.empty()) {
        stats.empty = true;
        return stats;
    }
    i64 count = static_cast<i64>(sessions.size());
    i64 completion_total = 0;
    i64 adherence_total = 0;
    i64 pain_total = 0;
    i64 outliers = 0;
    vector<i64> reps;
    for (const Session& item : sessions) {
        i64 completion = (item.reps * 10000) / plan->goal;
        if (completion > 10000) completion = 10000;
        completion_total += completion;
        adherence_total += item.adherence;
        pain_total += item.pain * 10;
        reps.push_back(item.reps);
        if (item.reps > plan->goal * 2) outliers += 1;
    }
    stats.sessions = count;
    stats.completion_bp = completion_total / count;
    stats.completion = stats.completion_bp / 100;
    stats.adherence = adherence_total / count;
    stats.pain_tenths = pain_total / count;
    stats.outliers = outliers;
    sort(reps.begin(), reps.end());
    if (count % 2 == 1) {
        stats.median_reps = reps[static_cast<size_t>(count / 2)];
    } else {
        stats.median_reps = (reps[static_cast<size_t>(count / 2 - 1)] +
            reps[static_cast<size_t>(count / 2)]) / 2;
    }
    i64 rank_index = (90 * count + 99) / 100 - 1;
    if (rank_index < 0) rank_index = 0;
    stats.p90_reps = reps[static_cast<size_t>(rank_index)];
    i64 pain_quality = 100 - stats.pain_tenths;
    if (pain_quality < 0) pain_quality = 0;
    stats.score = (stats.completion * 55 + stats.adherence * 35 +
        pain_quality * 10) / 100;
    return stats;
}

string engine::format_patient_report(const string& patient, const Stats& stats,
        size_t alerts) {
    return "REPORT patient=" + patient + " sessions=" + to_string(stats.sessions) +
        " completion=" + to_string(stats.completion) +
        " adherence=" + to_string(stats.adherence) +
        " pain_tenths=" + to_string(stats.pain_tenths) +
        " median_reps=" + to_string(stats.median_reps) +
        " p90_reps=" + to_string(stats.p90_reps) +
        " outliers=" + to_string(stats.outliers) +
        " score=" + to_string(stats.score) +
        " alerts=" + to_string(alerts);
}

string engine::format_rank(size_t position, const string& patient,
        const Stats& stats) {
    return "RANK pos=" + to_string(position) + " patient=" + patient +
        " score=" + to_string(stats.score) +
        " sessions=" + to_string(stats.sessions) +
        " adherence=" + to_string(stats.adherence);
}
