#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {
i64 mean_value(i64 total, int sessions) {
    return sessions > 0 ? total / sessions : 0;
}

i64 median_value(vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    size_t mid = values.size() / 2;
    if (values.size() % 2 == 1) return values[mid];
    return (values[mid - 1] + values[mid]) / 2;
}

i64 percentile90(vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    size_t index = static_cast<size_t>((9 * static_cast<i64>(values.size()) + 9) / 10 - 1);
    return values[max<size_t>(0, index)];
}

string muscle_text(const Client &client) {
    string text;
    for (int i = 0; i < 6; ++i) {
        if (client.muscles[static_cast<size_t>(i)] <= 0) continue;
        if (!text.empty()) text += ",";
        text += string(muscle_name(static_cast<Muscle>(i))) + ":" + to_string(client.muscles[static_cast<size_t>(i)]);
    }
    return text.empty() ? "-" : text;
}

string render_report(const Client &client) {
    string plan = "-";
    if (client.has_plan) plan = to_string(client.plan_weeks) + "x" + to_string(client.plan_days);
    return "REPORT user=" + client.id + " goal=" + goal_name(client.goal)
        + " level=" + to_string(client.level) + " equip=" + equip_name(client.equip)
        + " sessions=" + to_string(client.count) + " volume=" + to_string(client.total)
        + " mean=" + to_string(mean_value(client.total, client.count))
        + " median=" + to_string(median_value(client.sessions))
        + " p90=" + to_string(percentile90(client.sessions))
        + " best=" + to_string(client.best) + " muscles=" + muscle_text(client)
        + " plan=" + plan;
}
}
