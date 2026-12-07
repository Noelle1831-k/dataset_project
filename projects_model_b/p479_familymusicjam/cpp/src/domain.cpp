#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

const vector<string> &instrumentOrder() {
    static const vector<string> kOrder = {"piano", "drums", "guitar", "bass", "flute"};
    return kOrder;
}

i64 instrumentBonus(const string &instrument) {
    if (instrument == "piano") {
        return 40;
    }
    if (instrument == "drums") {
        return 25;
    }
    if (instrument == "guitar") {
        return 30;
    }
    if (instrument == "bass") {
        return 20;
    }
    if (instrument == "flute") {
        return 35;
    }
    return 0;
}

bool validInstrument(const string &name, string &canonical) {
    const string key = toLower(name);
    for (const string &candidate : instrumentOrder()) {
        if (candidate == key) {
            canonical = key;
            return true;
        }
    }
    return false;
}

i64 trackScore(const Track &track) {
    i64 distance = track.tempo - 90;
    if (distance < 0) {
        distance = -distance;
    }
    i64 fit = 120 - distance;
    if (fit < 0) {
        fit = 0;
    }
    return track.level * 200 + track.bars * 3 + fit + instrumentBonus(track.instrument);
}

bool inHarmonyWindow(const Track &track) {
    return track.tempo >= kHarmonyLow && track.tempo <= kHarmonyHigh;
}

Status buildTrack(const string &id, const string &member, const string &instrument,
                  i64 tempo, i64 bars, i64 level, Track &out) {
    if (!isName(id) || !isName(member)) {
        return Status::BadArg;
    }
    string canonical;
    if (!validInstrument(instrument, canonical)) {
        return Status::BadArg;
    }
    if (tempo < kTempoMin || tempo > kTempoMax) {
        return Status::BadArg;
    }
    if (bars < kBarsMin || bars > kBarsMax) {
        return Status::BadArg;
    }
    if (level < kLevelMin || level > kLevelMax) {
        return Status::BadArg;
    }
    out.id = id;
    out.member = member;
    out.instrument = canonical;
    out.tempo = tempo;
    out.bars = bars;
    out.level = level;
    return Status::Ok;
}

}  // namespace engine
