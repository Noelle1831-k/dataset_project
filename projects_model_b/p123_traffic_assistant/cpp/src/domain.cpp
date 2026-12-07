#include "common.hpp"

namespace engine {

using namespace std;

static const i64 kBaseSpeeds[3] = {100, 60, 30};
static const char *kClasses[3] = {"HWY", "ART", "LOC"};
static const i64 kCongestedFlow = 700;

static i64 baseSpeed(const string &cls) {
    for (int i = 0; i < 3; ++i) {
        if (cls == kClasses[i]) {
            return kBaseSpeeds[i];
        }
    }
    return 0;
}

i64 Segment::speed() const {
    i64 base = baseSpeed(cls);
    if (base <= 0) {
        return 5;
    }
    i64 congestion = 100 - idiv(flow, 10);
    i64 condition = 50 + idiv(quality, 2);
    i64 raw = idiv(base * congestion * condition, 10000);
    return raw < 5 ? 5 : raw;
}

i64 Segment::travelTime() const {
    i64 secs = idiv(length * 3600, speed());
    return secs > 0 ? secs : 1;
}

i64 Segment::weight(const string &pref) const {
    i64 secs = travelTime();
    if (pref == "SAFEST") {
        return secs * 2 + accidents * 300 + (100 - quality) * 50;
    }
    if (pref == "BALANCED") {
        return secs + accidents * 120 + (100 - quality) * 20;
    }
    return secs;
}

bool Segment::congested() const {
    return flow >= kCongestedFlow;
}

Segment buildSegment(const string &sid, const string &a, const string &b,
                     const string &cls, i64 length, i64 quality) {
    if (sid.empty() || a.empty() || b.empty() || a == b || sid == a || sid == b) {
        fail(Status::BadArg);
    }
    if (length < 1 || length > 100000) {
        fail(Status::Range);
    }
    if (quality < 0 || quality > 100) {
        fail(Status::Range);
    }
    bool known = false;
    for (int i = 0; i < 3; ++i) {
        if (cls == kClasses[i]) {
            known = true;
        }
    }
    if (!known) {
        fail(Status::BadArg);
    }
    Segment seg;
    seg.sid = sid;
    seg.a = a;
    seg.b = b;
    seg.cls = cls;
    seg.length = length;
    seg.flow = 0;
    seg.accidents = 0;
    seg.quality = quality;
    return seg;
}

string renderSegment(const Segment &seg) {
    ostringstream out;
    out << "SEG id=" << seg.sid << " a=" << seg.a << " b=" << seg.b
        << " class=" << seg.cls << " length=" << seg.length
        << " flow=" << seg.flow << " acc=" << seg.accidents
        << " quality=" << seg.quality << " time=" << seg.travelTime();
    return out.str();
}

} // namespace engine
