#include <algorithm>
#include <map>

#include "app.hpp"

namespace th {

Summary score_summary(const std::vector<Event> &events) {
    Summary summary;
    summary.count = (int)events.size();
    if (summary.count == 0) {
        summary.total = 0;
        summary.avg = 0;
        summary.median = 0;
        summary.maxv = 0;
        summary.minv = 0;
        return summary;
    }
    int total = 0;
    int highest = SCORE_MIN;
    int lowest = SCORE_MAX;
    std::vector<int> scores;
    for (std::size_t i = 0; i < events.size(); i += 1) {
        int score = events[i].score;
        total += score;
        if (score > highest) {
            highest = score;
        }
        if (score < lowest) {
            lowest = score;
        }
        scores.push_back(score);
    }
    std::sort(scores.begin(), scores.end());
    int middle = summary.count / 2;
    if (summary.count % 2 == 1) {
        summary.median = scores[(std::size_t)middle];
    } else {
        summary.median = (scores[(std::size_t)(middle - 1)] + scores[(std::size_t)middle]) / 2;
    }
    summary.total = total;
    summary.avg = total / summary.count;
    summary.maxv = highest;
    summary.minv = lowest;
    return summary;
}

std::vector<std::string> cmd_stats(Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (!args.empty()) {
        lines.push_back("ERR E_CMD");
        return lines;
    }
    std::vector<Event> events = values(store);
    Summary summary = score_summary(events);
    std::map<std::string, std::vector<int> > buckets;
    for (std::size_t i = 0; i < events.size(); i += 1) {
        std::vector<int> &cell = buckets[events[i].cat];
        if (cell.empty()) {
            cell.push_back(0);
            cell.push_back(0);
        }
        cell[0] += 1;
        cell[1] += events[i].score;
    }
    lines.push_back("OK " + std::to_string(summary.count) + " " +
                    std::to_string(summary.total) + " " + std::to_string(summary.avg) + " " +
                    std::to_string(summary.median) + " " + std::to_string(summary.maxv) + " " +
                    std::to_string(summary.minv) + " " + std::to_string((int)buckets.size()));
    std::map<std::string, std::vector<int> >::iterator it = buckets.begin();
    while (it != buckets.end()) {
        lines.push_back(it->first + " " + std::to_string(it->second[0]) + " " +
                        std::to_string(it->second[1]));
        ++it;
    }
    return lines;
}

static bool ts_before(const Event &a, const Event &b) {
    if (a.ts != b.ts) {
        return a.ts < b.ts;
    }
    return a.eid < b.eid;
}

HuntCell widest_window(std::vector<Event> events, int window) {
    HuntCell cell;
    cell.best = 0;
    cell.start = 0;
    if (events.empty()) {
        return cell;
    }
    std::sort(events.begin(), events.end(), ts_before);
    std::size_t left = 0;
    std::size_t right = 0;
    while (right < events.size()) {
        while (events[right].ts - events[left].ts > window) {
            left += 1;
        }
        int span = (int)(right - left) + 1;
        if (span > cell.best) {
            cell.best = span;
            cell.start = events[left].ts;
        }
        right += 1;
    }
    return cell;
}

static bool hit_before(const HuntHit &a, const HuntHit &b) {
    if (a.best != b.best) {
        return a.best > b.best;
    }
    return a.host < b.host;
}

std::vector<HuntHit> hunt_hits(Store &store, int window, int mincount) {
    std::map<std::string, std::vector<Event> > grouped;
    std::vector<Event> events = values(store);
    for (std::size_t i = 0; i < events.size(); i += 1) {
        grouped[events[i].host].push_back(events[i]);
    }
    std::vector<HuntHit> hits;
    std::map<std::string, std::vector<Event> >::iterator it = grouped.begin();
    while (it != grouped.end()) {
        HuntCell cell = widest_window(it->second, window);
        if (cell.best >= mincount) {
            HuntHit hit;
            hit.best = cell.best;
            hit.host = it->first;
            hit.start = cell.start;
            hits.push_back(hit);
        }
        ++it;
    }
    std::sort(hits.begin(), hits.end(), hit_before);
    return hits;
}

std::vector<std::string> cmd_hunt(Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (args.size() != 2) {
        lines.push_back("ERR E_CMD");
        return lines;
    }
    int window = 0;
    if (!parse_integer(args[0], 1, WINDOW_MAX, window)) {
        lines.push_back("ERR E_RANGE");
        return lines;
    }
    int mincount = 0;
    if (!parse_integer(args[1], 2, MINCOUNT_MAX, mincount)) {
        lines.push_back("ERR E_RANGE");
        return lines;
    }
    std::vector<HuntHit> hits = hunt_hits(store, window, mincount);
    lines.push_back("OK " + std::to_string((int)hits.size()));
    for (std::size_t i = 0; i < hits.size(); i += 1) {
        lines.push_back(hits[i].host + " " + std::to_string(hits[i].best) + " " +
                        std::to_string(hits[i].start));
    }
    return lines;
}

}  // namespace th
