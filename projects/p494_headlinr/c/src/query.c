#include "app.h"

Article *find_by_id(Store *st, const char *aid) {
    if (!store_has(st, aid)) {
        return NULL;
    }
    return store_get(st, aid);
}

int filter_ids(Store *st, const char *topic, const char *source, char ids[][TOKEN_SIZE], int cap) {
    int count = 0;
    int i = 0;
    for (i = 0; i < st->count && count < cap; i += 1) {
        const Article *art = &st->arts[i];
        if (topic != NULL && strcmp(art->topic, topic) != 0) {
            continue;
        }
        if (source != NULL && strcmp(art->source, source) != 0) {
            continue;
        }
        copy_str(ids[count], art->aid, TOKEN_SIZE);
        count += 1;
    }
    return count;
}

int list_rows(Store *st, const char *topic, const char *source, Row *out, int cap) {
    int count = 0;
    int i = 0;
    for (i = 0; i < st->count && count < cap; i += 1) {
        const Article *art = &st->arts[i];
        if (topic != NULL && strcmp(art->topic, topic) != 0) {
            continue;
        }
        if (source != NULL && strcmp(art->source, source) != 0) {
            continue;
        }
        copy_str(out[count].id, art->aid, FIELD_MAX);
        out[count].rel = relevance(st, art);
        count += 1;
    }
    return count;
}

int detail_lines(Store *st, const Article *art, char out[][OUT_LINE_MAX], int cap) {
    int count = 0;
    if (cap < 7) {
        return 0;
    }
    snprintf(out[count], OUT_LINE_MAX, "id=%s", art->aid);
    count += 1;
    snprintf(out[count], OUT_LINE_MAX, "topic=%s", art->topic);
    count += 1;
    snprintf(out[count], OUT_LINE_MAX, "source=%s", art->source);
    count += 1;
    snprintf(out[count], OUT_LINE_MAX, "score=%d", art->score);
    count += 1;
    snprintf(out[count], OUT_LINE_MAX, "words=%d", art->words);
    count += 1;
    snprintf(out[count], OUT_LINE_MAX, "book=%d", art->bookmarked);
    count += 1;
    snprintf(out[count], OUT_LINE_MAX, "rel=%d", relevance(st, art));
    count += 1;
    return count;
}

int count_bookmarked(const Store *st) {
    int total = 0;
    int i = 0;
    for (i = 0; i < st->count; i += 1) {
        if (st->arts[i].bookmarked) {
            total += 1;
        }
    }
    return total;
}
