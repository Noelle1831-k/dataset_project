#include "common.hpp"

using namespace std;

namespace engine {
i64 meanBp(const vector<i64> &values) {
    if (values.empty()) return 0;
    i64 total = 0;
    for (i64 value : values) total += value;
    return (total * 100) / static_cast<i64>(values.size());
}

i64 medianValue(vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    const size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

i64 percentile90(vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    const size_t index = static_cast<size_t>((90 * static_cast<i64>(values.size()) + 99) / 100 - 1);
    return values[index];
}

string searchSummary(i64 matched, i64 returned, const vector<Profile> &rows,
                     const vector<i64> &scores) {
    vector<i64> yoe;
    for (const Profile &profile : rows) yoe.push_back(profile.yoe);
    ostringstream out;
    out << "SUMMARY matched=" << matched << " returned=" << returned
        << " avgscore_bp=" << meanBp(scores) << " median_yoe=" << medianValue(yoe)
        << " p90_yoe=" << percentile90(yoe);
    return out.str();
}

vector<string> renderReport(const Registry &registry) {
    vector<Profile> active;
    i64 students = 0;
    i64 pros = 0;
    for (const auto &item : registry.users) {
        const Profile &profile = item.second;
        if (!profile.active) continue;
        active.push_back(profile);
        if (profile.role == ROLE_STUDENT) ++students;
        if (profile.role == ROLE_PRO) ++pros;
    }
    const i64 pending = registry.statusCount(REQUEST_PENDING);
    const i64 accepted = registry.statusCount(REQUEST_ACCEPTED);
    const i64 declined = registry.statusCount(REQUEST_DECLINED);
    const i64 resolved = accepted + declined;
    const i64 acceptBp = resolved == 0 ? 0 : (accepted * 10000) / resolved;
    vector<i64> yoeValues;
    map<string, i64> fieldCounts;
    for (const Profile &profile : active) {
        if (profile.role != ROLE_PRO) continue;
        yoeValues.push_back(profile.yoe);
        ++fieldCounts[profile.field];
    }
    string topField = "none";
    i64 topCount = 0;
    for (const auto &item : fieldCounts) {
        if (item.second > topCount) {
            topField = item.first;
            topCount = item.second;
        }
    }
    i64 maximum = 0;
    for (i64 value : yoeValues) maximum = max(maximum, value);
    vector<string> lines;
    {
        ostringstream out;
        out << "REPORT users=" << registry.users.size() << " active=" << active.size()
            << " students=" << students << " pros=" << pros;
        lines.push_back(out.str());
    }
    {
        ostringstream out;
        out << "REQUESTS total=" << registry.requests.size() << " pending=" << pending
            << " accepted=" << accepted << " declined=" << declined
            << " accept_bp=" << acceptBp;
        lines.push_back(out.str());
    }
    {
        ostringstream out;
        out << "YOE count=" << yoeValues.size() << " avg_bp=" << meanBp(yoeValues)
            << " median=" << medianValue(yoeValues) << " p90=" << percentile90(yoeValues)
            << " max=" << maximum;
        lines.push_back(out.str());
    }
    {
        ostringstream out;
        out << "FIELDS distinct=" << fieldCounts.size() << " top=" << topField
            << ":" << topCount;
        lines.push_back(out.str());
    }
    return lines;
}
}  // namespace engine
