#include "common.h"

bool srch_matches(const Summary *record, const Criteria *criteria)
{
    if (criteria->has_category &&
        strcmp(record->category, criteria->category) != 0) {
        return false;
    }
    if (criteria->has_term) {
        char lowered[QS_TITLE_MAX + 1];
        size_t len = strlen(record->title);
        for (size_t i = 0; i < len; i++) {
            lowered[i] = (char)tolower((unsigned char)record->title[i]);
        }
        lowered[len] = '\0';
        if (strstr(lowered, criteria->term) == NULL) {
            return false;
        }
    }
    if (criteria->has_min_rating && record->rating < criteria->min_rating) {
        return false;
    }
    if (criteria->has_max_rating && record->rating > criteria->max_rating) {
        return false;
    }
    if (criteria->has_min_minutes && record->minutes < criteria->min_minutes) {
        return false;
    }
    if (criteria->has_max_minutes && record->minutes > criteria->max_minutes) {
        return false;
    }
    return true;
}

int srch_order_compare(const Summary *left, const Summary *right)
{
    if (left->rating != right->rating) {
        return left->rating > right->rating ? -1 : 1;
    }
    if (left->minutes != right->minutes) {
        return left->minutes < right->minutes ? -1 : 1;
    }
    return strcmp(left->sid, right->sid);
}

static int srch_qsort_cmp(const void *left, const void *right)
{
    return srch_order_compare((const Summary *)left, (const Summary *)right);
}

int srch_filter(const Summary *records, int count, const Criteria *criteria,
                Summary *out, int cap)
{
    int kept = 0;
    for (int i = 0; i < count; i++) {
        if (srch_matches(&records[i], criteria) && kept < cap) {
            out[kept] = records[i];
            kept++;
        }
    }
    qsort(out, (size_t)kept, sizeof(Summary), srch_qsort_cmp);
    return kept;
}

int srch_leaderboard(const Summary *records, int count, int limit,
                     Summary *out, int cap)
{
    int total = 0;
    for (int i = 0; i < count && total < cap; i++) {
        out[total] = records[i];
        total++;
    }
    qsort(out, (size_t)total, sizeof(Summary), srch_qsort_cmp);
    if (limit < total) {
        total = limit;
    }
    return total;
}
