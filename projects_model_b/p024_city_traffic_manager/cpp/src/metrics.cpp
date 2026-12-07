#include "common.hpp"

using namespace std;

namespace engine {
namespace met {

i64 meanBps(const vector<i64> &values) {
    if (values.empty()) return 0;
    i64 total = 0;
    for (i64 value : values) total += value;
    return total / static_cast<i64>(values.size());
}

i64 medianBps(const vector<i64> &values) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) return ordered[middle];
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

vector<string> report(const reg::Registry &registry, const jrn::Journal &journal,
                      const Command &command) {
    lex::rejectExtra(command, {});
    vector<Asset> assets = registry.sortedAssets();
    pair<i64, i64> sums = registry.totals();
    vector<i64> utils;
    for (const Asset &asset : assets) utils.push_back(dom::utilization(asset));
    i64 peakUtil = -1;
    string peakId = "NONE";
    for (const Asset &asset : assets) {
        i64 util = dom::utilization(asset);
        if (util > peakUtil || (util == peakUtil && asset.ident < peakId)) {
            peakUtil = util;
            peakId = asset.ident;
        }
    }
    if (assets.empty()) peakUtil = 0;
    i64 cutoff = dom::alertCutoff(registry.mode());
    i64 alerts = 0;
    for (i64 util : utils) {
        if (util > cutoff) alerts += 1;
    }
    return {"REPORT tick=" + to_string(registry.tick()) +
            " cap=" + to_string(registry.capacity()) +
            " mode=" + dom::modeName(registry.mode()) +
            " assets=" + to_string(assets.size()) +
            " flow=" + to_string(sums.first) +
            " capacity=" + to_string(sums.second) +
            " mean_util=" + to_string(meanBps(utils)) +
            " median_util=" + to_string(medianBps(utils)) +
            " peak=" + peakId + " peak_util=" + to_string(peakUtil) +
            " alerts=" + to_string(alerts) +
            " history=" + to_string(journal.size())};
}

}  // namespace met
}  // namespace engine
