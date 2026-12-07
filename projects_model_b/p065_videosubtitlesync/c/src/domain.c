#include "common.h"

void dom_fill(Track *track, const char *id, const char *lang,
              int64_t cues, int64_t offset, int64_t confidence) {
    memset(track, 0, sizeof(*track));
    memcpy(track->id, id, strlen(id) + 1);
    memcpy(track->lang, lang, strlen(lang) + 1);
    track->cues = cues;
    track->offset = offset;
    track->confidence = confidence;
}

int64_t dom_score(const Track *track) {
    int64_t magnitude = track->offset < 0 ? -track->offset : track->offset;
    int64_t penalty = magnitude / 10;
    if (penalty > 4000) {
        penalty = 4000;
    }
    int64_t bonus = track->cues / 10;
    if (bonus > 1000) {
        bonus = 1000;
    }
    int64_t value = track->confidence + bonus - penalty;
    if (value < 0) {
        return 0;
    }
    if (value > 10000) {
        return 10000;
    }
    return value;
}

const char *dom_status(const Track *track) {
    int64_t score = dom_score(track);
    if (score >= 8000) {
        return "SYNCED";
    }
    if (score >= 5000) {
        return "REVIEW";
    }
    return "CRITICAL";
}

bool dom_invariant(const Track *track) {
    return track->cues >= MIN_CUES && track->cues <= MAX_CUES
        && track->offset >= MIN_OFFSET && track->offset <= MAX_OFFSET
        && track->confidence >= MIN_CONFIDENCE && track->confidence <= MAX_CONFIDENCE
        && track->id[0] != '\0' && track->lang[0] != '\0';
}

Result res_ok(void) {
    Result result;
    result.status = ST_OK;
    result.ok = true;
    result.error = NULL;
    return result;
}

Result res_error(StatusCode status, const char *error) {
    Result result;
    result.status = status;
    result.ok = false;
    result.error = error;
    return result;
}
