#include "app.hpp"

using namespace std;

long long trackMotion(const Track &track) {
    long long total = 0;
    size_t i = 0;
    while (i + 1 < track.frames.size()) {
        const Keyframe &first = track.frames[i];
        const Keyframe &second = track.frames[i + 1];
        long long dx = second.x - first.x;
        long long dy = second.y - first.y;
        if (dx < 0) {
            dx = -dx;
        }
        if (dy < 0) {
            dy = -dy;
        }
        total += dx + dy;
        i++;
    }
    return total;
}

long long medianValue(const vector<long long> &values) {
    size_t count = values.size();
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

string cmdStats(Store &store, const vector<string> &args) {
    if (!args.empty()) {
        return "ERR ARG";
    }
    long long keys = 0;
    long long motion = 0;
    long long lowFrame = -1;
    long long highFrame = -1;
    vector<long long> motions;
    for (size_t i = 0; i < store.tracks.size(); i++) {
        const Track &track = store.tracks[i];
        long long value = trackMotion(track);
        keys += (long long)track.frames.size();
        motion += value;
        motions.push_back(value);
        if (!track.frames.empty()) {
            long long firstFrame = track.frames[0].frame;
            long long lastFrame = track.frames[track.frames.size() - 1].frame;
            if (lowFrame < 0 || firstFrame < lowFrame) {
                lowFrame = firstFrame;
            }
            if (highFrame < 0 || lastFrame > highFrame) {
                highFrame = lastFrame;
            }
        }
    }
    long long mean = 0;
    if (!store.tracks.empty()) {
        mean = keys / (long long)store.tracks.size();
    }
    long long span = 0;
    if (lowFrame >= 0) {
        span = highFrame - lowFrame;
    }
    sort(motions.begin(), motions.end());
    ostringstream out;
    out << "STATS tracks=" << (int)store.tracks.size() << " keys=" << keys
        << " motion=" << motion << " mean=" << mean
        << " median=" << medianValue(motions) << " span=" << span;
    return out.str();
}
