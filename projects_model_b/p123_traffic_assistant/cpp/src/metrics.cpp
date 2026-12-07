#include "common.hpp"

namespace engine {

using namespace std;

static const i64 kCongestedFlow = 700;

i64 lowerMedian(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    return values[static_cast<size_t>((static_cast<i64>(values.size()) - 1) / 2)];
}

i64 percentileLower(const vector<i64> &values, i64 numerator, i64 denominator) {
    if (values.empty()) {
        return 0;
    }
    i64 index = idiv((static_cast<i64>(values.size()) - 1) * numerator, denominator);
    return values[static_cast<size_t>(index)];
}

void buildReport(const Registry &repo, vector<string> &out) {
    vector<Segment> segs = repo.ordered();
    if (segs.empty()) {
        fail(Status::Empty);
    }
    i64 count = static_cast<i64>(segs.size());
    vector<i64> qualities;
    i64 congested = 0;
    i64 totalLength = 0;
    i64 qualitySum = 0;
    i64 flowSum = 0;
    i64 accidentSum = 0;
    i64 maxFlow = 0;
    i64 minFlow = 0;
    bool first = true;
    for (const auto &seg : segs) {
        qualities.push_back(seg.quality);
        if (seg.flow >= kCongestedFlow) {
            congested += 1;
        }
        totalLength += seg.length;
        qualitySum += seg.quality * 100;
        flowSum += seg.flow;
        accidentSum += seg.accidents;
        if (first || seg.flow > maxFlow) {
            maxFlow = seg.flow;
        }
        if (first || seg.flow < minFlow) {
            minFlow = seg.flow;
        }
        first = false;
    }
    sort(qualities.begin(), qualities.end());
    out.clear();
    ostringstream head;
    head << "REPORT count=" << count << " congested=" << congested
         << " total_length=" << totalLength << " rev=" << repo.revision();
    out.push_back(head.str());
    ostringstream quality;
    quality << "QUALITY mean_bp=" << idiv(qualitySum, count)
            << " median=" << lowerMedian(qualities)
            << " p90=" << percentileLower(qualities, 9, 10)
            << " spread=" << qualities.back() - qualities.front();
    out.push_back(quality.str());
    ostringstream flow;
    flow << "FLOW mean=" << idiv(flowSum, count) << " max=" << maxFlow
         << " min=" << minFlow << " accidents=" << accidentSum;
    out.push_back(flow.str());
}

} // namespace engine
