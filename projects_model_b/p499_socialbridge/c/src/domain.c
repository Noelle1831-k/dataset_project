#include "common.h"

StatusCode dom_build_profile(const char *uid, const char *name, const char *role,
                             const char *field, const char *city, int64_t yoe,
                             int64_t capacity, Profile *out) {
    if (strcmp(role, ROLE_STUDENT) == 0) {
        if (yoe != 0 || capacity != 0) {
            return ST_BAD_ARG;
        }
    } else if (yoe < 0 || yoe > SB_MAX_YOE || capacity < 0 || capacity > SB_MAX_CAPACITY) {
        return ST_BAD_ARG;
    }
    memset(out, 0, sizeof(*out));
    snprintf(out->id, sizeof(out->id), "%s", uid);
    snprintf(out->name, sizeof(out->name), "%s", name);
    snprintf(out->role, sizeof(out->role), "%s", role);
    snprintf(out->field, sizeof(out->field), "%s", field);
    snprintf(out->city, sizeof(out->city), "%s", city);
    out->yoe = yoe;
    out->capacity = capacity;
    out->active = true;
    return ST_OK;
}

void dom_build_request(const char *rid, const char *mentor, const char *mentee,
                       Request *out) {
    memset(out, 0, sizeof(*out));
    snprintf(out->rid, sizeof(out->rid), "%s", rid);
    snprintf(out->mentor, sizeof(out->mentor), "%s", mentor);
    snprintf(out->mentee, sizeof(out->mentee), "%s", mentee);
    snprintf(out->status, sizeof(out->status), "%s", REQUEST_PENDING);
}

int64_t dom_profile_score(const Profile *profile, int64_t accepted, int64_t declined) {
    int64_t value = 100 * profile->yoe + 10 * profile->capacity +
                    5 * accepted - 2 * declined;
    return value > 0 ? value : 0;
}

void dom_profile_row(const Profile *profile, int64_t accepted, int64_t declined,
                     char *out, size_t cap) {
    snprintf(out, cap,
             "id=%s name=%s role=%s field=%s city=%s yoe=%" PRId64
             " capacity=%" PRId64 " accepted=%" PRId64 " declined=%" PRId64
             " score=%" PRId64,
             profile->id, profile->name, profile->role, profile->field,
             profile->city, profile->yoe, profile->capacity, accepted,
             declined, dom_profile_score(profile, accepted, declined));
}
