#include "common.h"

static const char *DOM_LANGS[LANGS_TOTAL] = {"c", "cpp", "go", "java", "js", "py", "rs", "sql"};
static const char *DOM_SORTS[3] = {"score", "id", "size"};
static const char *DOM_ORDERS[2] = {"asc", "desc"};

static int dom_char_ok(char ch)
{
    bool lower = ch >= 'a' && ch <= 'z';
    bool digit = ch >= '0' && ch <= '9';
    return lower || digit || ch == '_' || ch == '-';
}

static int dom_member(const char *value, const char *const *table, int limit)
{
    for (int index = 0; index < limit; index++) {
        if (strcmp(value, table[index]) == 0) {
            return 1;
        }
    }
    return 0;
}

int dom_is_id(const char *value)
{
    size_t length;
    if (value == NULL) {
        return 0;
    }
    length = strlen(value);
    if (length < 1 || length > (size_t)ID_LEN_MAX) {
        return 0;
    }
    for (size_t index = 0; index < length; index++) {
        if (!dom_char_ok(value[index])) {
            return 0;
        }
    }
    return 1;
}

int dom_is_tag(const char *value)
{
    size_t length;
    if (value == NULL) {
        return 0;
    }
    length = strlen(value);
    if (length < 1 || length > (size_t)TAG_LEN_MAX) {
        return 0;
    }
    for (size_t index = 0; index < length; index++) {
        if (!dom_char_ok(value[index])) {
            return 0;
        }
    }
    return 1;
}

int dom_is_lang(const char *value)
{
    return value != NULL && dom_member(value, DOM_LANGS, LANGS_TOTAL);
}

int dom_is_sort(const char *value)
{
    return value != NULL && dom_member(value, DOM_SORTS, 3);
}

int dom_is_order(const char *value)
{
    return value != NULL && dom_member(value, DOM_ORDERS, 2);
}

int dom_parse_tags(const char *raw, Snippet *snip)
{
    char parts[TAGS_MAX][TAG_LEN_MAX + 1];
    const char *cursor;
    int count = 0;
    snip->tag_count = 0;
    if (raw == NULL || raw[0] == '\0') {
        return 0;
    }
    cursor = raw;
    while (1) {
        const char *comma = strchr(cursor, ',');
        size_t span = comma == NULL ? strlen(cursor) : (size_t)(comma - cursor);
        if (count >= TAGS_MAX || span == 0 || span > (size_t)TAG_LEN_MAX) {
            return 0;
        }
        memcpy(parts[count], cursor, span);
        parts[count][span] = '\0';
        if (!dom_is_tag(parts[count])) {
            return 0;
        }
        for (int other = 0; other < count; other++) {
            if (strcmp(parts[other], parts[count]) == 0) {
                return 0;
            }
        }
        count++;
        if (comma == NULL) {
            break;
        }
        cursor = comma + 1;
    }
    for (int index = 1; index < count; index++) {
        char hold[TAG_LEN_MAX + 1];
        int slot = index - 1;
        snprintf(hold, sizeof hold, "%s", parts[index]);
        while (slot >= 0 && strcmp(parts[slot], hold) > 0) {
            snprintf(parts[slot + 1], sizeof parts[slot + 1], "%s", parts[slot]);
            slot--;
        }
        snprintf(parts[slot + 1], sizeof parts[slot + 1], "%s", hold);
    }
    for (int index = 0; index < count; index++) {
        snprintf(snip->tags[index], sizeof snip->tags[index], "%s", parts[index]);
    }
    snip->tag_count = count;
    return 1;
}

void dom_join_tags(const Snippet *snip, char *buf, size_t cap)
{
    size_t used = 0;
    if (snip->tag_count == 0) {
        snprintf(buf, cap, "-");
        return;
    }
    buf[0] = '\0';
    for (int index = 0; index < snip->tag_count; index++) {
        if (index > 0 && used + 1 < cap) {
            buf[used] = ',';
            used++;
            buf[used] = '\0';
        }
        for (size_t mark = 0; snip->tags[index][mark] != '\0' && used + 1 < cap; mark++) {
            buf[used] = snip->tags[index][mark];
            used++;
            buf[used] = '\0';
        }
    }
}

void dom_stamp(const Snippet *snip, char *buf, size_t cap)
{
    char joined[TAG_LEN_MAX * TAGS_MAX + TAGS_MAX];
    dom_join_tags(snip, joined, sizeof joined);
    snprintf(buf, cap, "%s|%s|%" PRId64 "|%" PRId64 "|%s", snip->id, snip->lang, snip->score,
             snip->size, joined);
}

void dom_rank_row(const Snippet *snip, char *buf, size_t cap)
{
    snprintf(buf, cap, "%s|%" PRId64 "|%s", snip->id, snip->score, snip->lang);
}
