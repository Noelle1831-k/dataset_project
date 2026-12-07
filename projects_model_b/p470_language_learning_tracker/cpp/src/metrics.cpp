#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::percentile90(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    i64 size = static_cast<i64>(values.size());
    i64 index = (90 * size + 99) / 100 - 1;
    index = max<i64>(0, min<i64>(index, size - 1));
    return values[static_cast<size_t>(index)];
}

Stats engine::calculate(const vector<const Learner *> &rows) {
    Stats stats;
    vector<i64> minutes;
    for (const Learner *learner : rows) {
        minutes.push_back(learner->minutes);
    }
    sort(minutes.begin(), minutes.end());
    stats.learners = static_cast<i64>(rows.size());
    if (stats.learners > 0) {
        if (stats.learners % 2 == 1) {
            stats.median_minutes = minutes[static_cast<size_t>(stats.learners / 2)];
        } else {
            i64 left = minutes[static_cast<size_t>(stats.learners / 2 - 1)];
            i64 right = minutes[static_cast<size_t>(stats.learners / 2)];
            stats.median_minutes = (left + right) / 2;
        }
    }
    for (const Learner *learner : rows) {
        if (learner->status == "active") {
            stats.active += 1;
        } else {
            stats.paused += 1;
        }
        stats.minutes += learner->minutes;
        stats.sessions += learner->sessions;
        stats.vocab += learner->vocab;
        stats.grammar += learner->grammar;
    }
    if (stats.learners > 0) {
        stats.mean_minutes = stats.minutes / stats.learners;
    }
    stats.p90_minutes = percentile90(minutes);
    return stats;
}

string engine::render_detail(const string &prefix, const Learner &learner) {
    ostringstream out;
    out << prefix << " id=" << learner.learner_id << " name=" << learner.name
        << " status=" << learner.status << " sessions=" << learner.sessions
        << " minutes=" << learner.minutes << " vocab=" << learner.vocab
        << " grammar=" << learner.grammar << " target=" << learner.target
        << " progress_bps=" << progress_bps(learner) << " mastery_bps="
        << mastery_bps(learner) << " alert=" << alert_for(learner);
    return out.str();
}

string engine::render_summary(const Stats &stats) {
    ostringstream out;
    out << "SUMMARY learners=" << stats.learners << " active=" << stats.active
        << " paused=" << stats.paused << " minutes=" << stats.minutes
        << " sessions=" << stats.sessions << " vocab=" << stats.vocab
        << " grammar=" << stats.grammar << " mean_minutes=" << stats.mean_minutes
        << " median_minutes=" << stats.median_minutes
        << " p90_minutes=" << stats.p90_minutes;
    return out.str();
}

string engine::render_rank(i64 position, const Learner &learner,
                           const string &metric, i64 value) {
    ostringstream out;
    out << "RANK rank=" << position << " id=" << learner.learner_id
        << " metric=" << metric << " value=" << value;
    return out.str();
}
