#include "common.h"

const char *dom_status_line(StatusCode status) {
    switch (status) {
    case ST_SYNTAX:
        return "ERR SYNTAX";
    case ST_BAD_ARG:
        return "ERR ARG";
    case ST_RANGE:
        return "ERR RANGE";
    case ST_EXISTS:
        return "ERR EXISTS";
    case ST_NOT_FOUND:
        return "ERR NOT_FOUND";
    case ST_LIMIT:
        return "ERR LIMIT";
    case ST_UNKNOWN:
        return "ERR UNKNOWN";
    case ST_EMPTY:
        return "ERR EMPTY";
    case ST_OK:
        return "OK";
    }
    return "ERR ARG";
}

int dom_compare_text(const char *left, const char *right) {
    int comparison = strcmp(left, right);
    if (comparison < 0) {
        return -1;
    }
    if (comparison > 0) {
        return 1;
    }
    return 0;
}

int dom_direction(const char *order) {
    return strcmp(order, "asc") == 0 ? 1 : -1;
}

Activity dom_make_activity(const char *ident, const char *category, int64_t minutes) {
    Activity activity;
    strcpy(activity.ident, ident);
    strcpy(activity.category, category);
    activity.minutes = minutes;
    return activity;
}

void dom_format_row(const Activity *activity, char *buffer, size_t capacity) {
    snprintf(buffer, capacity, "ROW %s %s %" PRId64,
             activity->ident, activity->category, activity->minutes);
}
