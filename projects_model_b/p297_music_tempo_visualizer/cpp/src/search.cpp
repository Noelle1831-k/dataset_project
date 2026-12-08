#include "common.hpp"

namespace engine {
using namespace std;

namespace {
struct Summary {
    const Track* track;
    i64 mean;
    i64 peak;
    i64 variance;
};

Summary summarize(const Track& track) {
    Stats stats = met_compute(track);
    return Summary{&track, stats.mean_x100, stats.peak, stats.variance_x100};
}

struct RankRow {
    i64 value;
    string id;
};

bool rank_compare(const RankRow& left, const RankRow& right) {
    if (left.value != right.value) return left.value > right.value;
    return left.id < right.id;
}
}

bool srch_filter(Registry& registry, i64 minimum, i64 maximum,
                 const string& style, string& output) {
    vector<Summary> picked;
    for (const string& id : registry.all_ids()) {
        const Track* track = registry.find(id);
        Summary summary = summarize(*track);
        if (summary.mean < minimum * 100 || summary.mean > maximum * 100) continue;
        if (!style.empty() && track->style != style) continue;
        picked.push_back(summary);
    }
    sort(picked.begin(), picked.end(), [](const Summary& left, const Summary& right) {
        if (left.mean != right.mean) return left.mean > right.mean;
        return left.track->id < right.track->id;
    });
    ostringstream out;
    out << "FILTER count=" << picked.size();
    for (const Summary& item : picked) {
        out << "\nTRACK id=" << item.track->id << " mean_x100=" << item.mean
            << " style=" << item.track->style << " bars=" << item.track->bars;
    }
    output = out.str();
    return true;
}

bool srch_leaderboard(Registry& registry, const string& metric, i64 limit,
                      string& output) {
    vector<RankRow> rows;
    for (const string& id : registry.all_ids()) {
        const Track* track = registry.find(id);
        Summary summary = summarize(*track);
        i64 value = summary.mean;
        if (metric == "peak") value = summary.peak;
        if (metric == "variance") value = summary.variance;
        rows.push_back(RankRow{value, track->id});
    }
    sort(rows.begin(), rows.end(), rank_compare);
    size_t visible = rows.size();
    if (visible > static_cast<size_t>(limit)) visible = static_cast<size_t>(limit);
    ostringstream out;
    out << "LEADERBOARD metric=" << metric << " count=" << visible;
    for (size_t index = 0; index < visible; ++index) {
        out << "\nRANK pos=" << index + 1 << " id=" << rows[index].id
            << " value=" << rows[index].value;
    }
    output = out.str();
    return true;
}
}
