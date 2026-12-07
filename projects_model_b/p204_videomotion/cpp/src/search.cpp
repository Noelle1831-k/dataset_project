#include "common.hpp"

using namespace std;

namespace engine {

Samples scanWindow(const Clip& clip, i64 start, i64 end) {
    Samples samples;
    for (std::map<i64, i64>::const_iterator it = clip.marks.begin(); it != clip.marks.end(); ++it) {
        if (it->first < start) {
            continue;
        }
        if (it->first > end) {
            break;
        }
        samples.emplace_back(it->first, it->second);
    }
    return samples;
}

Samples filterFrames(const Clip& clip, i64 minBps, i64 start, i64 end) {
    Samples samples = scanWindow(clip, start, end);
    Samples rows;
    for (size_t i = 0; i < samples.size(); ++i) {
        if (samples[i].second >= minBps) {
            rows.push_back(samples[i]);
        }
    }
    return rows;
}

static bool rankLess(const std::pair<i64, i64>& left, const std::pair<i64, i64>& right) {
    if (left.second != right.second) {
        return left.second > right.second;
    }
    return left.first < right.first;
}

Samples leaderboardRows(const Clip& clip, i64 k) {
    Samples rows = scanWindow(clip, 0, clip.frames - 1);
    std::sort(rows.begin(), rows.end(), rankLess);
    if (static_cast<i64>(rows.size()) > k) {
        rows.resize(static_cast<size_t>(k));
    }
    return rows;
}

TrackStats trackWindow(const Clip& clip, i64 start, i64 end) {
    Samples samples = scanWindow(clip, start, end);
    TrackStats stats;
    stats.count = static_cast<i64>(samples.size());
    i64 total = 0;
    for (size_t i = 0; i < samples.size(); ++i) {
        i64 bps = samples[i].second;
        total += bps;
        if (stats.peak < 0 || bps > stats.peakBps) {
            stats.peak = samples[i].first;
            stats.peakBps = bps;
        }
    }
    stats.mean = stats.count > 0 ? total / stats.count : 0;
    if (stats.count >= 2) {
        stats.span = samples[samples.size() - 1].first - samples[0].first;
    }
    return stats;
}

std::vector<std::string> rankLines(const Clip& clip, i64 k) {
    Samples rows = leaderboardRows(clip, k);
    vector<string> lines;
    ostringstream header;
    header << "OK LEADERBOARD " << clip.id << " count=" << rows.size();
    lines.push_back(header.str());
    for (size_t i = 0; i < rows.size(); ++i) {
        ostringstream row;
        row << "RANK " << (i + 1) << " frame=" << rows[i].first << " bps=" << rows[i].second;
        lines.push_back(row.str());
    }
    return lines;
}

}  // namespace engine
