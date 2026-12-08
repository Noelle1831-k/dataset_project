#include "common.hpp"

namespace engine {
using namespace std;

string met_render_ids(const vector<string> &identifiers) {
    if (identifiers.empty()) {
        return "-";
    }
    string rendered;
    for (size_t index = 0; index < identifiers.size(); ++index) {
        if (index != 0) {
            rendered += ",";
        }
        rendered += identifiers[index];
    }
    return rendered;
}

int met_percentile_index(int size, int percent) {
    return (percent * size + 99) / 100 - 1;
}

Metrics met_rollup(const vector<Color> &colors) {
    const int count = static_cast<int>(colors.size());
    if (count == 0) {
        return {0, 0, 0, 0, 0, 0};
    }
    int sat_total = 0;
    int contrast_total = 0;
    vector<int> lights;
    vector<int> vibrancies;
    vector<int> hues;
    for (const Color &color : colors) {
        sat_total += color.sat;
        contrast_total += color.contrast;
        lights.push_back(color.light);
        vibrancies.push_back(dom_vibrancy(color));
        hues.push_back(color.hue);
    }
    sort(lights.begin(), lights.end());
    sort(vibrancies.begin(), vibrancies.end());
    const size_t middle = static_cast<size_t>(count / 2);
    const int median_light = count % 2 == 1
        ? lights[middle]
        : (lights[middle - 1] + lights[middle]) / 2;
    const int p90_index = met_percentile_index(count, 90);
    const int hue_span = *max_element(hues.begin(), hues.end()) -
                         *min_element(hues.begin(), hues.end());
    return {
        count,
        sat_total / count,
        median_light,
        vibrancies[static_cast<size_t>(p90_index)],
        contrast_total / count,
        hue_span,
    };
}

string met_report(const vector<Color> &colors) {
    const Metrics data = met_rollup(colors);
    ostringstream text;
    text << "REPORT count=" << data.count << " mean_sat=" << data.mean_sat
         << " median_light=" << data.median_light << " p90_vibrancy=" << data.p90_vibrancy
         << " mean_contrast=" << data.mean_contrast << " hue_span=" << data.hue_span;
    return text.str();
}

}  // namespace engine
