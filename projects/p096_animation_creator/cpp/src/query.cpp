#include "app.hpp"

using namespace std;

bool sampleSegment(const Keyframe &first, const Keyframe &second, long long frame,
                   long long &outX, long long &outY) {
    long long num = frame - first.frame;
    long long den = second.frame - first.frame;
    long long pnum = 0;
    long long pden = 0;
    if (first.ease == 0) {
        pnum = num;
        pden = den;
    } else if (first.ease == 1) {
        pnum = num * num;
        pden = den * den;
    } else {
        pnum = den * den - (den - num) * (den - num);
        pden = den * den;
    }
    long long dx = second.x - first.x;
    long long dy = second.y - first.y;
    outX = first.x + truncDiv(dx * pnum, pden);
    outY = first.y + truncDiv(dy * pnum, pden);
    return true;
}

bool interpolate(const Track &track, long long frame, long long &outX, long long &outY) {
    if (track.frames.empty()) {
        return false;
    }
    const Keyframe &first = track.frames[0];
    const Keyframe &last = track.frames[track.frames.size() - 1];
    if (frame <= first.frame) {
        outX = first.x;
        outY = first.y;
        return true;
    }
    if (frame >= last.frame) {
        outX = last.x;
        outY = last.y;
        return true;
    }
    size_t i = 0;
    while (i + 1 < track.frames.size()) {
        const Keyframe &a = track.frames[i];
        const Keyframe &b = track.frames[i + 1];
        if (a.frame <= frame && frame < b.frame) {
            return sampleSegment(a, b, frame, outX, outY);
        }
        i++;
    }
    outX = last.x;
    outY = last.y;
    return true;
}

string cmdQuery(Store &store, const vector<string> &args) {
    if (args.size() != 2) {
        return "ERR ARG";
    }
    if (!isDigitToken(args[0]) || !isDigitToken(args[1])) {
        return "ERR TYPE";
    }
    int id = 0;
    long long frame = 0;
    if (!parseId(args[0], id)) {
        return "ERR ID";
    }
    if (!parseFrame(args[1], frame)) {
        return "ERR FRAME";
    }
    Track *track = storeFind(store, id);
    if (track == NULL) {
        return "ERR NOTFOUND";
    }
    long long x = 0;
    long long y = 0;
    if (!interpolate(*track, frame, x, y)) {
        return "ERR NOKEY";
    }
    ostringstream out;
    out << "POS " << id << " " << frame << " " << x << " " << y;
    return out.str();
}

string cmdList(Store &store, const vector<string> &args) {
    if (args.size() != 1) {
        return "ERR ARG";
    }
    string want = args[0];
    if (want != "-" && kindCode(want) < 0) {
        return "ERR KIND";
    }
    vector<const Track *> picked;
    for (size_t i = 0; i < store.tracks.size(); i++) {
        const Track &track = store.tracks[i];
        if (want == "-" || track.kind == want) {
            picked.push_back(&track);
        }
    }
    sort(picked.begin(), picked.end(), [](const Track *a, const Track *b) {
        if (a->name != b->name) {
            return a->name < b->name;
        }
        return a->id < b->id;
    });
    ostringstream out;
    out << "LIST " << want << " " << (int)picked.size();
    for (size_t i = 0; i < picked.size(); i++) {
        const Track *track = picked[i];
        out << "\nT " << track->id << " " << track->name << " " << track->kind
            << " " << (int)track->frames.size() << " " << trackMotion(*track);
    }
    return out.str();
}
