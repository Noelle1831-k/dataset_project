#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static int compare_leaders(const void *left, const void *right) {
    const Track *a = *(const Track *const *)left;
    const Track *b = *(const Track *const *)right;
    if (a->complexity != b->complexity) {
        return a->complexity > b->complexity ? -1 : 1;
    }
    if (a->tension != b->tension) {
        return a->tension > b->tension ? -1 : 1;
    }
    return strcmp(a->ident, b->ident);
}

void met_print_track(const Track *track) {
    char progression[256];
    dom_progression_text(track, progression, sizeof(progression));
    printf("TRACK id=%s key=%s mode=%s len=%d tension=%" PRId64
           " complexity=%" PRId64 " density=%" PRId64 " chords=%s\n",
           track->ident, track->key, track->mode, track->length, track->tension,
           track->complexity, track->density, progression);
}

int64_t met_mean(const int64_t *values, int count) {
    int64_t total = 0;
    if (count <= 0) {
        return 0;
    }
    for (int i = 0; i < count; ++i) {
        total += values[i];
    }
    return total / count;
}

int64_t met_median(const int64_t *values, int count) {
    int64_t ordered[MAX_TRACKS];
    if (count <= 0) {
        return 0;
    }
    memcpy(ordered, values, (size_t)count * sizeof(int64_t));
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_i64);
    if (count % 2 == 1) {
        return ordered[count / 2];
    }
    return (ordered[count / 2 - 1] + ordered[count / 2]) / 2;
}

static void print_metric(const char *label, const int64_t *values, int count) {
    int64_t low;
    int64_t high;
    if (count <= 0) {
        printf("%s mean=0 median=0 min=0 max=0\n", label);
        return;
    }
    low = values[0];
    high = values[0];
    for (int i = 1; i < count; ++i) {
        if (values[i] < low) {
            low = values[i];
        }
        if (values[i] > high) {
            high = values[i];
        }
    }
    printf("%s mean=%" PRId64 " median=%" PRId64 " min=%" PRId64 " max=%" PRId64 "\n",
           label, met_mean(values, count), met_median(values, count), low, high);
}

StatusCode met_report(const Registry *reg, const ParsedLine *parsed) {
    StatusCode status;
    static const char *REPORT_KEYS[] = {"top"};
    int64_t top = 3;
    int64_t lengths[MAX_TRACKS];
    int64_t tensions[MAX_TRACKS];
    int64_t complexities[MAX_TRACKS];
    int64_t qualities[7] = {0, 0, 0, 0, 0, 0, 0};
    const Track *leaders[MAX_TRACKS];
    int64_t total_chords = 0;
    int major;
    int minor;
    int limit;
    status = lex_reject_unknown(parsed, REPORT_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    if (lex_has(parsed, "top")) {
        status = lex_parse_int64(lex_value(parsed, "top"), 0, 10, &top);
        if (status != ST_OK) {
            return status;
        }
    }
    for (int i = 0; i < reg->count; ++i) {
        const Track *track = &reg->tracks[i];
        lengths[i] = track->length;
        tensions[i] = track->tension;
        complexities[i] = track->complexity;
        total_chords += track->length;
        leaders[i] = track;
        for (int j = 0; j < track->length; ++j) {
            int index = dom_quality_index(track->chords[j].quality);
            if (index >= 0) {
                qualities[index] += 1;
            }
        }
    }
    reg_counters(reg, &major, &minor);
    printf("REPORT tracks=%d chords=%" PRId64 " major=%d minor=%d\n",
           reg->count, total_chords, major, minor);
    print_metric("LENGTH", lengths, reg->count);
    print_metric("TENSION", tensions, reg->count);
    print_metric("COMPLEXITY", complexities, reg->count);
    printf("QUALITY");
    for (int i = 0; i < 7; ++i) {
        printf(" %s=%" PRId64, dom_quality_name(i), qualities[i]);
    }
    printf("\n");
    qsort(leaders, (size_t)reg->count, sizeof(const Track *), compare_leaders);
    limit = reg->count;
    if (top < limit) {
        limit = (int)top;
    }
    for (int i = 0; i < limit; ++i) {
        printf("TOP %d id=%s complexity=%" PRId64 "\n",
               i + 1, leaders[i]->ident, leaders[i]->complexity);
    }
    return ST_OK;
}
