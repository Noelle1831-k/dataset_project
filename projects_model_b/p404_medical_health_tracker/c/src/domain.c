#include "common.h"

typedef struct {
    const char *name;
    int64_t low;
    int64_t high;
} MetricSpec;

static const MetricSpec METRIC_SPECS[MET_COUNT] = {
    {"steps", 0, 50000},
    {"sleep", 0, 1440},
    {"nutrition", 0, 10000},
    {"stress", 0, 100},
    {"exercise", 0, 1440}
};

const char *dom_status_text(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "ERR ARG";
        case ST_NOT_FOUND: return "ERR NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_EXISTS: return "ERR EXISTS";
        case ST_NO_RECORD: return "ERR NO_RECORD";
        case ST_FULL: return "ERR FULL";
        case ST_RANGE: return "ERR RANGE";
        case ST_SYNTAX: return "ERR SYNTAX";
    }
    return "ERR SYNTAX";
}

const char *dom_metric_name(MetricId metric) {
    if (metric < 0 || metric >= MET_COUNT) {
        return "";
    }
    return METRIC_SPECS[metric].name;
}

MetricId dom_metric_parse(const char *name) {
    for (int index = 0; index < MET_COUNT; ++index) {
        if (strcmp(name, METRIC_SPECS[index].name) == 0) {
            return (MetricId)index;
        }
    }
    return MET_COUNT;
}

int64_t dom_metric_low(MetricId metric) {
    return METRIC_SPECS[metric].low;
}

int64_t dom_metric_high(MetricId metric) {
    return METRIC_SPECS[metric].high;
}

StatusCode dom_check_metric(MetricId metric, int64_t value) {
    if (metric < 0 || metric >= MET_COUNT) {
        return ST_BAD_ARG;
    }
    if (value < METRIC_SPECS[metric].low || value > METRIC_SPECS[metric].high) {
        return ST_RANGE;
    }
    return ST_OK;
}

void dom_init_user(User *user, const char *id, const char *name, int age,
                   const char *sex) {
    memset(user, 0, sizeof(*user));
    snprintf(user->id, sizeof(user->id), "%s", id);
    snprintf(user->name, sizeof(user->name), "%s", name);
    user->age = age;
    user->sex = sex[0];
    user->nrecords = 0;
    user->next_seq = 1;
}

StatusCode dom_add_record(User *user, MetricId metric, int64_t value) {
    if (user->nrecords >= P404_MAX_RECORDS) {
        return ST_FULL;
    }
    Record *record = &user->records[user->nrecords];
    record->metric = metric;
    record->value = value;
    record->seq = user->next_seq;
    user->nrecords += 1;
    user->next_seq += 1;
    return ST_OK;
}

Record *dom_latest_record(User *user, MetricId metric) {
    for (int index = user->nrecords - 1; index >= 0; --index) {
        if (user->records[index].metric == metric) {
            return &user->records[index];
        }
    }
    return NULL;
}
