#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

DomEvent *reg_event(Registry *reg, const char *eid) {
    for (size_t index = 0; index < reg->n_events; index += 1) {
        if (strcmp(reg->events[index].eid, eid) == 0) {
            return &reg->events[index];
        }
    }
    return NULL;
}

DomTeam *reg_team(Registry *reg, const char *eid, const char *tid) {
    for (size_t index = 0; index < reg->n_teams; index += 1) {
        if (strcmp(reg->teams[index].event, eid) == 0 &&
            strcmp(reg->teams[index].tid, tid) == 0) {
            return &reg->teams[index];
        }
    }
    return NULL;
}

DomReferee *reg_ref(Registry *reg, const char *eid, const char *rid) {
    for (size_t index = 0; index < reg->n_refs; index += 1) {
        if (strcmp(reg->refs[index].event, eid) == 0 &&
            strcmp(reg->refs[index].rid, rid) == 0) {
            return &reg->refs[index];
        }
    }
    return NULL;
}

DomFixture *reg_fixture(Registry *reg, const char *fid) {
    for (size_t index = 0; index < reg->n_fixtures; index += 1) {
        if (strcmp(reg->fixtures[index].fid, fid) == 0) {
            return &reg->fixtures[index];
        }
    }
    return NULL;
}

size_t reg_teams_of(const Registry *reg, const char *eid, DomTeam *out, size_t cap) {
    size_t count = 0;
    for (size_t index = 0; index < reg->n_teams; index += 1) {
        if (strcmp(reg->teams[index].event, eid) == 0) {
            if (count < cap) {
                out[count] = reg->teams[index];
            }
            count += 1;
        }
    }
    return count;
}

size_t reg_refs_of(const Registry *reg, const char *eid, DomReferee *out, size_t cap) {
    size_t count = 0;
    for (size_t index = 0; index < reg->n_refs; index += 1) {
        if (strcmp(reg->refs[index].event, eid) == 0) {
            if (count < cap) {
                out[count] = reg->refs[index];
            }
            count += 1;
        }
    }
    return count;
}

size_t reg_fixtures_of(const Registry *reg, const char *eid, DomFixture *out, size_t cap) {
    size_t count = 0;
    for (size_t index = 0; index < reg->n_fixtures; index += 1) {
        if (strcmp(reg->fixtures[index].event, eid) == 0) {
            if (count < cap) {
                out[count] = reg->fixtures[index];
            }
            count += 1;
        }
    }
    return count;
}

int64_t reg_final_count(const Registry *reg, const char *eid) {
    int64_t count = 0;
    for (size_t index = 0; index < reg->n_fixtures; index += 1) {
        if (strcmp(reg->fixtures[index].event, eid) == 0 &&
            strcmp(reg->fixtures[index].status, "FINAL") == 0) {
            count += 1;
        }
    }
    return count;
}

int64_t reg_goals_of(const Registry *reg, const char *eid) {
    int64_t total = 0;
    for (size_t index = 0; index < reg->n_fixtures; index += 1) {
        if (strcmp(reg->fixtures[index].event, eid) == 0 &&
            strcmp(reg->fixtures[index].status, "FINAL") == 0) {
            total += reg->fixtures[index].home_score + reg->fixtures[index].away_score;
        }
    }
    return total;
}

Registry *reg_snapshot(const Registry *reg) {
    Registry *copy = (Registry *)malloc(sizeof(Registry));
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, reg, sizeof(Registry));
    return copy;
}

void reg_restore(Registry *reg, const Registry *snap) {
    memcpy(reg, snap, sizeof(Registry));
}
