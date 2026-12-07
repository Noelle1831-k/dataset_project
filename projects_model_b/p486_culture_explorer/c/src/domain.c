#include "common.h"

static const char *MEDIA_VALUES[] = {"book", "music", "art", "film"};

bool dom_medium_ok(const char *value) {
    for (size_t index = 0; index < 4; index += 1) {
        if (strcmp(value, MEDIA_VALUES[index]) == 0) {
            return true;
        }
    }
    return false;
}

bool dom_parse_entity(char **args, int count, DomItem *out) {
    int64_t year = 0;
    int64_t score = 0;
    if (count != 6 || !lex_parse_i64(args[4], 1000, 2100, &year) ||
        !lex_parse_i64(args[5], 0, 100, &score)) {
        return false;
    }
    if (!dom_medium_ok(args[2]) || args[1][0] == '\0' || args[3][0] == '\0') {
        return false;
    }
    if (strlen(args[1]) >= TITLE_CAP || strlen(args[3]) >= CULTURE_CAP) {
        return false;
    }
    memset(out, 0, sizeof(*out));
    snprintf(out->id, ID_CAP, "%s", args[0]);
    snprintf(out->title, TITLE_CAP, "%s", args[1]);
    snprintf(out->medium, MEDIUM_CAP, "%s", args[2]);
    snprintf(out->culture, CULTURE_CAP, "%s", args[3]);
    out->year = year;
    out->score = score;
    return true;
}

void dom_format_item(const DomItem *item, char *buffer, size_t size) {
    snprintf(buffer, size, "ITEM %s|%s|%s|%s|%" PRId64 "|%" PRId64,
        item->id, item->title, item->medium, item->culture, item->year, item->score);
}
