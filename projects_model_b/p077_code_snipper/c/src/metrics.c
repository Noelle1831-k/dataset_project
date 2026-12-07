#include "common.h"

int met_format_snippet(const Snippet *snippet, char *out, size_t cap) {
    const char *tags = snippet->tags[0] == '\0' ? "-" : snippet->tags;
    return snprintf(out, cap, "SNIP id=%" PRId64 " lang=%s quality=%d lines=%" PRId64
                    " title=%s tags=%s",
                    snippet->id, snippet->lang, snippet->quality, snippet->lines,
                    snippet->title, tags);
}

int met_format_rank(int position, const Snippet *snippet, char *out, size_t cap) {
    return snprintf(out, cap, "RANK pos=%d id=%" PRId64 " quality=%d lines=%" PRId64
                    " title=%s",
                    position, snippet->id, snippet->quality, snippet->lines, snippet->title);
}

static int compare_tags(const void *left, const void *right) {
    return strcmp((const char *)left, (const char *)right);
}

static int tag_union_count(const Snippet *items, int count) {
    if (count <= 0) {
        return 0;
    }
    char *storage = malloc((size_t)count * MAX_TAGS * TAG_NAME_CAP);
    if (storage == NULL) {
        return 0;
    }
    int used = 0;
    for (int index = 0; index < count; ++index) {
        char tags[MAX_TAGS][TAG_NAME_CAP];
        const int tag_count = dom_split_tags(items[index].tags, tags, MAX_TAGS);
        for (int slot = 0; slot < tag_count; ++slot) {
            memcpy(storage + (size_t)used * TAG_NAME_CAP, tags[slot], TAG_NAME_CAP);
            ++used;
        }
    }
    qsort(storage, (size_t)used, TAG_NAME_CAP, compare_tags);
    int unique = 0;
    for (int index = 0; index < used; ++index) {
        if (index == 0 ||
            strcmp(storage + (size_t)index * TAG_NAME_CAP,
                   storage + (size_t)(index - 1) * TAG_NAME_CAP) != 0) {
            ++unique;
        }
    }
    free(storage);
    return unique;
}

int met_report(const Snippet *items, int count, const char *lang, char *out, size_t cap) {
    int qualities[SNIPPET_CAP];
    char languages[16][LANG_CAP];
    int lang_count = 0;
    int64_t total = 0;
    int64_t low = 0;
    int64_t high = 0;
    for (int index = 0; index < count; ++index) {
        qualities[index] = items[index].quality;
        total += items[index].quality;
        if (items[index].quality < 40) ++low;
        if (items[index].quality >= 75) ++high;
        bool seen = false;
        for (int slot = 0; slot < lang_count; ++slot) {
            if (strcmp(languages[slot], items[index].lang) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen && lang_count < 16) {
            memcpy(languages[lang_count], items[index].lang, LANG_CAP);
            ++lang_count;
        }
    }
    for (int left = 0; left < count; ++left) {
        for (int right = left + 1; right < count; ++right) {
            if (qualities[left] > qualities[right]) {
                const int swap = qualities[left];
                qualities[left] = qualities[right];
                qualities[right] = swap;
            }
        }
    }
    int64_t average = 0;
    int64_t median = 0;
    int64_t p90 = 0;
    if (count > 0) {
        average = total / count;
        const int middle = count / 2;
        if (count % 2 == 1) {
            median = qualities[middle];
        } else {
            median = ((int64_t)qualities[middle - 1] + qualities[middle]) / 2;
        }
        const int rank = (int)((90LL * count + 99) / 100);
        p90 = qualities[rank - 1];
    }
    const int tags = tag_union_count(items, count);
    int written = snprintf(out, cap, "REPORT total=%d langs=%d tags=%d avg_q=%" PRId64
                           " median_q=%" PRId64 " p90_q=%" PRId64 " low=%" PRId64
                           " high=%" PRId64,
                           count, lang_count, tags, average, median, p90, low, high);
    if (lang != NULL) {
        written += snprintf(out + written, cap > (size_t)written ? cap - (size_t)written : 0,
                            " lang=%s", lang);
    }
    return written;
}
