#include "common.hpp"

namespace engine {
using namespace std;

vector<Segment> orderedSegments(vector<Segment> segments) {
    sort(segments.begin(), segments.end(),
         [](const Segment &left, const Segment &right) {
             if (left.score != right.score) {
                 return left.score > right.score;
             }
             return left.id < right.id;
         });
    return segments;
}

vector<string> filterSegments(const Registry &registry,
                              const map<string, string> &params) {
    ensureKeys(params, set<string>{"status", "min_speed", "max_speed",
                                   "min_occ", "max_occ", "limit"});
    string status;
    bool hasStatus = false;
    auto statusParam = params.find("status");
    if (statusParam != params.end()) {
        status = upperAscii(statusParam->second);
        if (!isStatus(status)) {
            throw ProtocolError(Status::BadArg);
        }
        hasStatus = true;
    }
    i64 minSpeed = decodeInt(params, "min_speed", -1, false, 0, 200);
    i64 maxSpeed = decodeInt(params, "max_speed", -1, false, 0, 200);
    i64 minOcc = decodeInt(params, "min_occ", -1, false, 0, 10000);
    i64 maxOcc = decodeInt(params, "max_occ", -1, false, 0, 10000);
    if (minSpeed >= 0 && maxSpeed >= 0 && minSpeed > maxSpeed) {
        throw ProtocolError(Status::BadArg);
    }
    if (minOcc >= 0 && maxOcc >= 0 && minOcc > maxOcc) {
        throw ProtocolError(Status::BadArg);
    }
    i64 limit = decodeInt(params, "limit", 20, false, 1, 20);
    vector<Segment> matches;
    for (const Segment &segment : registry.allSegments()) {
        if (hasStatus && segment.status != status) {
            continue;
        }
        if (minSpeed >= 0 && segment.speed < minSpeed) {
            continue;
        }
        if (maxSpeed >= 0 && segment.speed > maxSpeed) {
            continue;
        }
        if (minOcc >= 0 && segment.occ < minOcc) {
            continue;
        }
        if (maxOcc >= 0 && segment.occ > maxOcc) {
            continue;
        }
        matches.push_back(segment);
    }
    vector<Segment> selected = orderedSegments(matches);
    if (static_cast<i64>(selected.size()) > limit) {
        selected.resize(static_cast<size_t>(limit));
    }
    vector<string> lines;
    lines.push_back(filterHeader(matches.size()));
    for (const Segment &segment : selected) {
        lines.push_back(filterRow(segment));
    }
    return lines;
}

vector<string> leaderboard(const Registry &registry,
                           const map<string, string> &params) {
    ensureKeys(params, set<string>{"top"});
    i64 top = decodeInt(params, "top", 5, false, 1, 20);
    vector<Segment> allSegments = registry.allSegments();
    vector<Segment> selected = orderedSegments(allSegments);
    if (static_cast<i64>(selected.size()) > top) {
        selected.resize(static_cast<size_t>(top));
    }
    vector<string> lines;
    lines.push_back(leaderboardHeader(allSegments.size()));
    for (size_t index = 0; index < selected.size(); ++index) {
        lines.push_back(leaderboardRow(index + 1, selected[index]));
    }
    return lines;
}

}  // namespace engine
