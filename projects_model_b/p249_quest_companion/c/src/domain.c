#include "common.h"

static bool dom_is_category(const char *value) {
    return strcmp(value, "COMBAT") == 0 || strcmp(value, "EXPLORATION") == 0 ||
           strcmp(value, "PUZZLE") == 0 || strcmp(value, "SOCIAL") == 0 ||
           strcmp(value, "COLLECTION") == 0;
}

int64_t dom_progress(const Quest *quest) {
    return (quest->done * 10000) / quest->objectives;
}

int64_t dom_score(const Quest *quest) {
    return quest->difficulty * 1000 + dom_progress(quest);
}

void dom_tag_text(const Quest *quest, char out[64]) {
    size_t index;
    if (quest->tag_count == 0) {
        snprintf(out, 64, "-");
        return;
    }
    out[0] = '\0';
    for (index = 0; index < quest->tag_count; ++index) {
        if (index > 0) {
            strncat(out, ",", 63 - strlen(out));
        }
        strncat(out, quest->tags[index], 63 - strlen(out));
    }
}

StatusCode dom_canonical_status(int64_t done, int64_t objectives,
                                const char *requested, const char **out, ErrCode *err) {
    if (done == objectives) {
        *out = "COMPLETE";
        return ST_OK;
    }
    if (requested != NULL && strcmp(requested, "COMPLETE") == 0) {
        return fail_with(err, "STATE");
    }
    if (requested != NULL && strcmp(requested, "ACTIVE") != 0 &&
        strcmp(requested, "PAUSED") != 0) {
        return fail_with(err, "ENUM");
    }
    *out = requested == NULL ? "ACTIVE" : requested;
    return ST_OK;
}

StatusCode dom_validate(const Quest *quest, ErrCode *err) {
    if (quest->difficulty < 1 || quest->difficulty > 5) {
        return fail_with(err, "RANGE");
    }
    if (quest->objectives < 1 || quest->objectives > 20) {
        return fail_with(err, "RANGE");
    }
    if (quest->done < 0 || quest->done > quest->objectives) {
        return fail_with(err, "RANGE");
    }
    if (!dom_is_category(quest->category)) {
        return fail_with(err, "ENUM");
    }
    if (strcmp(quest->status, "ACTIVE") != 0 && strcmp(quest->status, "PAUSED") != 0 &&
        strcmp(quest->status, "COMPLETE") != 0) {
        return fail_with(err, "ENUM");
    }
    if (quest->done == quest->objectives && strcmp(quest->status, "COMPLETE") != 0) {
        return fail_with(err, "STATE");
    }
    if (quest->done < quest->objectives && strcmp(quest->status, "COMPLETE") == 0) {
        return fail_with(err, "STATE");
    }
    return ST_OK;
}
