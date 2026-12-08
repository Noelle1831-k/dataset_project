#include "common.h"

StatusCode dom_parse_title(const char *text, char *out)
{
    size_t i = 0;
    size_t length = strlen(text);
    if (length == 0 || length >= TITLE_CAP) {
        return ST_BAD_ARG;
    }
    for (i = 0; i < length; ++i) {
        char ch = text[i];
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return ST_BAD_ARG;
        }
    }
    snprintf(out, TITLE_CAP, "%s", text);
    return ST_OK;
}

StatusCode dom_parse_category(const char *text, char *out)
{
    if (strcmp(text, "WORK") != 0 && strcmp(text, "PERSONAL") != 0 &&
        strcmp(text, "HEALTH") != 0 && strcmp(text, "STUDY") != 0) {
        return ST_BAD_ARG;
    }
    snprintf(out, CATEGORY_CAP, "%s", text);
    return ST_OK;
}

StatusCode dom_parse_status(const char *text, char *out)
{
    if (strcmp(text, "PENDING") != 0 && strcmp(text, "PLANNED") != 0) {
        return ST_BAD_ARG;
    }
    snprintf(out, STATUS_CAP, "%s", text);
    return ST_OK;
}

StatusCode dom_build_task(const LexLine *line, Task *out)
{
    const char *title = lex_find(line, "title");
    const char *category = lex_find(line, "cat");
    const char *id = lex_find(line, "id");
    const char *priority = lex_find(line, "priority");
    const char *duration = lex_find(line, "duration");
    const char *deadline = lex_find(line, "deadline");
    StatusCode status;
    memset(out, 0, sizeof(*out));
    status = lex_parse_i64(id == NULL ? "" : id, 1, 999999, &out->id);
    if (status != ST_OK) return status;
    status = dom_parse_title(title == NULL ? "" : title, out->title);
    if (status != ST_OK) return status;
    status = dom_parse_category(category == NULL ? "" : category, out->category);
    if (status != ST_OK) return status;
    status = lex_parse_i64(priority == NULL ? "" : priority, 0, 100, &out->priority);
    if (status != ST_OK) return status;
    status = lex_parse_i64(duration == NULL ? "" : duration, 1, 480, &out->duration);
    if (status != ST_OK) return status;
    status = lex_parse_i64(deadline == NULL ? "" : deadline, 0, 1440, &out->deadline);
    if (status != ST_OK) return status;
    snprintf(out->status, STATUS_CAP, "PENDING");
    out->start = -1;
    return ST_OK;
}

StatusCode dom_decode_update(const char *key, const char *value, UpdateValue *out)
{
    StatusCode status = ST_OK;
    memset(out, 0, sizeof(*out));
    if (strcmp(key, "priority") == 0) {
        out->numeric = true;
        status = lex_parse_i64(value, 0, 100, &out->number);
    } else if (strcmp(key, "duration") == 0) {
        out->numeric = true;
        status = lex_parse_i64(value, 1, 480, &out->number);
    } else if (strcmp(key, "deadline") == 0) {
        out->numeric = true;
        status = lex_parse_i64(value, 0, 1440, &out->number);
    } else if (strcmp(key, "title") == 0) {
        status = dom_parse_title(value, out->text);
    } else if (strcmp(key, "cat") == 0) {
        status = dom_parse_category(value, out->text);
    } else if (strcmp(key, "status") == 0) {
        status = dom_parse_status(value, out->text);
    } else {
        return ST_BAD_ARG;
    }
    return status;
}

StatusCode dom_assign_field(Task *task, const char *key, const UpdateValue *value)
{
    if (strcmp(key, "title") == 0) {
        snprintf(task->title, TITLE_CAP, "%s", value->text);
    } else if (strcmp(key, "cat") == 0) {
        snprintf(task->category, CATEGORY_CAP, "%s", value->text);
    } else if (strcmp(key, "status") == 0) {
        snprintf(task->status, STATUS_CAP, "%s", value->text);
        if (strcmp(value->text, "PENDING") == 0) {
            task->start = -1;
        }
    } else if (strcmp(key, "priority") == 0) {
        task->priority = value->number;
    } else if (strcmp(key, "duration") == 0) {
        task->duration = value->number;
    } else if (strcmp(key, "deadline") == 0) {
        task->deadline = value->number;
    } else {
        return ST_BAD_ARG;
    }
    return ST_OK;
}
