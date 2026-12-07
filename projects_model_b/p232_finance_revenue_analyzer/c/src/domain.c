#include "common.h"

static bool valid_word(const char *value)
{
    size_t length;
    if (value == NULL) {
        return false;
    }
    length = strlen(value);
    return length > 0 && length <= 32 &&
           strchr(value, '=') == NULL && strchr(value, ':') == NULL;
}

static bool valid_category(const char *category)
{
    return strcmp(category, "product") == 0 ||
           strcmp(category, "service") == 0 ||
           strcmp(category, "subscription") == 0 ||
           strcmp(category, "other") == 0;
}

void dom_init(Source *source, const char *id, const char *name,
              const char *category, int64_t target)
{
    memset(source, 0, sizeof(*source));
    strncpy(source->id, id, sizeof(source->id) - 1);
    strncpy(source->name, name, sizeof(source->name) - 1);
    strncpy(source->category, category, sizeof(source->category) - 1);
    source->target = target;
    source->revenue = 0;
}

StatusCode dom_build(const char *id, const char *name, const char *category,
                     int64_t target, Source *out)
{
    if (!valid_word(id) || !valid_word(name) || !valid_category(category)) {
        return ST_ARG;
    }
    if (target < 0 || target > 1000000000LL) {
        return ST_RANGE;
    }
    dom_init(out, id, name, category, target);
    return ST_OK;
}

void dom_clone(Source *dest, const Source *src)
{
    memcpy(dest, src, sizeof(*dest));
}

int64_t dom_attainment(const Source *source)
{
    if (source->target <= 0) {
        return 0;
    }
    return source->revenue * 10000LL / source->target;
}

bool dom_over_target(const Source *source)
{
    return source->revenue >= source->target;
}
