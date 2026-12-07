#include "common.h"

static bool build_key_allowed(const char *key) {
    return strcmp(key, "id") == 0 || strcmp(key, "title") == 0 ||
           strcmp(key, "priority") == 0 || strcmp(key, "start") == 0 ||
           strcmp(key, "duration") == 0;
}

static bool update_key_allowed(const char *key) {
    return strcmp(key, "title") == 0 || strcmp(key, "priority") == 0 ||
           strcmp(key, "start") == 0 || strcmp(key, "duration") == 0 ||
           strcmp(key, "status") == 0;
}

static bool transition_allowed(TaskState from, TaskState to) {
    if (from == TS_PLANNED) {
        return true;
    }
    if (from == TS_DONE) {
        return to == TS_PLANNED || to == TS_DONE;
    }
    return to == TS_PLANNED || to == TS_SKIPPED;
}

bool dom_state_from(const char *text, TaskState *state) {
    if (strcmp(text, "PLANNED") == 0) {
        *state = TS_PLANNED;
        return true;
    }
    if (strcmp(text, "DONE") == 0) {
        *state = TS_DONE;
        return true;
    }
    if (strcmp(text, "SKIPPED") == 0) {
        *state = TS_SKIPPED;
        return true;
    }
    return false;
}

const char *dom_state_name(TaskState state) {
    if (state == TS_DONE) {
        return "DONE";
    }
    if (state == TS_SKIPPED) {
        return "SKIPPED";
    }
    return "PLANNED";
}

const char *dom_error_name(StatusCode code) {
    switch (code) {
        case ST_BAD_ARG:
            return "ARG";
        case ST_FORMAT:
            return "FORMAT";
        case ST_RANGE:
            return "RANGE";
        case ST_NOT_FOUND:
            return "NOT_FOUND";
        case ST_CONFLICT:
            return "CONFLICT";
        case ST_STATE:
            return "STATE";
        case ST_EMPTY:
            return "EMPTY";
        default:
            return "UNKNOWN_CMD";
    }
}

StatusCode dom_build_task(const Pairs *pairs, Task *out) {
    for (int index = 0; index < pairs->count; index++) {
        if (!build_key_allowed(pairs->items[index].key)) {
            return ST_BAD_ARG;
        }
    }
    const char *id = lex_pair_get(pairs, "id");
    const char *title = lex_pair_get(pairs, "title");
    if (id == NULL || title == NULL) {
        return ST_BAD_ARG;
    }
    if (!lex_valid_token(id, MAX_ID_LEN) ||
        !lex_valid_token(title, MAX_TITLE_LEN)) {
        return ST_BAD_ARG;
    }
    const char *names[3] = {"priority", "start", "duration"};
    int64_t values[3] = {0, 0, 0};
    for (int index = 0; index < 3; index++) {
        const char *text = lex_pair_get(pairs, names[index]);
        if (text == NULL || !lex_parse_uint(text, &values[index])) {
            return ST_FORMAT;
        }
    }
    if (values[0] < MIN_PRIORITY || values[0] > MAX_PRIORITY ||
        values[1] < MIN_START || values[1] > MAX_START ||
        values[2] < MIN_DURATION || values[2] > MAX_DURATION) {
        return ST_RANGE;
    }
    memset(out, 0, sizeof(Task));
    memcpy(out->id, id, strlen(id) + 1);
    memcpy(out->title, title, strlen(title) + 1);
    out->priority = (int)values[0];
    out->start = (int)values[1];
    out->duration = (int)values[2];
    out->status = TS_PLANNED;
    return ST_OK;
}

StatusCode dom_update_task(const Task *task, const Pairs *pairs, Task *out) {
    for (int index = 0; index < pairs->count; index++) {
        if (!update_key_allowed(pairs->items[index].key)) {
            return ST_BAD_ARG;
        }
    }
    if (pairs->count == 0) {
        return ST_BAD_ARG;
    }
    *out = *task;
    const char *title = lex_pair_get(pairs, "title");
    if (title != NULL) {
        if (!lex_valid_token(title, MAX_TITLE_LEN)) {
            return ST_BAD_ARG;
        }
        memcpy(out->title, title, strlen(title) + 1);
    }
    const char *names[3] = {"priority", "start", "duration"};
    int *fields[3] = {&out->priority, &out->start, &out->duration};
    for (int index = 0; index < 3; index++) {
        const char *text = lex_pair_get(pairs, names[index]);
        if (text == NULL) {
            continue;
        }
        int64_t value = 0;
        if (!lex_parse_uint(text, &value)) {
            return ST_FORMAT;
        }
        *fields[index] = (int)value;
    }
    if (out->priority < MIN_PRIORITY || out->priority > MAX_PRIORITY ||
        out->start < MIN_START || out->start > MAX_START ||
        out->duration < MIN_DURATION || out->duration > MAX_DURATION) {
        return ST_RANGE;
    }
    TaskState final_state = out->status;
    const char *status = lex_pair_get(pairs, "status");
    if (status != NULL) {
        if (!dom_state_from(status, &final_state)) {
            return ST_BAD_ARG;
        }
        if (!transition_allowed(task->status, final_state)) {
            return ST_STATE;
        }
        out->status = final_state;
    }
    bool moved = lex_pair_has(pairs, "priority") ||
                 lex_pair_has(pairs, "start") ||
                 lex_pair_has(pairs, "duration");
    if (moved && final_state != TS_PLANNED) {
        return ST_STATE;
    }
    return ST_OK;
}

bool dom_overlaps(const Task *first, const Task *second) {
    if (first->status != TS_PLANNED || second->status != TS_PLANNED) {
        return false;
    }
    return first->start < second->start + second->duration &&
           second->start < first->start + first->duration;
}
