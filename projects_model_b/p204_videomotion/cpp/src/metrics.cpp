#include "common.hpp"

using namespace std;

namespace engine {

i64 medianOf(const std::vector<i64>& values) {
    size_t count = values.size();
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

i64 percentileOf(const std::vector<i64>& values, i64 percent) {
    size_t count = values.size();
    if (count == 0) {
        return 0;
    }
    size_t index = static_cast<size_t>(((count - 1) * static_cast<size_t>(percent)) / 100);
    return values[index];
}

PeakSample peakSample(const Clip& clip) {
    PeakSample peak;
    for (std::map<i64, i64>::const_iterator it = clip.marks.begin(); it != clip.marks.end(); ++it) {
        i64 bps = it->second;
        if (peak.frame < 0 || bps > peak.bps) {
            peak.frame = it->first;
            peak.bps = bps;
        }
    }
    return peak;
}

ReportStats evaluateReport(const Clip& clip) {
    ReportStats stats;
    vector<i64> values;
    for (std::map<i64, i64>::const_iterator it = clip.marks.begin(); it != clip.marks.end(); ++it) {
        values.push_back(it->second);
    }
    std::sort(values.begin(), values.end());
    stats.marks = static_cast<i64>(values.size());
    for (size_t i = 0; i < values.size(); ++i) {
        stats.sum += values[i];
    }
    stats.mean = stats.marks > 0 ? stats.sum / stats.marks : 0;
    stats.median = medianOf(values);
    stats.p90 = percentileOf(values, 90);
    PeakSample peak = peakSample(clip);
    stats.peak = peak.frame;
    stats.peakBps = peak.bps;
    stats.coverage = (stats.marks * 10000) / clip.frames;
    return stats;
}

std::vector<std::string> renderReport(const Clip& clip) {
    ReportStats stats = evaluateReport(clip);
    ostringstream line;
    line << "OK REPORT " << clip.id << " marks=" << stats.marks << " sum=" << stats.sum
         << " mean=" << stats.mean << " median=" << stats.median << " p90=" << stats.p90
         << " peak=" << stats.peak << " peak_bps=" << stats.peakBps
         << " coverage=" << stats.coverage;
    return {line.str()};
}

std::vector<std::string> renderFrameLines(const std::string& clipId, const Samples& rows) {
    vector<string> lines;
    ostringstream header;
    header << "OK FILTER " << clipId << " count=" << rows.size();
    lines.push_back(header.str());
    for (size_t i = 0; i < rows.size(); ++i) {
        ostringstream row;
        row << "FRAME " << rows[i].first << " " << rows[i].second;
        lines.push_back(row.str());
    }
    return lines;
}

}  // namespace engine
