#include "app.h"

static const char *LANGS[] = {"py", "js", "cpp", "c", "go", "rs", "java", "sh"};

int median_of(const int *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int ordered[CAPACITY];
    for (int i = 0; i < count; i++) {
        ordered[i] = values[i];
    }
    for (int i = 1; i < count; i++) {
        int value = ordered[i];
        int j = i - 1;
        while (j >= 0 && ordered[j] > value) {
            ordered[j + 1] = ordered[j];
            j--;
        }
        ordered[j + 1] = value;
    }
    int mid = count / 2;
    if (count % 2 == 1) {
        return ordered[mid];
    }
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

static int collect_tags(Store *store, char tags[][MAX_TAG_LEN + 1]) {
    int total = 0;
    for (int i = 0; i < store->count; i++) {
        Snippet *snippet = &store->items[i];
        for (int t = 0; t < snippet->tag_count; t++) {
            int found = 0;
            for (int j = 0; j < total; j++) {
                if (strcmp(tags[j], snippet->tags[t]) == 0) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                strcpy(tags[total], snippet->tags[t]);
                total++;
            }
        }
    }
    return total;
}

static int distinct_langs(Store *store) {
    int found = 0;
    for (int l = 0; l < 8; l++) {
        int seen = 0;
        for (int i = 0; i < store->count; i++) {
            if (strcmp(store->items[i].lang, LANGS[l]) == 0) {
                seen = 1;
                break;
            }
        }
        if (seen) {
            found++;
        }
    }
    return found;
}

void stats_rows(Store *store, char rows[][ROW_MAX], int *count) {
    int total = store_count(store);
    int line_total = 0;
    int rev_total = 0;
    int score_total = 0;
    int untagged = 0;
    int counts[CAPACITY];
    char tags[CAPACITY][MAX_TAG_LEN + 1];
    for (int i = 0; i < total; i++) {
        Snippet *snippet = &store->items[i];
        counts[i] = snippet_line_count(snippet);
        line_total += counts[i];
        rev_total += snippet->revs;
        score_total += snippet_score(snippet);
        if (snippet->tag_count == 0) {
            untagged++;
        }
    }
    int mean = 0;
    if (total > 0) {
        mean = line_total / total;
    }
    int largest = 0;
    int smallest = 0;
    if (total > 0) {
        largest = counts[0];
        smallest = counts[0];
        for (int i = 1; i < total; i++) {
            if (counts[i] > largest) {
                largest = counts[i];
            }
            if (counts[i] < smallest) {
                smallest = counts[i];
            }
        }
    }
    int tag_total = collect_tags(store, tags);
    *count = 0;
    snprintf(rows[*count], ROW_MAX, "snippets|%d", total);
    (*count)++;
    snprintf(rows[*count], ROW_MAX, "lines|%d", line_total);
    (*count)++;
    snprintf(rows[*count], ROW_MAX, "mean_lines|%d", mean);
    (*count)++;
    snprintf(rows[*count], ROW_MAX, "median_lines|%d", median_of(counts, total));
    (*count)++;
    snprintf(rows[*count], ROW_MAX, "max_lines|%d", largest);
    (*count)++;
    snprintf(rows[*count], ROW_MAX, "min_lines|%d", smallest);
    (*count)++;
    snprintf(rows[*count], ROW_MAX, "tags|%d", tag_total);
    (*count)++;
    snprintf(rows[*count], ROW_MAX, "untagged|%d", untagged);
    (*count)++;
    snprintf(rows[*count], ROW_MAX, "langs|%d", distinct_langs(store));
    (*count)++;
    snprintf(rows[*count], ROW_MAX, "revisions|%d", rev_total);
    (*count)++;
    snprintf(rows[*count], ROW_MAX, "score|%d", score_total);
    (*count)++;
}

void report_rows(Store *store, char rows[][ROW_MAX], int *count) {
    char ranked[CAPACITY][ROW_MAX];
    int ranked_count = 0;
    stats_rows(store, rows, count);
    rank_rows(store, store_count(store), "score", ranked, &ranked_count);
    for (int i = 0; i < ranked_count && i < 3; i++) {
        int pos = 0;
        char sid[MAX_ID_LEN + 1];
        if (sscanf(ranked[i], "%d|%16[^|]", &pos, sid) != 2) {
            continue;
        }
        snprintf(rows[*count], ROW_MAX, "top%d|%s", pos, sid);
        (*count)++;
    }
}
