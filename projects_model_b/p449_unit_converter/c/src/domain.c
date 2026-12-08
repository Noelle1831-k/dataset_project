#include "common.h"

StatusCode dom_create(Record *record, const char *id, const char *category,
                      const char *from, const char *to, int64_t factor,
                      int64_t offset)
{
    if (factor < 1 || factor > MAX_INT) {
        return ST_BAD_INT;
    }
    memset(record, 0, sizeof(*record));
    snprintf(record->id, MAX_NAME, "%s", id);
    snprintf(record->category, MAX_NAME, "%s", category);
    snprintf(record->from, MAX_NAME, "%s", from);
    snprintf(record->to, MAX_NAME, "%s", to);
    record->factor = factor;
    record->offset = offset;
    record->uses = 0;
    return ST_OK;
}

StatusCode dom_update(Record *record, bool has_factor, int64_t factor,
                      bool has_offset, int64_t offset)
{
    if (!has_factor && !has_offset) {
        return ST_BAD_SYNTAX;
    }
    if (has_factor && (factor < 1 || factor > MAX_INT)) {
        return ST_BAD_INT;
    }
    if (has_factor) {
        record->factor = factor;
    }
    if (has_offset) {
        record->offset = offset;
    }
    return ST_OK;
}

int64_t dom_convert(const Record *record, int64_t value)
{
    int64_t product = value * record->factor;
    int64_t magnitude = product < 0 ? -product : product;
    magnitude /= SCALE;
    int64_t quotient = product < 0 ? -magnitude : magnitude;
    return quotient + record->offset;
}
