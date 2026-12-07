#include "common.h"

#include <string.h>

int64_t dom_total(const Module *module) {
    return module->loc + module->comments + module->blanks;
}

int64_t dom_density(const Module *module) {
    const int64_t total = dom_total(module);
    if (total <= 0) {
        return 0;
    }
    return (module->loc * 10000) / total;
}

SizeClass dom_size(int64_t loc) {
    if (loc == 0) {
        return SIZE_EMPTY;
    }
    if (loc <= 500) {
        return SIZE_SMALL;
    }
    if (loc <= 2000) {
        return SIZE_MEDIUM;
    }
    return SIZE_LARGE;
}

const char *dom_size_name(SizeClass status) {
    if (status == SIZE_EMPTY) {
        return "EMPTY";
    }
    if (status == SIZE_SMALL) {
        return "SMALL";
    }
    if (status == SIZE_MEDIUM) {
        return "MEDIUM";
    }
    return "LARGE";
}

bool dom_lang(const char *raw, char *out, size_t out_cap) {
    static const char *allowed[] = {
        "C", "CPP", "PY", "JS", "GO", "RS", "JAVA", "TS", "OTHER"
    };
    char upper[LANG_CAPACITY];
    const size_t length = strlen(raw);
    if (length == 0 || length >= LANG_CAPACITY || out_cap < LANG_CAPACITY) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        upper[index] = (char)toupper((unsigned char)raw[index]);
    }
    upper[length] = '\0';
    for (size_t index = 0; index < sizeof(allowed) / sizeof(allowed[0]); index += 1) {
        if (strcmp(upper, allowed[index]) == 0) {
            memcpy(out, upper, length + 1);
            return true;
        }
    }
    return false;
}

bool dom_make_module(const char *id, const char *lang, int64_t loc,
                     int64_t comments, int64_t blanks, int64_t deps,
                     Module *module) {
    char normalized[LANG_CAPACITY];
    if (!lex_valid_id(id) || !dom_lang(lang, normalized, sizeof(normalized))) {
        return false;
    }
    if (loc < 0 || comments < 0 || blanks < 0 || deps < 0 ||
        loc > FIELD_LIMIT || comments > FIELD_LIMIT ||
        blanks > FIELD_LIMIT || deps > FIELD_LIMIT) {
        return false;
    }
    memset(module, 0, sizeof(*module));
    memcpy(module->id, id, strlen(id) + 1);
    memcpy(module->lang, normalized, strlen(normalized) + 1);
    module->loc = loc;
    module->comments = comments;
    module->blanks = blanks;
    module->deps = deps;
    return true;
}
