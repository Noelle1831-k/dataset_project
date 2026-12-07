#include "common.h"

static const char *const kInstruments[] = {"piano", "drums", "guitar", "bass", "flute"};
static const int kInstrumentBonuses[] = {40, 25, 30, 20, 35};
static const int kInstrumentCount = 5;

int dom_instrument_index(const char *name) {
    for (int i = 0; i < kInstrumentCount; i += 1) {
        if (strcmp(kInstruments[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

bool dom_valid_instrument(const char *name, char *canonical, size_t cap) {
    const size_t length = strlen(name);
    if (length == 0 || length >= cap || length >= 16) {
        return false;
    }
    char lowered[16];
    for (size_t i = 0; i < length; i += 1) {
        lowered[i] = (char)tolower((unsigned char)name[i]);
    }
    lowered[length] = '\0';
    if (dom_instrument_index(lowered) < 0) {
        return false;
    }
    memcpy(canonical, lowered, length + 1);
    return true;
}

int64_t dom_track_score(const Track *track) {
    int64_t distance = track->tempo - 90;
    if (distance < 0) {
        distance = -distance;
    }
    int64_t fit = 120 - distance;
    if (fit < 0) {
        fit = 0;
    }
    const int index = dom_instrument_index(track->instrument);
    const int bonus = index >= 0 ? kInstrumentBonuses[index] : 0;
    return track->level * 200 + track->bars * 3 + fit + (int64_t)bonus;
}

bool dom_in_harmony_window(const Track *track) {
    return track->tempo >= FMJ_HARMONY_LOW && track->tempo <= FMJ_HARMONY_HIGH;
}

StatusCode dom_build_track(const char *id, const char *member, const char *instrument,
                           int64_t tempo, int64_t bars, int64_t level, Track *out) {
    if (!lex_is_name(id) || !lex_is_name(member)) {
        return ST_BAD_ARG;
    }
    if (!dom_valid_instrument(instrument, out->instrument, sizeof(out->instrument))) {
        return ST_BAD_ARG;
    }
    if (tempo < FMJ_TEMPO_MIN || tempo > FMJ_TEMPO_MAX) {
        return ST_BAD_ARG;
    }
    if (bars < FMJ_BARS_MIN || bars > FMJ_BARS_MAX) {
        return ST_BAD_ARG;
    }
    if (level < FMJ_LEVEL_MIN || level > FMJ_LEVEL_MAX) {
        return ST_BAD_ARG;
    }
    strcpy(out->id, id);
    strcpy(out->member, member);
    out->tempo = tempo;
    out->bars = bars;
    out->level = level;
    return ST_OK;
}
