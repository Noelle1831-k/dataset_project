#include "common.h"

const char *dom_status_name(StatusCode code)
{
    switch (code) {
    case ST_OK:
        return "OK";
    case ST_BAD_ARG:
        return "BAD_ARG";
    case ST_NOT_FOUND:
        return "NOT_FOUND";
    case ST_EMPTY:
        return "EMPTY";
    case ST_DUP_ID:
        return "DUP_ID";
    case ST_LIMIT:
        return "LIMIT";
    default:
        return "SYNTAX";
    }
}

StatusCode dom_make_entry(const char *sid, const char *patient, const char *symptom,
                          int64_t severity, int64_t duration, DomEntry *out)
{
    if (severity < SEV_MIN || severity > SEV_MAX) {
        return ST_BAD_ARG;
    }
    if (duration < 0 || duration > DUR_MAX) {
        return ST_BAD_ARG;
    }
    memset(out, 0, sizeof(*out));
    strcpy(out->sid, sid);
    strcpy(out->patient, patient);
    strcpy(out->symptom, symptom);
    out->severity = severity;
    out->duration = duration;
    out->rev = 1;
    return ST_OK;
}

DomEntry dom_restore(const DomEntry *src)
{
    DomEntry entry = *src;
    return entry;
}

void dom_render_entry(const DomEntry *entry, char *out, size_t cap)
{
    snprintf(out, cap, "ITEM %s %s %s %" PRId64 " %" PRId64 " %" PRId64,
             entry->sid, entry->patient, entry->symptom,
             entry->severity, entry->duration, entry->rev);
}

bool dom_is_high(int64_t severity)
{
    return severity >= HIGH_SEV;
}
