#include "common.h"

const char *const DIFFICULTIES[3] = {"easy", "normal", "hard"};
const char *const STATUSES[3] = {"active", "completed", "failed"};
const char *const INIT_KEYS[6] = {"id", "difficulty", "size", "energy", "limit", "target"};
const int INIT_KEY_COUNT = 6;

bool dom_build_challenge(const InitValues *values, Challenge *out) {
    bool known_difficulty = false;
    for (int i = 0; i < 3; ++i) {
        if (strcmp(values->difficulty, DIFFICULTIES[i]) == 0) known_difficulty = true;
    }
    if (values->cid[0] == '\0' || !known_difficulty) return false;
    if (values->size < 4 || values->size > 12) return false;
    if (values->energy < 0 || values->energy > 100) return false;
    if (values->limit < 1 || values->limit > 200) return false;
    if (values->target < 1 || values->target > 10000) return false;
    memset(out, 0, sizeof(*out));
    strcpy(out->cid, values->cid);
    strcpy(out->difficulty, values->difficulty);
    out->size = values->size;
    out->energy = values->energy;
    out->initial_energy = values->energy;
    out->limit = values->limit;
    out->target = values->target;
    strcpy(out->status, "active");
    return true;
}

int dom_weight(const Challenge *challenge) {
    if (strcmp(challenge->difficulty, "hard") == 0) return 3;
    if (strcmp(challenge->difficulty, "normal") == 0) return 2;
    return 1;
}

int dom_weighted(const Challenge *challenge) {
    return challenge->score * dom_weight(challenge);
}

int dom_progress(const Challenge *challenge) {
    const int64_t value = (int64_t)challenge->score * 10000 / challenge->target;
    return value > 10000 ? 10000 : (int)value;
}

Snapshot dom_snapshot(const Challenge *challenge) {
    Snapshot snapshot;
    snapshot.score = challenge->score;
    snapshot.moves = challenge->moves;
    snapshot.energy = challenge->energy;
    strcpy(snapshot.status, challenge->status);
    return snapshot;
}

void dom_restore(Challenge *challenge, const Snapshot *snapshot) {
    challenge->score = snapshot->score;
    challenge->moves = snapshot->moves;
    challenge->energy = snapshot->energy;
    strcpy(challenge->status, snapshot->status);
}

int dom_stars(const Challenge *challenge) {
    if (strcmp(challenge->status, "completed") != 0) return 0;
    if (challenge->moves <= challenge->limit / 2 &&
        challenge->energy >= challenge->initial_energy / 2) return 3;
    if (challenge->moves <= challenge->limit) return 2;
    return 1;
}

bool dom_finished(const Challenge *challenge) {
    return strcmp(challenge->status, "active") != 0;
}
