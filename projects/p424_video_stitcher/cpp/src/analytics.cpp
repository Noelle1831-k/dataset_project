#include "app.hpp"
#include <algorithm>

struct MedianRow {
    int dur;
    std::string id;
};

int lowerMedian(const std::vector<Clip> &clips) {
    if (clips.empty()) {
        return 0;
    }
    std::vector<MedianRow> rows;
    for (int i = 0; i < (int)clips.size(); i += 1) {
        MedianRow row;
        row.dur = clips[i].dur;
        row.id = clips[i].id;
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), [](const MedianRow &a, const MedianRow &b) {
        if (a.dur != b.dur) {
            return a.dur < b.dur;
        }
        return a.id < b.id;
    });
    int idx = ((int)rows.size() - 1) / 2;
    return rows[idx].dur;
}

std::string cmdStats(const Store *st) {
    int live = (int)st->clips.size();
    long long total = 0;
    for (int i = 0; i < live; i += 1) {
        total += st->clips[i].dur;
    }
    int mean = 0;
    if (live > 0) {
        mean = (int)(total / live);
    }
    int p50 = lowerMedian(st->clips);
    int overlap = totalOverlap(st);
    std::string top = bestCostId(st);
    char buf[160];
    std::snprintf(buf, sizeof(buf), "OK %d %lld %d %d %d %s", live, total, mean, p50, overlap, top.c_str());
    return std::string(buf);
}

std::vector<std::string> formatReport(const Store *st) {
    std::vector<std::string> lines;
    int live = (int)st->clips.size();
    long long total = 0;
    for (int i = 0; i < live; i += 1) {
        total += st->clips[i].dur;
    }
    lines.push_back("live=" + std::to_string(live));
    lines.push_back("total=" + std::to_string(total));
    lines.push_back("mean=" + std::to_string(live > 0 ? (long long)(total / live) : 0LL));
    lines.push_back("p50=" + std::to_string(lowerMedian(st->clips)));
    lines.push_back("overlap=" + std::to_string(totalOverlap(st)));
    lines.push_back("top=" + bestCostId(st));
    return lines;
}
