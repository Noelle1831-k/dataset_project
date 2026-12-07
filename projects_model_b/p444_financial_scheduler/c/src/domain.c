#include "common.h"

static bool in_list(const char *value, const char *const *items, int count)
{
    int index;
    for (index = 0; index < count; index += 1) {
        if (strcmp(value, items[index]) == 0) {
            return true;
        }
    }
    return false;
}

static bool copy_text(char *target, size_t capacity, const char *source)
{
    size_t length = strlen(source);
    if (length >= capacity) {
        return false;
    }
    memcpy(target, source, length + 1);
    return true;
}

static bool starts_letter(const char *text)
{
    char head = text[0];
    return (head >= 'a' && head <= 'z') || (head >= 'A' && head <= 'Z');
}

StatusCode dom_check_fields(const Entry *entry)
{
    static const char *const kinds[] = {"income", "expense"};
    static const char *const cycles[] = {"monthly", "once"};
    static const char *const statuses[] = {"active", "suspended"};
    if (!in_list(entry->kind, kinds, 2) || !in_list(entry->cycle, cycles, 2) ||
        !in_list(entry->status, statuses, 2)) {
        return ST_BAD_ARG;
    }
    if (entry->name[0] == '\0' || !starts_letter(entry->name)) {
        return ST_BAD_ARG;
    }
    if (entry->amount < 1 || entry->amount > 100000000LL) {
        return ST_RANGE;
    }
    if (entry->day < 1 || entry->day > 31) {
        return ST_RANGE;
    }
    if (strcmp(entry->cycle, "monthly") == 0 && entry->month != 0) {
        return ST_RANGE;
    }
    if (strcmp(entry->cycle, "once") == 0 && (entry->month < 1 || entry->month > 12)) {
        return ST_RANGE;
    }
    return ST_OK;
}

StatusCode dom_build_entry(const Entry *candidate, Entry *out)
{
    StatusCode code = dom_check_fields(candidate);
    if (code != ST_OK) {
        return code;
    }
    *out = *candidate;
    return ST_OK;
}

StatusCode dom_apply_patch(const Entry *entry, const char *field, const char *raw,
                           Entry *out)
{
    Entry patched = *entry;
    StatusCode code;
    if (strcmp(field, "name") != 0 && strcmp(field, "amount") != 0 &&
        strcmp(field, "day") != 0 && strcmp(field, "cycle") != 0 &&
        strcmp(field, "month") != 0 && strcmp(field, "status") != 0) {
        return ST_BAD_ARG;
    }
    if (strcmp(field, "name") == 0) {
        if (!lex_valid_name(raw) || !copy_text(patched.name, DOM_NAME_MAX + 1, raw)) {
            return ST_SYNTAX;
        }
    } else if (strcmp(field, "amount") == 0) {
        int64_t value = 0;
        code = lex_decode_int(raw, &value);
        if (code != ST_OK) {
            return code;
        }
        patched.amount = value;
    } else if (strcmp(field, "day") == 0) {
        int64_t value = 0;
        code = lex_decode_int(raw, &value);
        if (code != ST_OK) {
            return code;
        }
        patched.day = (int)value;
    } else if (strcmp(field, "month") == 0) {
        int64_t value = 0;
        code = lex_decode_int(raw, &value);
        if (code != ST_OK) {
            return code;
        }
        patched.month = (int)value;
    } else if (strcmp(field, "cycle") == 0) {
        if (!copy_text(patched.cycle, DOM_CYCLE_MAX, raw)) {
            return ST_BAD_ARG;
        }
    } else {
        if (!copy_text(patched.status, DOM_STATUS_MAX, raw)) {
            return ST_BAD_ARG;
        }
    }
    code = dom_check_fields(&patched);
    if (code != ST_OK) {
        return code;
    }
    *out = patched;
    return ST_OK;
}

bool dom_in_month_scope(const Entry *entry, int month)
{
    if (strcmp(entry->cycle, "monthly") == 0) {
        return true;
    }
    return entry->month == month;
}

void dom_render_entry(const Entry *entry, char *buffer, size_t capacity)
{
    snprintf(buffer, capacity,
             "id=%s kind=%s name=%s amount=%" PRId64 " day=%d cycle=%s month=%d status=%s",
             entry->id, entry->kind, entry->name, entry->amount, entry->day,
             entry->cycle, entry->month, entry->status);
}
