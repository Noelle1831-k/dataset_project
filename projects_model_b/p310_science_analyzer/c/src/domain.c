#include "common.h"

int64_t dom_score(const Sample *sample) {
    return sample->value * sample->weight;
}

bool dom_valid_sample(const Sample *sample) {
    size_t id_length = strlen(sample->id);
    size_t group_length = strlen(sample->group);
    if (id_length == 0 || id_length > ID_LIMIT) return false;
    if (group_length == 0 || group_length > GROUP_LIMIT) return false;
    if (sample->value < -1000000 || sample->value > 1000000) return false;
    if (sample->weight < 1 || sample->weight > 100) return false;
    return true;
}

StatusCode dom_make_sample(const char *id, const char *group, int64_t value,
                           int64_t weight, Sample *out) {
    Sample sample;
    memset(&sample, 0, sizeof(sample));
    if (strlen(id) > ID_LIMIT || strlen(group) > GROUP_LIMIT) return ST_BAD_ARG;
    strcpy(sample.id, id);
    strcpy(sample.group, group);
    sample.value = value;
    sample.weight = weight;
    if (!dom_valid_sample(&sample)) return ST_BAD_ARG;
    *out = sample;
    return ST_OK;
}

StatusCode dom_changed_sample(const Sample *source, int64_t value, int64_t weight,
                              Sample *out) {
    return dom_make_sample(source->id, source->group, value, weight, out);
}

bool dom_metric_value(const Sample *sample, const char *metric, int64_t *out) {
    if (strcmp(metric, "score") == 0) {
        *out = dom_score(sample);
        return true;
    }
    if (strcmp(metric, "value") == 0) {
        *out = sample->value;
        return true;
    }
    if (strcmp(metric, "weight") == 0) {
        *out = sample->weight;
        return true;
    }
    return false;
}
