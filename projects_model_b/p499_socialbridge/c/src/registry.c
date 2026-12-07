#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

Profile *reg_find_user(Registry *registry, const char *uid) {
    for (int i = 0; i < registry->user_count; ++i) {
        if (strcmp(registry->users[i].id, uid) == 0) {
            return &registry->users[i];
        }
    }
    return NULL;
}

StatusCode reg_add_user(Registry *registry, const Profile *profile) {
    if (reg_find_user(registry, profile->id) != NULL) {
        return ST_EXISTS;
    }
    if (registry->user_count >= SB_MAX_USERS) {
        return ST_RANGE;
    }
    registry->users[registry->user_count] = *profile;
    registry->user_count += 1;
    return ST_OK;
}

StatusCode reg_replace_user(Registry *registry, const Profile *profile) {
    Profile *current = reg_find_user(registry, profile->id);
    if (current == NULL) {
        return ST_NOT_FOUND;
    }
    *current = *profile;
    return ST_OK;
}

int reg_remove_user(Registry *registry, const char *uid) {
    int dropped = 0;
    for (int i = 0; i < registry->request_count; ) {
        Request *request = &registry->requests[i];
        if (strcmp(request->mentor, uid) == 0 || strcmp(request->mentee, uid) == 0) {
            memmove(request, request + 1,
                    (size_t)(registry->request_count - i - 1) * sizeof(Request));
            registry->request_count -= 1;
            dropped += 1;
        } else {
            i += 1;
        }
    }
    for (int i = 0; i < registry->user_count; ++i) {
        if (strcmp(registry->users[i].id, uid) == 0) {
            memmove(&registry->users[i], &registry->users[i + 1],
                    (size_t)(registry->user_count - i - 1) * sizeof(Profile));
            registry->user_count -= 1;
            break;
        }
    }
    return dropped;
}

Request *reg_find_request(Registry *registry, const char *rid) {
    for (int i = 0; i < registry->request_count; ++i) {
        if (strcmp(registry->requests[i].rid, rid) == 0) {
            return &registry->requests[i];
        }
    }
    return NULL;
}

StatusCode reg_add_request(Registry *registry, const Request *request) {
    if (reg_find_request(registry, request->rid) != NULL) {
        return ST_EXISTS;
    }
    if (registry->request_count >= SB_MAX_REQUESTS) {
        return ST_RANGE;
    }
    registry->requests[registry->request_count] = *request;
    registry->request_count += 1;
    return ST_OK;
}

Request *reg_pair_request(Registry *registry, const char *mentor, const char *mentee) {
    for (int i = 0; i < registry->request_count; ++i) {
        Request *request = &registry->requests[i];
        if (strcmp(request->mentor, mentor) == 0 && strcmp(request->mentee, mentee) == 0 &&
            (strcmp(request->status, REQUEST_PENDING) == 0 ||
             strcmp(request->status, REQUEST_ACCEPTED) == 0)) {
            return request;
        }
    }
    return NULL;
}

int64_t reg_status_count(const Registry *registry, const char *status) {
    int64_t count = 0;
    for (int i = 0; i < registry->request_count; ++i) {
        if (strcmp(registry->requests[i].status, status) == 0) {
            count += 1;
        }
    }
    return count;
}

int64_t reg_accepted_for(const Registry *registry, const char *uid) {
    int64_t count = 0;
    for (int i = 0; i < registry->request_count; ++i) {
        const Request *request = &registry->requests[i];
        if (strcmp(request->mentor, uid) == 0 &&
            strcmp(request->status, REQUEST_ACCEPTED) == 0) {
            count += 1;
        }
    }
    return count;
}

int64_t reg_declined_for(const Registry *registry, const char *uid) {
    int64_t count = 0;
    for (int i = 0; i < registry->request_count; ++i) {
        const Request *request = &registry->requests[i];
        if (strcmp(request->mentor, uid) == 0 &&
            strcmp(request->status, REQUEST_DECLINED) == 0) {
            count += 1;
        }
    }
    return count;
}

void reg_next_request_id(const Registry *registry, char *out, size_t cap) {
    int64_t highest = 0;
    for (int i = 0; i < registry->request_count; ++i) {
        const char *rid = registry->requests[i].rid;
        bool digits = rid[0] == 'R' && rid[1] != '\0';
        for (size_t j = 1; digits && rid[j] != '\0'; ++j) {
            if (!isdigit((unsigned char)rid[j])) {
                digits = false;
            }
        }
        if (digits) {
            int64_t value = strtoll(rid + 1, NULL, 10);
            if (value > highest) {
                highest = value;
            }
        }
    }
    snprintf(out, cap, "R%" PRId64, highest + 1);
}

StatusCode reg_snapshot(const Registry *registry, Snapshot *out) {
    memset(out, 0, sizeof(*out));
    out->user_count = registry->user_count;
    out->request_count = registry->request_count;
    if (out->user_count > 0) {
        out->users = malloc((size_t)out->user_count * sizeof(Profile));
        if (out->users == NULL) {
            return ST_EMPTY;
        }
        memcpy(out->users, registry->users, (size_t)out->user_count * sizeof(Profile));
    }
    if (out->request_count > 0) {
        out->requests = malloc((size_t)out->request_count * sizeof(Request));
        if (out->requests == NULL) {
            free(out->users);
            out->users = NULL;
            return ST_EMPTY;
        }
        memcpy(out->requests, registry->requests,
               (size_t)out->request_count * sizeof(Request));
    }
    return ST_OK;
}

void reg_restore(Registry *registry, const Snapshot *snap) {
    registry->user_count = snap->user_count;
    registry->request_count = snap->request_count;
    if (snap->user_count > 0) {
        memcpy(registry->users, snap->users, (size_t)snap->user_count * sizeof(Profile));
    }
    if (snap->request_count > 0) {
        memcpy(registry->requests, snap->requests,
               (size_t)snap->request_count * sizeof(Request));
    }
}

void snap_free(Snapshot *snap) {
    free(snap->users);
    free(snap->requests);
    snap->users = NULL;
    snap->requests = NULL;
    snap->user_count = 0;
    snap->request_count = 0;
}
