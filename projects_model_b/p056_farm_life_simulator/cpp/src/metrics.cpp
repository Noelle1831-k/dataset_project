#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::met_mean(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

i64 engine::met_median(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    std::sort(ordered.begin(), ordered.end());
    size_t size = ordered.size();
    if (size % 2 == 1) {
        return ordered[size / 2];
    }
    return (ordered[size / 2 - 1] + ordered[size / 2]) / 2;
}

string engine::met_top(const Registry &reg) {
    string best = "-";
    i64 bestQty = -1;
    for (const auto &entry : reg.inventory) {
        if (entry.second > bestQty) {
            best = entry.first;
            bestQty = entry.second;
        }
    }
    return best;
}

vector<string> engine::met_report(Registry &reg) {
    vector<i64> progress;
    for (const Plot &plot : reg.plots) {
        if (!plot.crop.empty()) {
            progress.push_back(plot.progress);
        }
    }
    i64 ready = 0;
    for (const Plot &plot : reg.plots) {
        if (!plot.crop.empty() && plot.progress >= dom_crop(plot.crop)->need) {
            ready += 1;
        }
    }
    i64 planted = reg_planted(reg);
    i64 stocked = reg_stocked(reg);
    i64 qtyTotal = 0;
    i64 itemCount = 0;
    for (const auto &entry : reg.inventory) {
        qtyTotal += entry.second;
        if (entry.second > 0) {
            itemCount += 1;
        }
    }
    i64 maxProgress = 0;
    for (i64 value : progress) {
        if (value > maxProgress) {
            maxProgress = value;
        }
    }
    vector<string> lines;
    lines.push_back("REPORT tick=" + to_string(reg.tick) + " season=" + dom_season(reg.tick) +
                    " weather=" + dom_weather(reg.tick) + " cash=" + to_string(reg.cash));
    lines.push_back("STAT plots=" + to_string(reg.plotCount) + " planted=" + to_string(planted) +
                    " ready=" + to_string(ready) + " mean=" + to_string(met_mean(progress)) +
                    " median=" + to_string(met_median(progress)) +
                    " max=" + to_string(maxProgress));
    lines.push_back("STAT pens=" + to_string(reg.penCount) + " stocked=" + to_string(stocked) +
                    " starved=" + to_string(reg_starvedTotal(reg)) +
                    " produced=" + to_string(reg_producedTotal(reg)));
    lines.push_back("STAT items=" + to_string(itemCount) + " qty=" + to_string(qtyTotal) +
                    " value=" + to_string(reg_inventoryValue(reg)) + " top=" + met_top(reg));
    lines.push_back("END");
    return lines;
}
