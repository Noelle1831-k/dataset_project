#include "common.h"

static const char *REPORT_KEYS[] = {"nb"};

typedef struct {
    char tag[NC_TAG_MAX];
    int count;
} TagCount;

static int met_cmp_i64(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left == right) {
        return 0;
    }
    return left < right ? -1 : 1;
}

int met_report(Registry *reg, const Params *params, Output *out, char *err) {
    const Param *nb_param;
    Note *rows[NC_MAX_NOTES];
    int64_t words[NC_MAX_NOTES];
    static TagCount counts[NC_MAX_NOTES];
    int count = 0;
    int64_t nb_id = 0;
    bool scoped;
    int64_t total = 0;
    int64_t pinned_count = 0;
    int64_t mean;
    int64_t median;
    int tag_total = 0;
    int distinct = 0;
    char top_tag[NC_TAG_MAX] = "-";
    char label[32];
    char line[NC_LINE_MAX];
    int i;
    int j;
    if (lex_reject_unknown(params, REPORT_KEYS, 1, err) != 0) {
        return -1;
    }
    nb_param = lex_find(params, "nb");
    scoped = nb_param != NULL;
    if (scoped) {
        if (lex_decode_int(nb_param->value, &nb_id, err) != 0) {
            return -1;
        }
        if (reg_find_notebook(reg, nb_id) == NULL) {
            strcpy(err, "NO_NB");
            return -1;
        }
    }
    count = scoped ? reg_notes_in(reg, nb_id, rows, NC_MAX_NOTES)
                   : reg_live_notes(reg, rows, NC_MAX_NOTES);
    for (i = 0; i < count; i++) {
        total += rows[i]->words;
        words[i] = rows[i]->words;
        if (rows[i]->pinned == 1) {
            pinned_count++;
        }
        for (j = 0; j < rows[i]->tag_count; j++) {
            int slot = -1;
            int k;
            for (k = 0; k < tag_total; k++) {
                if (strcmp(counts[k].tag, rows[i]->tags[j]) == 0) {
                    slot = k;
                    break;
                }
            }
            if (slot >= 0) {
                counts[slot].count++;
            } else if (tag_total < NC_MAX_NOTES) {
                snprintf(counts[tag_total].tag, NC_TAG_MAX, "%s", rows[i]->tags[j]);
                counts[tag_total].count = 1;
                tag_total++;
            }
        }
    }
    if (count > 1) {
        qsort(words, (size_t)count, sizeof(int64_t), met_cmp_i64);
    }
    mean = count == 0 ? 0 : total / count;
    median = dom_lower_median(words, count);
    distinct = tag_total;
    if (tag_total > 0) {
        int best = 0;
        for (i = 1; i < tag_total; i++) {
            if (counts[i].count > counts[best].count) {
                best = i;
            } else if (counts[i].count == counts[best].count &&
                       strcmp(counts[i].tag, counts[best].tag) < 0) {
                best = i;
            }
        }
        snprintf(top_tag, sizeof(top_tag), "%s", counts[best].tag);
    }
    if (scoped) {
        snprintf(label, sizeof(label), "%lld", (long long)nb_id);
    } else {
        snprintf(label, sizeof(label), "ALL");
    }
    snprintf(line, sizeof(line),
             "OK REPORT nb=%s notes=%d words=%lld mean=%lld median=%lld "
             "pinned=%lld top_tag=%s ntags=%d rev=%lld",
             label, count, (long long)total, (long long)mean, (long long)median,
             (long long)pinned_count, top_tag, distinct, (long long)reg->rev);
    out_push(out, line);
    return 0;
}
