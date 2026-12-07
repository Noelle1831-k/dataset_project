#include "common.hpp"
using namespace std;
using namespace engine;

static i64 trunc_div(i64 numerator, i64 denominator) {
    return numerator >= 0 ? numerator / denominator : -((-numerator) / denominator);
}

Summary engine::summarize(const Entity &entity) {
    vector<i64> values = entity.points;
    sort(values.begin(), values.end());
    i64 count = static_cast<i64>(values.size());
    if (count == 0) return Summary{0, 0, 0, 0, 0, 0, 0};
    i64 total = 0, maxdev = 0, anomalies = 0;
    for (i64 value : values) {
        total += value;
        i64 deviation = entity.deviation(value);
        if (deviation > maxdev) maxdev = deviation;
        if (deviation > entity.threshold) ++anomalies;
    }
    i64 median = (count % 2 == 1) ? values[count / 2]
        : trunc_div(values[count / 2 - 1] + values[count / 2], 2);
    i64 score = min<i64>(10000, trunc_div(maxdev * 10000, entity.threshold));
    i64 rate = trunc_div(anomalies * 10000, count);
    return Summary{count, trunc_div(total, count), median, anomalies, maxdev, score, rate};
}

i64 engine::entity_score(const Entity &entity) { return summarize(entity).score; }

string engine::render_analysis(const Entity &entity) {
    Summary stats = summarize(entity);
    ostringstream out;
    out << "OK ANALYZE id=" << entity.ident << " n=" << stats.n << " mean=" << stats.mean
        << " median=" << stats.median << " anomalies=" << stats.anomalies
        << " maxdev=" << stats.maxdev << " score=" << stats.score << " rate=" << stats.rate;
    return out.str();
}

string engine::render_item(const Entity &entity) {
    Summary stats = summarize(entity);
    ostringstream out;
    out << "ITEM id=" << entity.ident << " name=" << entity.name << " baseline=" << entity.baseline
        << " threshold=" << entity.threshold << " points=" << stats.n
        << " anomalies=" << stats.anomalies << " score=" << stats.score;
    return out.str();
}

string engine::render_summary_line(const string &label, const Summary &stats) {
    ostringstream out;
    out << label << " n=" << stats.n << " mean=" << stats.mean
        << " median=" << stats.median << " anomalies=" << stats.anomalies
        << " maxdev=" << stats.maxdev << " score=" << stats.score;
    return out.str();
}
