#include "common.hpp"

using namespace std;

namespace engine {

const vector<string> &key_names() {
    static const vector<string> names = {"C", "D", "E", "F", "G", "A", "B"};
    return names;
}

const vector<string> &descriptor_names() {
    static const vector<string> names = {"ENERGETIC", "CALM", "HAPPY", "SAD", "BALANCED"};
    return names;
}

string descriptor_name(Descriptor value) {
    switch (value) {
        case Descriptor::Energetic:
            return "ENERGETIC";
        case Descriptor::Calm:
            return "CALM";
        case Descriptor::Happy:
            return "HAPPY";
        case Descriptor::Sad:
            return "SAD";
        default:
            return "BALANCED";
    }
}

string error_code(Status value) {
    switch (value) {
        case Status::Ok:
            return "OK";
        case Status::BadArg:
            return "ERR ARG";
        case Status::NotFound:
            return "ERR NOT_FOUND";
        case Status::Empty:
            return "ERR EMPTY";
        case Status::Dup:
            return "ERR DUP";
        case Status::Limit:
            return "ERR LIMIT";
        default:
            return "ERR SYNTAX";
    }
}

Status build_track(const string &ident, i64 tempo, const string &key, i64 instr,
                   i64 harm, i64 loud, Track &out) {
    if (!validate_id(ident)) {
        return Status::BadArg;
    }
    bool key_ok = false;
    for (const string &candidate : key_names()) {
        if (candidate == key) {
            key_ok = true;
            break;
        }
    }
    if (!key_ok) {
        return Status::BadArg;
    }
    if (tempo < TEMPO_MIN || tempo > TEMPO_MAX) {
        return Status::BadArg;
    }
    if (instr < BP_MIN || instr > BP_MAX || harm < BP_MIN || harm > BP_MAX ||
        loud < BP_MIN || loud > BP_MAX) {
        return Status::BadArg;
    }
    out.ident = ident;
    out.tempo = tempo;
    out.key = key;
    out.instr = instr;
    out.harm = harm;
    out.loud = loud;
    return Status::Ok;
}

Descriptor classify(i64 energy, i64 calmness, i64 happiness, i64 valence, i64 instr) {
    if (energy >= 700 && instr >= 5000) {
        return Descriptor::Energetic;
    }
    if (calmness >= 7000) {
        return Descriptor::Calm;
    }
    if (happiness >= 5500) {
        return Descriptor::Happy;
    }
    if (valence < 3500) {
        return Descriptor::Sad;
    }
    return Descriptor::Balanced;
}

Profile compute_profile(const Track &track) {
    Profile profile;
    profile.energy = track.tempo * 100 / 300;
    profile.warmth = BP_MAX - track.harm;
    profile.valence = (profile.energy * 6 + profile.warmth * 4) / 10;
    profile.calmness = (BP_MAX - track.instr) / 2 + (BP_MAX - track.loud) / 2;
    profile.happiness = (profile.valence + profile.warmth) / 2;
    profile.descriptor = classify(profile.energy, profile.calmness, profile.happiness,
                                  profile.valence, track.instr);
    profile.score = (profile.energy + profile.calmness + profile.happiness) / 3;
    return profile;
}

}  // namespace engine
