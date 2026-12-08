#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
int integer_mean(const vector<int> &values) {
    i64 total = 0;
    for (int value : values) {
        total += value;
    }
    return static_cast<int>(total / static_cast<i64>(values.size()));
}

int median_value(const vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<int> ordered = values;
    std::sort(ordered.begin(), ordered.end());
    const size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

int percentile_90(const vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<int> ordered = values;
    std::sort(ordered.begin(), ordered.end());
    size_t index = (ordered.size() * 9) / 10;
    if (index >= ordered.size()) {
        index = ordered.size() - 1;
    }
    return ordered[index];
}
}  // namespace

vector<string> engine::met_report(const vector<Color> &colors) {
    map<string, int> roles;
    for (const string &role : palette_roles()) {
        roles[role] = 0;
    }
    vector<int> lums;
    i64 score_total = 0;
    for (const Color &color : colors) {
        roles[color.role] += 1;
        lums.push_back(color.lum);
        score_total += color.score;
    }
    const size_t count = colors.size();
    vector<string> lines;
    lines.push_back("COUNT " + std::to_string(count));
    for (const string &role : palette_roles()) {
        lines.push_back("ROLE " + role + " " + std::to_string(roles[role]));
    }
    lines.push_back("AVG_LUM " + std::to_string(lums.empty() ? 0 : integer_mean(lums)));
    lines.push_back("MEDIAN_LUM " + std::to_string(median_value(lums)));
    lines.push_back("P90_LUM " + std::to_string(percentile_90(lums)));
    lines.push_back("MIN_LUM " + std::to_string(lums.empty() ? 0 : *std::min_element(lums.begin(), lums.end())));
    lines.push_back("MAX_LUM " + std::to_string(lums.empty() ? 0 : *std::max_element(lums.begin(), lums.end())));
    lines.push_back("AVG_SCORE " + std::to_string(count == 0 ? 0 : static_cast<int>(score_total / static_cast<i64>(count))));
    return lines;
}
