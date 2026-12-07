#include "common.h"

StatusCode dom_build(const Token *token, int64_t task_id, Task *out) {
    const char *allowed[] = {"title", "pri", "dur", "slot", "tag"};
    StatusCode status = lex_require(token, allowed, 5, 4);
    if (status != ST_OK) return status;
    memset(out, 0, sizeof(Task));
    out->id = task_id;
    if ((status = lex_clean(lex_get(token, "title"), 32, out->title, sizeof(out->title))) != ST_OK) return status;
    if ((status = lex_parse_uint(lex_get(token, "pri"), 1, 5, &out->pri)) != ST_OK) return status;
    if ((status = lex_parse_uint(lex_get(token, "dur"), 1, 1440, &out->duration)) != ST_OK) return status;
    if ((status = lex_parse_uint(lex_get(token, "slot"), 0, 1439, &out->slot)) != ST_OK) return status;
    const char *tag = lex_get(token, "tag");
    if (tag == NULL) tag = "general";
    if ((status = lex_clean(tag, 16, out->tag, sizeof(out->tag))) != ST_OK) return status;
    strcpy(out->status, "pending");
    return ST_OK;
}

StatusCode dom_update(Task *task, const Token *token, int *changed) {
    const char *allowed[] = {"title", "pri", "dur", "slot", "tag", "status"};
    StatusCode status = lex_require(token, allowed, 6, 1);
    if (status != ST_OK) return status;
    Task draft = *task;
    if (lex_get(token, "title") != NULL &&
        (status = lex_clean(lex_get(token, "title"), 32, draft.title, sizeof(draft.title))) != ST_OK) return status;
    if (lex_get(token, "pri") != NULL &&
        (status = lex_parse_uint(lex_get(token, "pri"), 1, 5, &draft.pri)) != ST_OK) return status;
    if (lex_get(token, "dur") != NULL &&
        (status = lex_parse_uint(lex_get(token, "dur"), 1, 1440, &draft.duration)) != ST_OK) return status;
    if (lex_get(token, "slot") != NULL &&
        (status = lex_parse_uint(lex_get(token, "slot"), 0, 1439, &draft.slot)) != ST_OK) return status;
    if (lex_get(token, "tag") != NULL &&
        (status = lex_clean(lex_get(token, "tag"), 16, draft.tag, sizeof(draft.tag))) != ST_OK) return status;
    if (lex_get(token, "status") != NULL) {
        strncpy(draft.status, lex_get(token, "status"), sizeof(draft.status) - 1);
        lex_lower(draft.status);
        if (strcmp(draft.status, "pending") != 0 && strcmp(draft.status, "done") != 0) return ST_BAD_ARG;
    }
    *task = draft;
    *changed = token->count;
    return ST_OK;
}

StatusCode dom_decode(const char *record, Task *out) {
    char copy[256];
    if (strlen(record) >= sizeof(copy)) return ST_SYNTAX;
    strcpy(copy, record);
    memset(out, 0, sizeof(Task));
    char *fields[7];
    int count = 0;
    char *cursor = copy;
    while (cursor != NULL && count < 7) {
        fields[count++] = cursor;
        cursor = strchr(cursor, '|');
        if (cursor != NULL) {
            *cursor = '\0';
            cursor += 1;
        }
    }
    if (count != 7 || cursor != NULL) return ST_SYNTAX;
    out->id = strtoll(fields[0], NULL, 10);
    out->pri = strtoll(fields[1], NULL, 10);
    out->duration = strtoll(fields[2], NULL, 10);
    out->slot = strtoll(fields[3], NULL, 10);
    strncpy(out->status, fields[4], sizeof(out->status) - 1);
    strncpy(out->tag, fields[5], sizeof(out->tag) - 1);
    strncpy(out->title, fields[6], sizeof(out->title) - 1);
    return ST_OK;
}

StatusCode dom_line(const Task *task, char *out, size_t capacity) {
    int written = snprintf(out, capacity, "TASK id=%" PRId64 " pri=%" PRId64
        " dur=%" PRId64 " slot=%" PRId64 " status=%s tag=%s title=%s",
        task->id, task->pri, task->duration, task->slot,
        task->status, task->tag, task->title);
    return written >= 0 && (size_t)written < capacity ? ST_OK : ST_LIMIT;
}

StatusCode dom_encode(const Task *task, char *out, size_t capacity) {
    int written = snprintf(out, capacity, "%" PRId64 "|%" PRId64 "|%" PRId64
        "|%" PRId64 "|%s|%s|%s", task->id, task->pri, task->duration,
        task->slot, task->status, task->tag, task->title);
    return written >= 0 && (size_t)written < capacity ? ST_OK : ST_LIMIT;
}
