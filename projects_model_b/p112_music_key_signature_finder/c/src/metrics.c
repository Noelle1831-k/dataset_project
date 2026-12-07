#include "common.h"

static bool met_better(const Analysis *candidate, const Analysis *incumbent)
{
    int left_complexity;
    int right_complexity;
    if (candidate->score != incumbent->score) return candidate->score > incumbent->score;
    left_complexity = candidate->signature < 0 ? -candidate->signature : candidate->signature;
    right_complexity = incumbent->signature < 0 ? -incumbent->signature : incumbent->signature;
    if (left_complexity != right_complexity) return left_complexity < right_complexity;
    if (strcmp(candidate->mode, incumbent->mode) != 0)
        return strcmp(candidate->mode, "major") == 0;
    return candidate->tonic < incumbent->tonic;
}

static Analysis met_score(const int *notes, int count, int tonic, const char *mode)
{
    int counts[12] = {0};
    int weights[12];
    const int *intervals = dom_scale(mode);
    Analysis result;
    int64_t raw = 0;
    int64_t denominator;
    int index;
    int unique = 0;
    for (index = 0; index < count; ++index) ++counts[notes[index]];
    for (index = 0; index < 12; ++index) weights[index] = -4;
    for (index = 0; index < 7; ++index) weights[(tonic + intervals[index]) % 12] = 2;
    weights[tonic] = 6;
    weights[(tonic + (strcmp(mode, "major") == 0 ? 4 : 3)) % 12] = 4;
    weights[(tonic + 7) % 12] = 5;
    for (index = 0; index < 12; ++index) raw += counts[index] * weights[index];
    for (index = 0; index < 7; ++index) {
        if (counts[(tonic + intervals[index]) % 12] > 0) ++unique;
    }
    raw += unique * 2;
    if (notes[count - 1] == tonic) raw += 3;
    denominator = 6 * (int64_t)count + 17;
    memset(&result, 0, sizeof(result));
    result.tonic = tonic;
    snprintf(result.mode, sizeof(result.mode), "%s", mode);
    result.score = raw;
    result.confidence = raw <= 0 ? 0 : (int)(raw * 10000 / denominator);
    if (result.confidence > 10000) result.confidence = 10000;
    result.signature = dom_signature_index(tonic, mode);
    result.tonic_hits = counts[tonic];
    result.unique_degrees = unique;
    return result;
}

void met_infer(const int *notes, int count, Analysis *out)
{
    Analysis best = met_score(notes, count, 0, "major");
    int tonic;
    for (tonic = 0; tonic < 12; ++tonic) {
        Analysis major = met_score(notes, count, tonic, "major");
        Analysis minor = met_score(notes, count, tonic, "minor");
        if (met_better(&major, &best)) best = major;
        if (met_better(&minor, &best)) best = minor;
    }
    *out = best;
}

static void met_sort(int *values, int count)
{
    int index;
    for (index = 1; index < count; ++index) {
        int key = values[index];
        int pos = index - 1;
        while (pos >= 0 && values[pos] > key) {
            values[pos + 1] = values[pos];
            --pos;
        }
        values[pos + 1] = key;
    }
}

int met_median(const int *values, int count)
{
    int ordered[MAX_ENTITIES];
    if (count <= 0) return 0;
    memcpy(ordered, values, (size_t)count * sizeof(int));
    met_sort(ordered, count);
    if (count % 2 != 0) return ordered[count / 2];
    return (ordered[count / 2 - 1] + ordered[count / 2]) / 2;
}

int met_percentile(const int *values, int count, int percent)
{
    int ordered[MAX_ENTITIES];
    int index;
    if (count <= 0) return 0;
    memcpy(ordered, values, (size_t)count * sizeof(int));
    met_sort(ordered, count);
    index = (percent * count + 99) / 100 - 1;
    if (index < 0) index = 0;
    if (index >= count) index = count - 1;
    return ordered[index];
}

void met_rollup(const Track *const tracks[], int count, MetricSummary *out)
{
    int values[MAX_ENTITIES];
    int index;
    int64_t total = 0;
    memset(out, 0, sizeof(*out));
    if (count <= 0) return;
    for (index = 0; index < count; ++index) {
        values[index] = tracks[index]->confidence;
        total += tracks[index]->confidence;
    }
    out->avg = (int)(total / count);
    out->median = met_median(values, count);
    out->p90 = met_percentile(values, count, 90);
    for (index = 0; index < count; ++index) {
        if (values[index] > out->avg + 2500 || values[index] < out->avg - 2500) ++out->outliers;
    }
}

void met_key_token(int tonic, const char *mode, char *out, size_t cap)
{
    dom_key_token(tonic, mode, out, cap);
}
