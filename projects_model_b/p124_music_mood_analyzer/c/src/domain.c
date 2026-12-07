#include "common.h"

const char *const KEY_NAMES[7] = {"C", "D", "E", "F", "G", "A", "B"};
const char *const DESCRIPTOR_NAMES[5] = {"ENERGETIC", "CALM", "HAPPY", "SAD", "BALANCED"};

bool dom_key_valid(char key)
{
    for (int i = 0; i < 7; i += 1) {
        if (KEY_NAMES[i][0] == key) {
            return true;
        }
    }
    return false;
}

const char *dom_descriptor_name(Descriptor value)
{
    if (value < DESC_ENERGETIC || value > DESC_BALANCED) {
        return DESCRIPTOR_NAMES[DESC_BALANCED];
    }
    return DESCRIPTOR_NAMES[value];
}

const char *dom_error_code(StatusCode status)
{
    switch (status) {
    case ST_OK:
        return "OK";
    case ST_BAD_ARG:
        return "ERR ARG";
    case ST_NOT_FOUND:
        return "ERR NOT_FOUND";
    case ST_EMPTY:
        return "ERR EMPTY";
    case ST_DUP:
        return "ERR DUP";
    case ST_LIMIT:
        return "ERR LIMIT";
    default:
        return "ERR SYNTAX";
    }
}

StatusCode dom_build_track(const char *id, int64_t tempo, char key, int64_t instr,
                           int64_t harm, int64_t loud, Track *out)
{
    if (!lex_valid_id(id) || !dom_key_valid(key)) {
        return ST_BAD_ARG;
    }
    if (tempo < TEMPO_MIN || tempo > TEMPO_MAX) {
        return ST_BAD_ARG;
    }
    if (instr < BP_MIN || instr > BP_MAX || harm < BP_MIN || harm > BP_MAX ||
        loud < BP_MIN || loud > BP_MAX) {
        return ST_BAD_ARG;
    }
    memset(out, 0, sizeof(Track));
    snprintf(out->id, sizeof(out->id), "%s", id);
    out->tempo = tempo;
    out->key = key;
    out->instr = instr;
    out->harm = harm;
    out->loud = loud;
    return ST_OK;
}

Descriptor dom_classify(int64_t energy, int64_t calmness, int64_t happiness,
                        int64_t valence, int64_t instr)
{
    if (energy >= 700 && instr >= 5000) {
        return DESC_ENERGETIC;
    }
    if (calmness >= 7000) {
        return DESC_CALM;
    }
    if (happiness >= 5500) {
        return DESC_HAPPY;
    }
    if (valence < 3500) {
        return DESC_SAD;
    }
    return DESC_BALANCED;
}

Profile dom_profile(const Track *track)
{
    Profile profile;
    memset(&profile, 0, sizeof(Profile));
    profile.energy = track->tempo * 100 / 300;
    profile.warmth = BP_MAX - track->harm;
    profile.valence = (profile.energy * 6 + profile.warmth * 4) / 10;
    profile.calmness = (BP_MAX - track->instr) / 2 + (BP_MAX - track->loud) / 2;
    profile.happiness = (profile.valence + profile.warmth) / 2;
    profile.descriptor = dom_classify(profile.energy, profile.calmness, profile.happiness,
                                      profile.valence, track->instr);
    profile.score = (profile.energy + profile.calmness + profile.happiness) / 3;
    return profile;
}
