#include "common.h"

const char *dom_status_text(MeetingStatus status)
{
    if (status == MST_HELD) {
        return "held";
    }
    if (status == MST_CLOSED) {
        return "closed";
    }
    return "draft";
}

StatusCode dom_status_parse(const char *text, MeetingStatus *out)
{
    if (strcmp(text, "draft") == 0) {
        *out = MST_DRAFT;
        return ST_OK;
    }
    if (strcmp(text, "held") == 0) {
        *out = MST_HELD;
        return ST_OK;
    }
    if (strcmp(text, "closed") == 0) {
        *out = MST_CLOSED;
        return ST_OK;
    }
    return ST_BAD_ARG;
}

int64_t dom_score(const Record *record)
{
    return (600 * record->actions + 400 * record->decisions + 25 * record->attendees) *
           1000 / (record->duration + 30);
}

int64_t dom_density(const Record *record)
{
    return record->actions * 10000 / record->duration;
}

static void dom_date_text(int64_t date, char out[9])
{
    snprintf(out, 9, "%08" PRId64, date);
}

void dom_format_row(const Record *record, char *out, size_t capacity)
{
    char date_buffer[9];
    dom_date_text(record->date, date_buffer);
    snprintf(out, capacity,
             "ROW id=%s title=%s dept=%s owner=%s date=%s duration=%" PRId64
             " attendees=%" PRId64 " actions=%" PRId64 " decisions=%" PRId64
             " status=%s version=%" PRId64 " score=%" PRId64,
             record->id, record->title, record->dept, record->owner, date_buffer,
             record->duration, record->attendees, record->actions, record->decisions,
             dom_status_text(record->status), record->version, dom_score(record));
}

void dom_format_detail(const Record *record, char *out, size_t capacity)
{
    char date_buffer[9];
    dom_date_text(record->date, date_buffer);
    snprintf(out, capacity,
             "id=%s title=%s dept=%s owner=%s date=%s duration=%" PRId64
             " attendees=%" PRId64 " actions=%" PRId64 " decisions=%" PRId64
             " status=%s version=%" PRId64,
             record->id, record->title, record->dept, record->owner, date_buffer,
             record->duration, record->attendees, record->actions,
             record->decisions, dom_status_text(record->status), record->version);
}

static StatusCode dom_store_name(char *target, size_t maximum, const char *value)
{
    const char *validated = NULL;
    StatusCode status = lex_valid_name(value, maximum, &validated);
    if (status != ST_OK) {
        return status;
    }
    strncpy(target, validated, maximum);
    target[maximum] = '\0';
    return ST_OK;
}

StatusCode dom_assign_field(Record *record, const char *key, const char *value)
{
    if (strcmp(key, "id") == 0) {
        return dom_store_name(record->id, 16, value);
    }
    if (strcmp(key, "title") == 0) {
        return dom_store_name(record->title, 32, value);
    }
    if (strcmp(key, "dept") == 0) {
        return dom_store_name(record->dept, 24, value);
    }
    if (strcmp(key, "owner") == 0) {
        return dom_store_name(record->owner, 24, value);
    }
    if (strcmp(key, "date") == 0) {
        return lex_parse_date(value, &record->date);
    }
    if (strcmp(key, "duration") == 0) {
        return lex_parse_int(value, 1, 1440, &record->duration);
    }
    if (strcmp(key, "attendees") == 0) {
        return lex_parse_int(value, 1, 500, &record->attendees);
    }
    if (strcmp(key, "actions") == 0) {
        return lex_parse_int(value, 0, 100000, &record->actions);
    }
    if (strcmp(key, "decisions") == 0) {
        return lex_parse_int(value, 0, 100000, &record->decisions);
    }
    if (strcmp(key, "status") == 0) {
        return dom_status_parse(value, &record->status);
    }
    return ST_BAD_ARG;
}

static bool dom_register_key(const char *key)
{
    static const char *keys[] = {
        "id", "title", "dept", "date", "duration", "attendees",
        "owner", "actions", "decisions"
    };
    size_t index;
    for (index = 0; index < sizeof(keys) / sizeof(keys[0]); ++index) {
        if (strcmp(key, keys[index]) == 0) {
            return true;
        }
    }
    return false;
}

StatusCode dom_build_record(const Args *args, Record *out)
{
    static const char *required[] = {
        "id", "title", "dept", "date", "duration", "attendees"
    };
    static const char *optional[] = {"owner", "actions", "decisions"};
    int index;
    StatusCode status;
    memset(out, 0, sizeof(*out));
    for (index = 0; index < args->count; ++index) {
        if (!dom_register_key(args->items[index].key)) {
            return ST_BAD_ARG;
        }
    }
    for (size_t need = 0; need < sizeof(required) / sizeof(required[0]); ++need) {
        if (!args_has(args, required[need])) {
            return ST_BAD_ARG;
        }
    }
    strcpy(out->owner, "na");
    for (size_t need = 0; need < sizeof(required) / sizeof(required[0]); ++need) {
        const char *value = args_get(args, required[need]);
        status = dom_assign_field(out, required[need], value);
        if (status != ST_OK) {
            return status;
        }
    }
    for (size_t opt = 0; opt < sizeof(optional) / sizeof(optional[0]); ++opt) {
        const char *value = args_get(args, optional[opt]);
        if (value != NULL) {
            status = dom_assign_field(out, optional[opt], value);
            if (status != ST_OK) {
                return status;
            }
        }
    }
    out->status = MST_DRAFT;
    out->version = 1;
    return ST_OK;
}

StatusCode dom_apply_update(const Record *base, const Args *args, Record *out)
{
    static const char *mutable_keys[] = {
        "title", "dept", "owner", "date", "duration", "attendees",
        "actions", "decisions", "status"
    };
    int index;
    StatusCode status;
    if (base->status == MST_CLOSED) {
        return ST_LOCKED;
    }
    if (args->count == 0) {
        return ST_BAD_ARG;
    }
    *out = *base;
    for (index = 0; index < args->count; ++index) {
        const char *key = args->items[index].key;
        bool allowed = false;
        if (strcmp(key, "id") == 0) {
            return ST_BAD_ARG;
        }
        for (size_t candidate = 0; candidate < sizeof(mutable_keys) / sizeof(mutable_keys[0]); ++candidate) {
            if (strcmp(key, mutable_keys[candidate]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            return ST_BAD_ARG;
        }
        status = dom_assign_field(out, key, args->items[index].value);
        if (status != ST_OK) {
            return status;
        }
    }
    if (out->status != base->status) {
        bool legal = (base->status == MST_DRAFT && out->status == MST_HELD) ||
                     (base->status == MST_HELD && out->status == MST_CLOSED);
        if (!legal) {
            return ST_TRANSITION;
        }
    } else if (args_has(args, "status")) {
        return ST_TRANSITION;
    }
    out->version = base->version + 1;
    return ST_OK;
}
