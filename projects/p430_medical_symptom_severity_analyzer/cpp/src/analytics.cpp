#include "app.hpp"

using namespace std;

int severity_median_x100(const vector<int> &values) {
    vector<int> ordered = values;
    sort(ordered.begin(), ordered.end());
    int count = static_cast<int>(ordered.size());
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return ordered[static_cast<size_t>(count / 2)] * 100;
    }
    int left = ordered[static_cast<size_t>(count / 2 - 1)];
    int right = ordered[static_cast<size_t>(count / 2)];
    return (left + right) * 50;
}

string compute_stats(Store &store, const string &sym) {
    vector<Record> rows = store.matching(sym);
    if (rows.empty()) {
        return "STATS " + sym + " count=0";
    }
    sort(rows.begin(), rows.end(), [](const Record &left, const Record &right) {
        if (left.day != right.day) {
            return left.day < right.day;
        }
        return left.id < right.id;
    });
    int count = static_cast<int>(rows.size());
    int total_sev = 0;
    int total_dur = 0;
    int mild = 0;
    int moderate = 0;
    int severe = 0;
    for (int index = 0; index < count; index += 1) {
        const Record &rec = rows[static_cast<size_t>(index)];
        total_sev += rec.severity;
        total_dur += rec.duration;
        if (rec.severity <= 3) {
            mild += 1;
        } else if (rec.severity <= 6) {
            moderate += 1;
        } else {
            severe += 1;
        }
    }
    int mean_x100 = (total_sev * 100) / count;
    vector<int> severities;
    for (int index = 0; index < count; index += 1) {
        severities.push_back(rows[static_cast<size_t>(index)].severity);
    }
    int median_x100 = severity_median_x100(severities);
    int mean_dur = total_dur / count;
    int min_sev = rows[0].severity;
    int max_sev = rows[0].severity;
    Record peak = rows[0];
    int above7 = 0;
    for (int index = 0; index < count; index += 1) {
        const Record &rec = rows[static_cast<size_t>(index)];
        if (rec.severity < min_sev) {
            min_sev = rec.severity;
        }
        if (rec.severity > max_sev) {
            max_sev = rec.severity;
            peak = rec;
        }
        if (rec.severity >= 7) {
            above7 += 1;
        }
    }
    const Record &first = rows[0];
    const Record &last = rows[static_cast<size_t>(count - 1)];
    int delta = last.severity - first.severity;
    int span = last.day - first.day;
    ostringstream out;
    out << "STATS " << sym << " count=" << count
        << " mean_x100=" << mean_x100
        << " median_x100=" << median_x100
        << " min=" << min_sev << " max=" << max_sev
        << " total_dur=" << total_dur << " mean_dur=" << mean_dur
        << " first=" << first.day << " last=" << last.day
        << " delta=" << delta << " above7=" << above7
        << " mild=" << mild << " moderate=" << moderate
        << " severe=" << severe << " peak=" << peak.day
        << " span=" << span;
    return out.str();
}
