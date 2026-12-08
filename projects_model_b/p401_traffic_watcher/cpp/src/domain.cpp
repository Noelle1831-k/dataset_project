#include "common.hpp"

namespace engine {
using namespace std;

static const i64 SCORE_MAX = 10000;

static void validateObservation(i64 speed, i64 flow, i64 occ) {
    if (speed < 0 || speed > 200 || flow < 0 || flow > 10000 ||
        occ < 0 || occ > 10000) {
        throw ProtocolError(Status::Range);
    }
}

bool isStatus(const string &value) {
    return value == "FREE" || value == "BUSY" ||
           value == "HEAVY" || value == "GRIDLOCK";
}

static i64 speedGapBp(i64 speed) {
    i64 gap = 100 - speed;
    if (gap < 0) {
        gap = 0;
    }
    return min(SCORE_MAX, gap * 100);
}

static i64 flowPressureBp(i64 flow) {
    return min(SCORE_MAX, flow * 2);
}

i64 scoreFor(i64 speed, i64 flow, i64 occ) {
    i64 raw = (occ * 6 + speedGapBp(speed) * 3 + flowPressureBp(flow)) / 10;
    return min(SCORE_MAX, raw);
}

string classify(i64 score) {
    if (score < 2500) {
        return "FREE";
    }
    if (score < 5000) {
        return "BUSY";
    }
    if (score < 7500) {
        return "HEAVY";
    }
    return "GRIDLOCK";
}

Segment buildSegment(const string &segmentId, const string &name,
                     i64 speed, i64 flow, i64 occ) {
    if (segmentId.empty() || name.empty()) {
        throw ProtocolError(Status::BadArg);
    }
    validateObservation(speed, flow, occ);
    Segment segment;
    segment.id = segmentId;
    segment.name = name;
    segment.speed = speed;
    segment.flow = flow;
    segment.occ = occ;
    segment.score = scoreFor(speed, flow, occ);
    segment.status = classify(segment.score);
    return segment;
}

Segment withObservation(const Segment &segment, i64 speed, i64 flow, i64 occ) {
    validateObservation(speed, flow, occ);
    Segment fresh = segment;
    fresh.speed = speed;
    fresh.flow = flow;
    fresh.occ = occ;
    fresh.score = scoreFor(speed, flow, occ);
    fresh.status = classify(fresh.score);
    return fresh;
}

}  // namespace engine
