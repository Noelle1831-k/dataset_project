#include "common.h"

static const char *const kLangs[4] = {"PY", "JS", "CPP", "C"};
static const char *const kClasses[5] = {"LINEAR", "LOGLINEAR", "QUADRATIC",
                                        "CUBIC", "EXPONENTIAL"};
static const char *const kSorts[4] = {"id", "eff", "time", "space"};
static const char *const kMetrics[3] = {"eff", "time", "space"};
static const char *const kFields[4] = {"time", "space", "loops", "depth"};
static const int64_t kLow[4] = {1, 0, 0, 0};
static const int64_t kHigh[4] = {2000000000LL, 1000000000LL, 12, 32};

static int dom_index_of(const char *value, const char *const *table, int count)
{
    for (int i = 0; i < count; i++) {
        if (strcmp(value, table[i]) == 0) {
            return i;
        }
    }
    return -1;
}

int dom_field_index(const char *name)
{
    return dom_index_of(name, kFields, 4);
}

int dom_lang_index(const char *value)
{
    return dom_index_of(value, kLangs, 4);
}

int dom_class_index(const char *value)
{
    return dom_index_of(value, kClasses, 5);
}

int dom_sort_index(const char *value)
{
    return dom_index_of(value, kSorts, 4);
}

int dom_metric_index(const char *value)
{
    return dom_index_of(value, kMetrics, 3);
}

const char *dom_classify(int64_t ops)
{
    if (ops <= 1024) {
        return kClasses[0];
    }
    if (ops <= 32768) {
        return kClasses[1];
    }
    if (ops <= 262144) {
        return kClasses[2];
    }
    if (ops <= 2097152) {
        return kClasses[3];
    }
    return kClasses[4];
}

static int64_t dom_cap(int64_t value, int64_t ceiling)
{
    return value > ceiling ? ceiling : value;
}

int64_t dom_efficiency(const Record *record)
{
    int64_t pen_time = dom_cap(record->time * 4000 / (record->time + 4096), 4000);
    int64_t pen_space = dom_cap(record->space * 3000 / (record->space + 2048), 3000);
    int64_t pen_loops = dom_cap(record->loops * 150, 1200);
    int64_t pen_depth = dom_cap(record->depth * 75, 1200);
    int64_t score = 10000 - (pen_time + pen_space + pen_loops + pen_depth);
    return score > 0 ? score : 0;
}

const char *dom_verdict(int64_t score)
{
    if (score >= 8500) {
        return "OPTIMAL";
    }
    if (score >= 6500) {
        return "GOOD";
    }
    if (score >= 4000) {
        return "FAIR";
    }
    if (score > 0) {
        return "POOR";
    }
    return "CRITICAL";
}

int64_t dom_total_units(const Record *record)
{
    return record->time + record->space;
}

const char *dom_build_record(Record *out, int64_t rid, const char *lang,
                            int64_t time, int64_t space, int64_t loops,
                            int64_t depth, int64_t seq)
{
    if (rid < 1 || rid > 99999 || dom_lang_index(lang) < 0) {
        return "BAD_ARG";
    }
    if (time < kLow[0] || time > kHigh[0] || space < kLow[1] || space > kHigh[1]) {
        return "BAD_ARG";
    }
    if (loops < kLow[2] || loops > kHigh[2] || depth < kLow[3] || depth > kHigh[3]) {
        return "BAD_ARG";
    }
    memset(out, 0, sizeof(*out));
    out->rid = rid;
    memcpy(out->lang, lang, strlen(lang) + 1);
    out->time = time;
    out->space = space;
    out->loops = loops;
    out->depth = depth;
    out->seq = seq;
    return NULL;
}
