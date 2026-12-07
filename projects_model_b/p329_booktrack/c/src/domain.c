#include "common.h"

StatusCode dom_profile(const char *user, const char *name, int64_t goal, Profile *out)
{
    if (strlen(user) > MAX_ID - 1 || strlen(name) > MAX_TITLE - 1 ||
        goal < 1 || goal > 1000000) {
        return ST_RANGE;
    }
    memset(out, 0, sizeof(*out));
    snprintf(out->user, sizeof(out->user), "%s", user);
    snprintf(out->name, sizeof(out->name), "%s", name);
    out->goal = goal;
    out->used = true;
    return ST_OK;
}

StatusCode dom_entry(const char *user, const char *book, const char *title,
                     int64_t total, int64_t pages, int status, Entry *out)
{
    if (strlen(user) > MAX_ID - 1 || strlen(book) > MAX_ID - 1 ||
        strlen(title) > MAX_TITLE - 1) {
        return ST_RANGE;
    }
    if (total < 1 || total > 1000000 || pages < 0 || pages > total) {
        return ST_RANGE;
    }
    if (status < 0 || status > 2) {
        return ST_RANGE;
    }
    if ((status == 2 && pages != total) || (status == 0 && pages != 0)) {
        return ST_RANGE;
    }
    memset(out, 0, sizeof(*out));
    snprintf(out->user, sizeof(out->user), "%s", user);
    snprintf(out->book, sizeof(out->book), "%s", book);
    snprintf(out->title, sizeof(out->title), "%s", title);
    out->total = total;
    out->pages = pages;
    out->status = status;
    out->used = true;
    return ST_OK;
}

StatusCode dom_parse_status(const char *text, int *status)
{
    if (strcmp(text, "want") == 0) {
        *status = 0;
        return ST_OK;
    }
    if (strcmp(text, "reading") == 0) {
        *status = 1;
        return ST_OK;
    }
    if (strcmp(text, "read") == 0) {
        *status = 2;
        return ST_OK;
    }
    return ST_STATE;
}

const char *dom_status_name(int status)
{
    if (status == 1) {
        return "reading";
    }
    if (status == 2) {
        return "read";
    }
    return "want";
}

int64_t dom_entry_pct(const Entry *entry)
{
    return (entry->pages * 100) / entry->total;
}
